// Three prescribed sizes, largest first. Flip coordinates independently,
// preserving the roles of the three planes even when sizes differ.
// Usage: central_sizes target Z X Y threads stride node_limit
#define ORTH_LIBRARY
#include "orthogonal.cpp"
using namespace orth;
constexpr int mid=N/2;
Mask flip(Mask m,int op) {
    Mask r=0;
    EACH(p,m) {
        int x=p/N,y=p%N;
        if(op&1) x=N-1-x;
        if(op&2) y=N-1-y;
        r|=bit(N*x+y);
    }
    return r;
}
struct Pair {Mask z,x; int c,r;};
int main(int argc,char **argv) {
    if(argc!=8) return 2;
    goal=atoi(argv[1]);
    int Z=atoi(argv[2]),X=atoi(argv[3]),Y=atoi(argv[4]);
    int threads=atoi(argv[5]),stride=atoi(argv[6]);
    limit=atoll(argv[7]);
    if(threads<1 || stride<1 || Y<1 || X<Y || Z<X || Z>2*N || limit<0) return 2;
    setup();
    vector<Mask> xx[1<<N],yy[1<<N][1<<N];
    for(auto x:catalogue(X)) if(x<=flip(x,2)) xx[col(x,mid)].push_back(x);
    for(auto y:catalogue(Y)) yy[col(y,mid)][row(y,mid)].push_back(y);
    vector<Pair> jobs;
    long long total=0;
    for(auto z:catalogue(Z)) {
        if(z>min({flip(z,1),flip(z,2),flip(z,3)})) continue;
        for(auto x:xx[row(z,mid)]) {
            int c=col(z,mid),r=row(x,mid);
            if(yy[c][r].empty()) continue;
            jobs.push_back({z,x,c,r});
            total+=yy[c][r].size();
        }
    }
    mt19937 rng(5);
    shuffle(jobs.begin(),jobs.end(),rng);
    printf("sizes %d %d %d pairs %zu triples %lld\n",Z,X,Y,jobs.size(),total);fflush(stdout);
    atomic<size_t> next{0};
    atomic<long long> tried{0},legal{0},cuts{0},nodes{0};
    vector<thread> pool;
    auto start=chrono::steady_clock::now();
    for(int w=0;w<threads;w++) pool.emplace_back([&]{
        for(size_t j;(j=next++)<jobs.size();) {
            const Pair &p=jobs[j];
            Job base{{},mid,mid,mid};
            base.s[mid]=p.z;
            EACH(i,p.x) base.s[i%N]|=bit(N*mid+i/N);
            long long sample=0,good=0,timed=0,visits=0;
            auto &bucket=yy[p.c][p.r];
            size_t offset=stride==1?0:mt19937(17+j)()%stride;
            for(size_t k=offset;k<bucket.size();k+=stride) {
                Job t=base;
                EACH(i,bucket[k]) t.s[i%N]|=bit(N*(i/N)+mid);
                Solver s;
                s.run(t);
                sample++;
                good+=s.nodes!=0;
                visits+=s.nodes;
                timed+=s.stopped;
            }
            tried+=sample;legal+=good;cuts+=timed;nodes+=visits;
        }
    });
    for(auto &w:pool) w.join();
    if(stride==1 && tried!=total) abort();
    printf("%s tried %lld/%lld legal %lld cuts %lld nodes %lld sets %lld %.3fs\n",
        stride==1 && !limit?"FULL":"PILOT",tried.load(),total,legal.load(),cuts.load(),
        nodes.load(),found.load(),chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
