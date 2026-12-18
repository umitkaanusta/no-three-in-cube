// Central planes only. Select the least square representative as Z and
// reflect through Z to orient X. No symmetry of a completion is assumed.
// Usage: heart target minimum_plane_size threads stride node_limit
#define ORTH_LIBRARY
#include "orthogonal.cpp"
using namespace orth;
constexpr int mid=N/2;
Mask turn(Mask m,int op) {
    Mask r=0;
    EACH(p,m) {
        int x=p/N,y=p%N;
        if(op&1) swap(x,y);
        if(op&2) x=N-1-x;
        if(op&4) y=N-1-y;
        r|=bit(x*N+y);
    }
    return r;
}
struct Board {Mask m,key; int r;};
int main(int argc,char **argv) {
    if(argc!=6) return 2;
    goal=atoi(argv[1]);
    int threshold=atoi(argv[2]),threads=atoi(argv[3]),stride=atoi(argv[4]);
    limit=atoll(argv[5]);
    if(threads<1 || stride<1 || threshold<1 || threshold>2*N || limit<0) return 2;
    setup();
    vector<Board> xlist[1<<N],ylist[1<<N][1<<N];
    vector<Mask> reps;
    int count=0;
    for(int n=threshold;n<=2*N;n++) for(Mask m:catalogue(n)) {
        Mask key=m;
        for(int op=1;op<8;op++) key=min(key,turn(m,op));
        int c=col(m,mid), r=row(m,mid);
        if(m==key) reps.push_back(m);
        if(m<=turn(m,4)) xlist[c].push_back({m,key,r});
        ylist[c][r].push_back({m,key,r});
        count++;
    }
    printf("%d boards %zu reps\n",count,reps.size());fflush(stdout);
    mt19937 rng(5);
    shuffle(reps.begin(),reps.end(),rng);
    atomic<size_t> next{0};
    atomic<long long> jobs{0},tried{0},legal{0},cuts{0},nodes{0};
    vector<thread> pool;
    auto start=chrono::steady_clock::now();
    for(int w=0;w<threads;w++) pool.emplace_back([&]{
        for(size_t j;(j=next++)<reps.size();) {
            Mask z=reps[j];
            int cz=col(z,mid);
            long long all=0,sample=0,good=0,timed=0,visits=0;
            unsigned skip=mt19937(17+j)()%stride;
            for(auto x:xlist[row(z,mid)]) if(x.key>=z) {
                Job base{{},mid,mid,mid};
                base.s[mid]=z;
                EACH(i,x.m) base.s[i%N]|=bit(N*mid+i/N);
                for(auto y:ylist[cz][x.r]) if(y.key>=z) {
                    all++;
                    if(skip){skip--;continue;}
                    skip=stride-1;
                    Job t=base;
                    EACH(i,y.m) t.s[i%N]|=bit(N*(i/N)+mid);
                    Solver s;
                    s.run(t);
                    sample++;
                    good+=s.nodes!=0;
                    visits+=s.nodes;
                    timed+=s.stopped;
                }
            }
            jobs+=all;tried+=sample;legal+=good;cuts+=timed;nodes+=visits;
        }
    });
    for(auto &w:pool) w.join();
    printf("%s tried %lld/%lld legal %lld cuts %lld nodes %lld sets %lld %.3fs\n",
        stride==1 && !limit?"FULL":"PILOT",tried.load(),jobs.load(),legal.load(),cuts.load(),
        nodes.load(),found.load(),chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
