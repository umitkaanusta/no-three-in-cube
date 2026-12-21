// Central triple at heights 2,3,4 or 1,3,5 with global ceiling 11. One designated plane has ten points
// in its central 5x5 square. No symmetry of a solution is assumed.
#define EARLY_ROWS_LIBRARY
#include "early_rows.cpp"
#include <map>
namespace inner {
Mask canonical(Mask a) {
    Mask best=a;
    for(int op=1;op<8;op++) {
        Mask r=0;
        EACH(p,a) {
            int i=p/N,j=p%N;
            if(op&1) swap(i,j);
            if(op&2) i=N-1-i;
            if(op&4) j=N-1-j;
            r|=bit(N*i+j);
        }
        best=min(best,r);
    }
    return best;
}
using early::Search;
using early::Stats;
// sel and open describe the triple. The board filled last can be
// either the middle or the right neighbour.
void last(Search &t,int x) {
    t.h=x;
    t.need=t.P.goal-t.P.size[x];
    EACH(i,t.sel^(1<<x)) t.need-=pop(t.s[i]);
}
void space(Search &t,int h,int gap,int x) {
    t.sel=(1<<(h-gap))|(1<<h)|(1<<(h+gap));
    t.open=FULL^t.sel;
    last(t,x);
}
void controls() {
    int k,count=0;
    Stats stats;
    while(scanf("%d",&k)==1) {
        Stack cube[3]{};
        for(int i=0;i<k;i++) {
            int p[3];
            if(scanf("%d%d%d",p,p+1,p+2)!=3) abort();
            for(int d=0;d<3;d++) cube[d][p[d]]|=bit(N*p[(d+1)%3]+p[(d+2)%3]);
        }
        if(verify(cube[0])!=k) abort();
        int K=0;
        for(auto &s:cube) for(auto m:s) K=max(K,pop(m));
        int h=N/2;
        for(auto &s:cube) for(int gap=1;gap<=min(2,h);gap++) for(int x:{h,h+gap}) if(s[x]) {
            auto P=make(k,K,h-gap,h,h+gap,pop(s[h-gap]),pop(s[h]),pop(s[h+gap]));
            if(gap==2) for(int j=0;j<N;j++) P.size[j]=pop(s[j]);
            Stack a{};
            for(int j=h-gap;j<=h+gap;j+=gap) if(j!=x) a[j]=s[j];
            Search t(P,a,h,2,1,stats);
            space(t,h,gap,x);
            if(N==7) t.witness=s[x];
            t.run();
            if(find(t.kept.begin(),t.kept.end(),s[x])==t.kept.end()) abort();
            if(N<7) {
                Search ref(P,a,h,0,1,stats);
                space(ref,h,gap,x);
                ref.run();
                if(t.kept!=ref.kept) abort();
            }
            count++;
        }
    }
    if(!count) abort();
    printf("CONTROL %d placements passed\n",count);
}
}
int main(int argc,char **argv) {
    using namespace inner;
    setup();
    if(argc==2 && string(argv[1])=="control"){controls();return 0;}
    if((argc!=4 && argc!=7) || N!=7) return 2;
    string anchor=argv[1];
    bool wide=anchor=="wide";
    if(anchor!="middle" && anchor!="outer" && !wide) return 2;
    if(wide && argc!=7) return 2;
    int samples=atoi(argv[2]),threads=atoi(argv[3]);
    if(samples<0 || threads<=0) return 2;
    int left=11,mid=11,right=11;
    if(argc==7) {
        left=atoi(argv[4]);mid=atoi(argv[5]);right=atoi(argv[6]);
        if(anchor=="outer" || left>11 || mid>11 || right>left ||
           left<10 || mid<10 || right<9 || left+mid+right<31) return 2;
    }
    if(wide && (left+mid+right!=31 || mid!=11)) return 2;
    auto pool=catalogue(11);
    if(pool.size()!=4399596) abort();
    Mask innerMask=0;
    for(int i=1;i<6;i++) for(int j=1;j<6;j++) innerMask|=bit(7*i+j);
    map<Mask,int> reps;
    int raw=0;
    enumerate(ALL&~innerMask,10,[&](Mask m) {
        if(mid==10) {reps[canonical(m)]++;raw++;}
        return false;
    });
    if(mid==11) for(auto b:pool) if(pop(b&innerMask)>=10) {reps[canonical(b)]++;raw++;}
    if(!wide && left==10) pool=catalogue(10);
    printf("profile %d %d %d pool %zu\n",left,mid,right,pool.size());
    printf("%s %s %d boards %zu reps\n",samples?"SAMPLE":"FULL",anchor.c_str(),raw,reps.size());
    if(samples) {
        mt19937_64 rng(46);
        shuffle(pool.begin(),pool.end(),rng);
        if(samples>int(pool.size())) return 2;
        pool.resize(samples);
    }
    auto P=make(75,11,2,3,4,left,mid,right);
    // At sum 31 every other parallel plane must have exactly 11.
    if(wide) P.size[0]=P.size[1]=P.size[5]=P.size[6]=11;
    int fixed=anchor=="outer"?2:3, x=wide?5:(anchor=="outer"?3:4);
    for(auto entry:reps) {
        Mask b=entry.first; int mult=entry.second;
        auto start=chrono::steady_clock::now();
        atomic<size_t> cursor{0};
        atomic<long long> nodes{0},triples{0},calls{0},found{0},tested{0};
        mutex out;
        vector<thread> workers;
        for(int w=0;w<threads;w++) workers.emplace_back([&]{
            Stats stats;
            long long tail=0,done=0;
            for(size_t i;(i=cursor++)<pool.size();) {
                Stack s{};
                s[fixed]=b;
                s[wide?1:(anchor=="outer"?4:2)]=pool[i];
                Search t(P,s,3,2,1,stats);
                space(t,3,wide?2:1,x);
                t.run();
                for(auto m:t.kept) {
                    s[x]=m;
                    auto save=[&](const Stack &solution) {
                        lock_guard<mutex> guard(out);
                        found++;
                        printf("SET");
                        for(int j=0;j<N;j++) EACH(p,solution[j]) printf(" %d%d%d",j,int(p/N),int(p%N));
                        puts("");fflush(stdout);
                    };
                    complete(s,t.sel,P,tail,save);
                }
                done++;
            }
            nodes+=stats.nodes;triples+=stats.passed;calls+=tail;tested+=done;
        });
        for(auto &w:workers) w.join();
        if(tested!=static_cast<long long>(pool.size())) abort();
        printf("%llu copies %d pairs %lld nodes %lld triples %lld completion %lld sets %lld %.3fs\n",
            (unsigned long long)b,mult,tested.load(),nodes.load(),triples.load(),calls.load(),found.load(),
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
