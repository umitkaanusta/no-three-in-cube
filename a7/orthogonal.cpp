// Fix one full coordinate plane per direction, or take three planes
// from a control. Use z as stack height. A bit is N*x+y.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
#include <map>

namespace orth {
struct Job {Stack s{}; int a,b,c;};
int goal;
long long limit;
mutex output;
atomic<long long> found{0};
// Memoize maximum additions in a fixed layer. A collision is a cache
// miss. The generation distinguishes different fixed sets on a worker.
struct Entry {Mask m; long long gen; int value;};
thread_local Entry cache[N][16384];
thread_local long long generation;
struct Solver {
    int maximum(int z,Mask m) {
        if(!m) return 0;
        Entry &e=cache[z][(m*0x9e3779b97f4a7c15ULL)>>(64-14)];
        if(e.gen!=generation || e.m!=m) {
            int f=pop(fixed[z]);
            e={m,generation,capacity(fixed[z],m,2*N,f)-f};
        }
        return e.value;
    }
    Stack fixed,sol;
    Stack hits[N][CELLS]{};
    long long nodes=0;
    bool stopped=false;

    void search(Stack free,int open,int need) {
        if(limit && nodes>=limit) {stopped=true;return;}
        nodes++;
        if(!need) {
            if(verify(sol)!=goal) abort();
            found++;
            lock_guard<mutex> g(output);
            printf("SET");
            for(int z=0;z<N;z++) EACH(p,sol[z]) printf(" %d%d%d",int(p/N),int(p%N),z);
            puts("");fflush(stdout);
            return;
        }
        int sum=0,h=-1,low=CELLS+1,cap[N]{};
        EACH(z,open) {
            sum+=cap[z]=min(need,maximum(z,free[z]));
            if(!cap[z]) {open^=1<<z;continue;}
            int k=pop(free[z]);
            if(k<low) low=k,h=z;
        }
        if(sum<need) return;
        int rest=open^(1<<h);
        auto take=[&](Mask board) {
            Mask m=board^fixed[h];
            Stack next=free;
            EACH(z,rest) EACH(i,m) {
                next[z]&=~hits[h][i][z];
                EACH(a,FULL^open) EACH(j,sol[a]^fixed[a])
                    next[z]&=~proj[h][a][z][i][j];
            }
            sol[h]=board;
            search(next,rest,need-pop(m));
            sol[h]=fixed[h];
            return stopped;
        };
        for(int v=cap[h];v>=max(0,need-(sum-cap[h]));v--)
            if(fill_rows(free[h],fixed[h],FULL,2*N-pop(fixed[h])-v,take)) return;
    }
    void run(const Job &u) {
        generation++;
        fixed=sol=u.s;
        Stack free{};
        int need=goal;
        for(int z=0;z<N;z++) {
            Mask m=fixed[z],ban=forbidden(fixed,FULL,z);
            EACH(i,m) EACH(j,m&(bit(i)-1)) ban|=line[i][j]&~(bit(i)|bit(j));
            if(ban&m) return;
            need-=pop(m);
            if(z!=u.c) free[z]=ALL&~(ban|rowm[u.a]|colm[u.b]);
        }
        if(need<0) return;
        for(int h=0;h<N;h++) EACH(i,free[h])
            for(int a=0;a<N;a++) if(a!=h) EACH(j,fixed[a])
                for(int z=0;z<N;z++) if(z!=a && z!=h)
                    hits[h][i][z]|=proj[h][a][z][i][j];
        search(free,FULL^(1<<u.c),need);
    }
};
int row(Mask m,int i){return (m>>(i*N))&FULL;}
int col(Mask m,int i){int v=0;EACH(j,m&colm[i]) v|=1<<(j/N);return v;}
vector<Job> generate(int a,int b,int c,const vector<Mask> &full) {
    // X(y,z), Y(x,z), Z(x,y). Every common row must match exactly.
    vector<Job> out;
    for(auto x:full) for(auto y:full) if(row(x,b)==row(y,a))
        for(auto z:full) if(col(x,c)==row(z,a) && col(y,c)==col(z,b)) {
            Job t{{},a,b,c};
            t.s[c]=z;
            EACH(i,x) t.s[i%N]|=bit(N*a+i/N);
            EACH(i,y) t.s[i%N]|=bit(N*(i/N)+b);
            // Swapping axes of equal anchor height keeps this job family.
            array<int,3> perm{0,1,2},ht{a,b,c};
            bool keep=true;
            do {
                if(ht[perm[0]]!=a || ht[perm[1]]!=b || ht[perm[2]]!=c) continue;
                Stack image{};
                for(int h=0;h<N;h++) EACH(i,t.s[h]) {
                    int v[3]={int(i/N),int(i%N),h};
                    image[v[perm[2]]]|=bit(N*v[perm[0]]+v[perm[1]]);
                }
                if(image<t.s) keep=false;
            } while(next_permutation(perm.begin(),perm.end()));
            if(keep) out.push_back(t);
        }
    return out;
}
void control() {
    int count=0;
    while(scanf("%d",&goal)==1) {
        int a,b,c;
        if(scanf("%d%d%d",&a,&b,&c)!=3) abort();
        Job u{{},a,b,c};
        for(int i=0;i<goal;i++) {
            int x,y,z;
            if(scanf("%d%d%d",&x,&y,&z)!=3) abort();
            if(x==a || y==b || z==c) u.s[z]|=bit(N*x+y);
        }
        Solver t;
        t.run(u);
        printf("END %lld\n",t.nodes);
        count++;
    }
    if(!count) abort();
}
}
#ifndef ORTH_LIBRARY
int main(int argc,char **argv) {
    using namespace orth;
    setup();
    if(argc==2 && string(argv[1])=="control"){control();return 0;}
    if(argc!=5) return 2;
    goal=atoi(argv[1]);
    int threads=atoi(argv[2]),stride=atoi(argv[3]);
    limit=atoll(argv[4]);
    if(threads<=0 || stride<=0 || limit<0 || goal<1) return 2;
    auto full=catalogue(2*N);
    mt19937 rng(47);
    for(int a=0;a<=N/2;a++) for(int b=a;b<=N/2;b++) for(int c=b;c<=N/2;c++) {
        auto jobs=generate(a,b,c,full);
        shuffle(jobs.begin(),jobs.end(),rng);
        int total=jobs.size();
        jobs.resize((total+stride-1)/stride);
        atomic<size_t> next{0};
        atomic<long long> nodes{0},timeouts{0},alive{0};
        auto start=chrono::steady_clock::now();
        vector<thread> pool;
        for(int w=0;w<threads;w++) pool.emplace_back([&]{
            for(size_t i;(i=next++)<jobs.size();) {
                Solver t;
                t.run(jobs[i]);
                nodes+=t.nodes;
                if(t.stopped) timeouts++;
                if(t.nodes) alive++;
            }
        });
        for(auto &w:pool) w.join();
        printf("%s %d%d%d %zu/%d legal %lld cut %lld nodes %lld %.4fs\n",
            (stride>1 || limit)?"PILOT":"FULL",a,b,c,jobs.size(),total,alive.load(),timeouts.load(),nodes.load(),
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
    printf("sets %lld\n",found.load());
}
#endif
