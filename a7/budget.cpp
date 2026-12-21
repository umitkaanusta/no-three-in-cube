// Global deficit branching after F and B. Usage: budget target M J
// (exhaust all B), or budget target M J samples_per_stratum seed (paired pilot).
#define PERP_LIBRARY
#include "perpplane.cpp"
#include <cmath>
namespace budget {
// TIES=1 selects the innermost fullest x plane B, then smaller x.
// TIES=2 also requires F to be innermost among all global maxima.
// TIES=3 breaks remaining F ties by smallest D4-normalized board.
int ties,priority[N];
int interior(int i){return min(i,N-1-i);}
bool initialize(Node& u,Mask f,int J,int b,Mask B){
    if(!startStack(u,f,J,b,B,priority))return false;
    if(ties>=2){
        if(pop(B)==M && interior(b)>interior(J))return false;
        if(ties==3 && pop(B)==M && interior(b)==interior(J))
            for(int op=0;op<8;op++)if(image(B,op)<f)return false;
        for(int i=0;i<N;i++)if(interior(i)>interior(J)){
            u.xcap[i]=min(u.xcap[i],M-1);
            u.ycap[i]=M-1;
        }
        // Omitting the analogous z cap weakens the test and remains safe.
        if(accumulate(u.xcap,u.xcap+N,0)<goal ||
           accumulate(u.ycap,u.ycap+N,0)<goal)return false;
    }
    // Hypothetical caps for value-of-information pilots only (unproven):
    // HX caps x planes other than B, HY y planes other than F, HZ z planes.
    static const int hx=getenv("HX")?atoi(getenv("HX")):0,
        hy=getenv("HY")?atoi(getenv("HY")):0,hz=getenv("HZ")?atoi(getenv("HZ")):0;
    if(hx||hy||hz){
        for(int i=0;i<N;i++){
            if(hx && i!=b)u.xcap[i]=min(u.xcap[i],hx);
            if(hy && i!=J)u.ycap[i]=min(u.ycap[i],hy);
        }
        if(hz)u.zcap=min(u.zcap,hz);
        if(accumulate(u.xcap,u.xcap+N,0)<goal ||
           accumulate(u.ycap,u.ycap+N,0)<goal || N*u.zcap<goal)return false;
    }
#ifdef AXES
    u.closedY=1<<J;
    fill(u.zlimits,u.zlimits+N,u.zcap);
#endif
    return true;
}
#ifdef AXES
extern double choose[CELLS+1][2*N+1],density[2*N+1];
#include "axes.hpp"
#endif
struct Band { size_t end; int h; Node before; };
struct Choices {
#ifdef AXES
    int axis=0;
#endif
    vector<Mask> boards;
    vector<Band> bands;
    void add(int h,const Node& u) {
        if (boards.size()>(bands.empty()?0:bands.back().end))
            bands.push_back({boards.size(),h,u});
    }
    Node at(size_t index) const {
        for(auto& b:bands) if(index<b.end) {
            Node u=b.before;
#ifdef AXES
            place(u,axis,b.h,boards[index]);
#else
            u.s[b.h]=boards[index]; u.done |= 1<<b.h;
#endif
            return u;
        }
        abort();
    }
};
// Expected number of v-boards if all v-subsets have the same chance
// of being legal. This score is used solely to choose a branch.
double choose[CELLS+1][2*N+1], density[2*N+1];
// For a uniform k-subset of free[h], compute the mean remaining
// fraction in each open plane after secants with the first x board.
// The legal k-subsets need not be uniform. Used only for ordering.
struct Shadow {
    int hist[N][N][CELLS+1]{};
    void build(const Node& u, const Mask free[],int open){
        int a=first(u.done);
        EACH(h,open) EACH(x,open^(1<<h)){
            int count[CELLS]{};
            EACH(i,free[h]){
                Mask lost=0;
                EACH(j,u.s[a]) lost|=proj[h][a][x][i][j];
                EACH(q,lost&free[x])count[q]++;
            }
            EACH(q,free[x])hist[h][x][count[q]]++;
        }
    }
    double factor(const Mask free[],int open,int h,int k)const{
        int f=pop(free[h]);
        double low=1;
        EACH(x,open^(1<<h))if(free[x]){
            double sum=0;
            for(int d=0;d<=f-k;d++)sum+=hist[h][x][d]*choose[f-d][k];
            low=min(low,sum/(choose[f][k]*pop(free[x])));
        }
        return pow(low,6);
    }
};
void scores(){
    for(int i=0;i<=CELLS;i++){
        choose[i][0]=1;
        for(int j=1;j<=min(i,2*N);j++)choose[i][j]=choose[i-1][j]+choose[i-1][j-1];
    }
    for(int v=0;v<=2*N;v++){
        if(N==7 && v<9) density[v]=pow(0.985,v*(v-1)*(v-2)/6);
        else {
            int num=0;
            enumerate(0,v,[&](Mask){num++;return false;});
            density[v]=num/choose[CELLS][v];
        }
    }
}
#ifdef JOINT
#include "joint.hpp"
#endif
#ifdef AFFINE
#include "affine.hpp"
#endif
#ifdef SNAP
// -DSNAP with SNAP=path: append one line per adaptive node that passed
// test, is not terminal and has positive fanout. Only reads the node.
thread_local double snapW=1;
thread_local long snapParent=-1,snapLast=-1,snapProbe=-1;
thread_local bool snapOn=false;
atomic<long> snapIds{0};
mutex snapIo;
void snapshot(const Node &u,const Mask free[],const int cap[],int slack,size_t fanout){
    static FILE *out=getenv("SNAP")?fopen(getenv("SNAP"),"a"):nullptr;
    if(!out)return;
    long id=snapIds++;
    snapLast=id;
    string t="SNAP "+to_string(id)+" "+to_string(snapParent)+" "+to_string(snapProbe)+" "+
        to_string(pop(u.done))+" "+to_string(fanout)+" "+to_string(goal)+" "+to_string(u.J)+" "+
        to_string(slack)+" "+to_string(u.done)+" "+to_string(u.zcap);
    char w[40];snprintf(w,sizeof w," %.17g",snapW);t+=w;
    auto put=[&](const char *tag,auto get){t+=" ";t+=tag;for(int x=0;x<N;x++)t+=" "+to_string(get(x));};
    put("S",[&](int x){return (unsigned long long)u.s[x];});
    put("F",[&](int x){return (unsigned long long)free[x];});
    put("C",[&](int x){return cap[x];});
    put("X",[&](int x){return u.xcap[x];});
    put("Y",[&](int x){return u.ycap[x];});
    lock_guard<mutex> g(snapIo);
    fprintf(out,"%s\n",t.c_str());
    fflush(out);
}
#endif
#ifdef SNAP
void snapTime(long id,long parent,int depth,double w,double dt){
    static FILE *out=getenv("SNAP")?fopen(getenv("SNAP"),"a"):nullptr;
    if(!out)return;
    lock_guard<mutex> g(snapIo);
    fprintf(out,"TIME %ld %ld %ld %d %.17g %.9g\n",id,parent,snapProbe,depth,w,dt);
    fflush(out);
}
#endif
bool branch(Node u,Choices& c,bool adaptive) {
#ifdef SNAP
    snapLast=-1;
#endif
#if defined(JOINT) || defined(AFFINE)
    bool extra=adaptive;
    adaptive=true; // compare adaptive without/with the new test
#endif
#ifdef AXES
    if(adaptive){
        int caps[3][N];Stack available;
        if(test(u,available.data(),caps[0],caps+1)<3)return false;
        if(u.done==FULL)return true;
        static const bool normalize=getenv("PER_POINT")!=nullptr;
        static const bool parallel=getenv("PARALLEL_ONLY")!=nullptr;
        AxisView views[3];
        double best=1e99;
        for(int d=0;d<3;d++){
            if(parallel&&!closed(u,d))continue;
            views[d].init(u,available,d,caps[d]);
            double score=views[d].score(caps[d],normalize);
            if(score<best)best=score,c.axis=d;
        }
        int d=c.axis;
        const AxisView &v=views[d];
        Node local;
        local.s=v.fixed;local.done=closed(u,d);
        local.zcap=2*N;
        fill(local.ycap,local.ycap+N,2*N);
        copy(caps[d],caps[d]+N,local.xcap);
        for(int left=v.slack;left>=0;left--){
            double cost;
            int h=v.next(local.xcap,cost),k=local.xcap[h];
            partialS(local,v.avail.data(),h,k,1,c.boards);
            copy(local.xcap,local.xcap+N,limits(u,d));
            c.add(h,u);
            if(k==pop(local.s[h]))break;
            local.xcap[h]--;
        }
        return true;
    }
    adaptive=true; // paired control: unchanged adaptive x stack
#endif
    if(!adaptive){
        int h=-1;
        bool ok=children(u,h,&c.boards);
        c.add(h,u);
        return ok;
    }
    Mask free[N]; int cap[N];
    if(test(u,free,cap)<3)return false;
    if(u.done==FULL)return true;
    int slack=accumulate(cap,cap+N,0)-goal;
    int open=FULL^u.done;
#ifdef JOINT
    if(pop(open)>=slack+2 && extra && !coexist(u,free,cap,open,slack))return false;
#endif
#ifdef AFFINE
    if(extra && !affine(u,free,cap))return false;
#endif
#ifdef SNAP
    Mask snapFree[N];int snapCap[N];
    copy(free,free+N,snapFree);copy(cap,cap+N,snapCap);
    const Node snapNode=u;const int snapSlack=slack;const size_t snapBefore=c.boards.size();
#endif
    static const bool look=getenv("SHADOW")!=nullptr;
    const bool use=look && pop(u.done)==1;
    static thread_local Shadow shadow;
    if(use){shadow=Shadow{};shadow.build(u,free,open);}
    EACH(i,open)u.xcap[i]=cap[i];
    // In the residual branch none of the previous top sizes occurred.
    // Each rejected size consumes one unit of slack.
    while(slack>=0) {
        int h=-1;
        double best=1e99;
        EACH(i,open) {
            int v=u.xcap[i],k=v-pop(u.s[i]);
            double score=choose[pop(free[i])][k]*density[v];
            if(use)score*=shadow.factor(free,open,i,k);
            if(score<best){h=i;best=score;}
        }
        int v=u.xcap[h];
        partialS(u,free,h,v,1,c.boards);
        c.add(h,u);
        if(v==pop(u.s[h]))break;
        u.xcap[h]--; slack--;
    }
#ifdef SNAP
    if(snapOn && c.boards.size()>snapBefore)snapshot(snapNode,snapFree,snapCap,snapSlack,c.boards.size()-snapBefore);
#endif
    return true;
}
void exact(const Node& u,long long& nodes,long long& hits){
    nodes++;
    Choices c;
    if(!branch(u,c,true))return;
    if(u.done==FULL){
        if(verify(u.s)==goal) {
            string line="SET";
            for(int x=0;x<N;x++)EACH(i,u.s[x])
                line+=" "+to_string(x)+to_string(i/N)+to_string(i%N);
            puts(line.c_str()); hits++;
        }
        return;
    }
    for(size_t i=0;i<c.boards.size();i++)exact(c.at(i),nodes,hits);
}
// Split once at a broad fanout. Children are contiguous by plane/size
// in the adaptive tree. Pick one child uniformly per interval, weighting
// by that interval's actual length (including any rounding remainder).
void descend(Node u,bool mode,mt19937_64 &rng,int split,double w,double &nodes,double &secs){
#ifdef SNAP
    long par=snapParent;
#endif
    for(;;){
        nodes+=w;
#ifdef SNAP
        snapOn=mode;snapW=w;snapParent=par;
#endif
        auto t0=chrono::steady_clock::now();
        Choices c;
        branch(u,c,mode);
        double dt=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
#ifdef SNAP
        // Every adaptive node, snapshot or not: its weighted branch time.
        if(mode)snapTime(snapLast,par,pop(u.done),w,dt);
        if(mode && snapLast>=0)par=snapLast;
        snapOn=false;
#endif
        secs+=w*dt;
        if(c.boards.empty())break;
        size_t size=c.boards.size();
        if(split>1 && size>=64){
            for(int i=0;i<split;i++){
                size_t lo=size*i/split,hi=size*(i+1)/split;
                size_t j=uniform_int_distribution<size_t>(lo,hi-1)(rng);
#ifdef SNAP
                snapParent=par;
#endif
#if defined(JOINT) || defined(AFFINE)
                // A cut in one interval must not change sibling samples.
                mt19937_64 child(rng());
                descend(c.at(j),mode,child,1,w*(hi-lo),nodes,secs);
#else
                descend(c.at(j),mode,rng,1,w*(hi-lo),nodes,secs);
#endif
            }
            return;
        }
        w*=size;
        u=c.at(uniform_int_distribution<size_t>(0,size-1)(rng));
    }
}
#ifdef SEEDS
#include "seeds.hpp"
#endif
}
#ifndef BUDGET_LIBRARY
int main(int argc,char **argv){
    using namespace budget;
#ifdef SEEDS
    if(argc==1)return seeds();
#endif
    if(argc!=4 && argc!=6)return 1;
    goal=atoi(argv[1]); M=atoi(argv[2]); int J=atoi(argv[3]);
    int samples=argc==6?atoi(argv[4]):0,seed=argc==6?atoi(argv[5]):0;
    int split=getenv("SPLIT")?atoi(getenv("SPLIT")):1;
    if(split<1||split>64)return 1;
    ties=getenv("TIES")?atoi(getenv("TIES")):0;
    if(ties<0||ties>3)return 1;
    for(int i=0;i<N;i++)for(int j=0;j<N;j++)
        priority[i]+=ties ? make_pair(-interior(j),j)<make_pair(-interior(i),i) : j<i;
    if(J<0||J>=(N+1)/2||M<1||M>2*N||goal<1||(argc==6 && samples<1))return 1;
    setup(); scores();
    // Trace the normalized witness from a supplied stack, without
    // exploring its siblings. The caller supplies the x-major cell IDs.
    if(getenv("TRACE_SET")){
        Stack s{};
        Mask f=0;
        for(int i=0;i<goal;i++){
            int id;
            if(scanf("%d",&id)!=1||id<0||id>=N*CELLS)abort();
            s[id/CELLS]|=bit(id%CELLS);
            if(id/N%N==J)f|=bit(id/CELLS*N+id%N);
        }
        if(pop(f)!=M||!canonical(f)||verify(s)!=goal)abort();
        int b=0;
        for(int i=1;i<N;i++)if(make_pair(pop(s[i]),-priority[i])>make_pair(pop(s[b]),-priority[b]))b=i;
        Node u;
        if(!initialize(u,f,J,b,s[b]))abort();
        while(u.done!=FULL){
            Choices c;
#ifdef SNAP
            snapOn=true;snapW=1;
#endif
            branch(u,c,true);
#ifdef SNAP
            snapOn=false;
            if(snapLast>=0)snapParent=snapLast;
#endif
            size_t begin=0;
            int found=0;
            for(auto &band:c.bands){
                bool covers=true;
#ifdef AXES
                Stack target=rotateView(s,c.axis);
                int *bound=limits(band.before,c.axis);
#else
                const Stack &target=s;
                int *bound=band.before.xcap;
#endif
                for(int i=0;i<N;i++)if(pop(target[i])>bound[i])covers=false;
                if(covers)for(size_t i=begin;i<band.end;i++)if(c.boards[i]==target[band.h]){
                    u=c.at(i);
                    found++;
                }
                begin=band.end;
            }
            if(found!=1)abort();
#ifdef AXES
            printf("TRACE %c closed %d/%d/%d, %zu children, 1 matching\n",
                   "xyz"[c.axis],pop(u.done),pop(u.closedY),pop(u.closedZ),c.boards.size());
#else
            printf("TRACE %d planes, %zu children, 1 matching\n",pop(u.done),c.boards.size());
#endif
        }
        if(u.s!=s)abort();
        return 0;
    }
    vector<Mask> roots;
    for(auto f:catalogue(M))if(canonical(f))roots.push_back(f);
    auto start=chrono::steady_clock::now();
    long long total=0,found=0;
    for(int v=(goal+N-1)/N;v<=M;v++){
        vector<Mask> lists[1<<N];
        for(auto m:catalogue(v))lists[(m>>(N*J))&FULL].push_back(m);
        for(int b=0;b<N;b++){
            if(N*v-priority[b]<goal)continue;
            if(ties>=2 && v==M && interior(b)>interior(J))continue;
            vector<size_t> ends;
            size_t width=0;
            for(auto f:roots){
                width+=lists[(f>>(N*b))&FULL].size();
                ends.push_back(width);
            }
            if(!width)continue;
            size_t reps=samples?size_t(samples):width;
            vector<array<double,4>> results(samples);
            atomic<size_t> cursor{0};
            atomic<long long> nodes{0},hits{0};
            vector<thread> pool;
            for(int j=0;j<8;j++)pool.emplace_back([&]{
                long long n=0,k=0;
                for(size_t p;(p=cursor++)<reps;){
                    unsigned long long key=((seed*100ull+v)*10+b)*1000003+p;
                    size_t r=samples?mt19937_64(key)()%width:p;
                    auto i=upper_bound(ends.begin(),ends.end(),r)-ends.begin();
                    Mask f=roots[i];
                    Mask B=lists[(f>>(N*b))&FULL][r-(i?ends[i-1]:0)];
                    Node u;
                    if(!initialize(u,f,J,b,B))continue;
                    if(!samples)exact(u,n,k);
                    else for(int l=0;l<2;l++){
                        int a=l^(p&1);
                        mt19937_64 rng(key+100000000003ull);
#ifdef SNAP
                        snapProbe=(long)p*1000+v*10+b;snapParent=-1;
#endif
                        descend(u,a,rng,split,1,results[p][2*a],results[p][2*a+1]);
                    }
                }
                nodes+=n;hits+=k;
            });
            for(auto &w:pool)w.join();
            total+=nodes;found+=hits;
            if(samples){
                for(int p=0;p<samples;p++){
                    auto &r=results[p];
                    printf("P %d %d %d %d %d %zu %.9g %.9g %.9g %.9g\n",M,J,seed,v,b,width,r[0],r[1],r[2],r[3]);
                }
                fflush(stdout);
            }
        }
    }
#ifdef REUSE
    fprintf(stderr,"reuse %lld queries %lld positive %lld negative\n",Memo::calls.load(),Memo::yes.load(),Memo::no.load());
#endif
#ifdef JOINT
    fprintf(stderr,"joint %lld calls %lld trials %lld cuts %lld limits\n",jointCalls.load(),jointTrials.load(),jointCuts.load(),jointLimits.load());
#endif
#ifdef AFFINE
    fprintf(stderr,"affine %lld calls %lld cuts\n",affineCalls.load(),affineCuts.load());
#endif
    printf("%s %d %d %d %lld nodes %lld hits %.3fs\n",samples?"PROBE":"DONE",goal,M,J,total,found,
           chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
#endif
