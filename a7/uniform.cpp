// Exhaust uniform profiles: N odd, K points in every coordinate plane.
// Arguments K [stride [offset]]. Shard by canonical central y board index.
#define PERP_LIBRARY
#include "perpplane.cpp"
#include <cassert>

namespace uniform_search {
constexpr int mid=N/2;
int K;
int row(Mask m,int i){return (m>>(i*N))&FULL;}

struct List {
    vector<Mask> boards;
    vector<Mask> accept[N][1<<N];
    void init(){
        int w=(boards.size()+63)/64;
        for(int i=0;i<N;i++)if(i!=mid){
            for(int j=0;j<=FULL;j++)accept[i][j].resize(w);
            for(int k=0;k<int(boards.size());k++){
                int free=FULL^row(boards[k],i);
                for(int j=free;;j=(j-1)&free){
                    accept[i][j][k/64]|=bit(k%64);
                    if(!j)break;
                }
            }
        }
    }
    int count(Mask ban,int limit)const{
        const Mask* p[N-1];
        for(int i=0;i<N;i++)if(i!=mid)
            p[i-(i>mid)]=accept[i][row(ban,i)].data();
        int count=0;
        for(int j=0;j<int((boards.size()+63)/64);j++){
            Mask a=p[0][j];
            for(int i=1;i<N-1;i++)a&=p[i][j];
            count+=pop(a);
            if(count>=limit)break;
        }
        return count;
    }
    template<class F> void visit(Mask ban,F fn)const{
        const Mask* p[N-1];
        for(int i=0;i<N;i++)if(i!=mid)
            p[i-(i>mid)]=accept[i][row(ban,i)].data();
        for(int j=0;j<int((boards.size()+63)/64);j++){
            Mask a=p[0][j];
            for(int i=1;i<N-1;i++)a&=p[i][j];
            EACH(k,a)fn(boards[64*j+k]);
        }
    }
} lists[1<<N];

struct Search {
    Stack stack{},fixed{};
    long long roots=0,nodes=0,hits=0;
    long long depth[N+1]{};
    void step(int open,const Stack &ban){
        nodes++;depth[pop(open)]++;
        if(!open){
            if(verify(stack)!=K*N)abort();
            for(int i=0;i<N;i++){
                int r=0,c=0;
                for(auto m:stack)r+=pop(m&rowm[i]),c+=pop(m&colm[i]);
                if(r!=K||c!=K)return;
            }
            string s="SET";
            for(int i=0;i<N;i++)EACH(j,stack[i])
                s+=" "+to_string(i)+to_string(j/N)+to_string(j%N);
            puts(s.c_str());hits++;return;
        }
        int best=-1,h=-1;
        EACH(i,open){
            int score=pop(ban[i]);
            if(score>best)best=score,h=i;
        }
        if(pop(open)==N-1){
            int sizes[N]{};
            EACH(i,open){
                sizes[i]=lists[row(fixed[i],mid)].count(ban[i],1000000);
                if(!sizes[i])return;
                if(sizes[i]<sizes[h]||!sizes[h])h=i;
            }
            // A possible board needs support independently in each other
            // open plane. Accumulate forbidden cells once per cell of h.
            vector<Mask> live;
            live.reserve(sizes[h]);
            lists[row(fixed[h],mid)].visit(ban[h],[&](Mask m){live.push_back(m);});
            vector<Mask> other;
            Mask loss[N][CELLS]{};
            int pending=open^(1<<h);
            while(pending){
                int t=-1;
                double bestScore=1e100;
                EACH(i,pending){
                    int d=abs(h-mid),e=abs(int(i)-mid);
                    bool dense=d==e||2*e==d||2*d==e;
                    double score=sizes[i]*(dense?1.:20.);
                    if(score<bestScore)t=i,bestScore=score;
                }
                pending^=1<<t;
                other.clear();
                other.reserve(sizes[t]);
                lists[row(fixed[t],mid)].visit(ban[t],[&](Mask m){other.push_back(m);});
                EACH(i,ALL&~ban[h]){
                    EACH(j,stack[mid])loss[t][i]|=proj[h][mid][t][i][j];
                    EACH(b,open^(1<<h)^(1<<t))
                        EACH(j,fixed[b])loss[t][i]|=proj[h][b][t][i][j];
                }
                live.erase(remove_if(live.begin(),live.end(),[&](Mask m){
                    Mask bad=0;
                    EACH(i,m)bad|=loss[t][i];
                    return none_of(other.begin(),other.end(),[&](Mask n){return !(n&bad);});
                }),live.end());
                if(live.empty())return;
            }
            for(Mask m:live){
                stack[h]=m;
                Stack next=ban;
                EACH(t,open^(1<<h))EACH(i,m)next[t]|=loss[t][i];
                step(open^(1<<h),next);
            }
            return;
        }
        int rest=open^(1<<h);
        lists[row(fixed[h],mid)].visit(ban[h],[&](Mask m){
            stack[h]=m;
            Stack next=ban;
            EACH(t,rest){
                Mask lost=0;
                EACH(b,FULL^open){
                    EACH(i,m)EACH(j,stack[b])lost|=proj[h][b][t][i][j];
                }
                // Secants to the fixed central rows of other unfilled planes.
                EACH(b,rest^(1<<t)){
                    EACH(i,m)EACH(j,fixed[b])lost|=proj[h][b][t][i][j];
                }
                if(lost&fixed[t])return;
                next[t]|=lost;
            }
            step(rest,next);
        });
    }
    void solve(Mask f,const vector<pair<Mask,Mask>>& starts){
        Stack loss[CELLS]{};
        for(int i=0;i<N;i++)fixed[i]=Mask(row(f,i))<<(N*mid);
        int open=FULL^(1<<mid);
        for(int j=0;j<CELLS;j++)EACH(t,open)EACH(b,open^(1<<t))
            EACH(k,fixed[b])loss[j][t]|=proj[mid][b][t][j][k];
        for(auto [key,B]:starts){
            if(key<f)continue;
            roots++;
            stack[mid]=B;
            Stack ban{};
            EACH(j,B)EACH(t,open)ban[t]|=loss[j][t];
            // Two points of F can only forbid cells in its own plane.
            // F and B are individually legal and agree on their intersection.
            EACH(t,open)assert(!(ban[t]&fixed[t]));
            step(open,ban);
        }
    }
};
}
int main(int argc,char **argv){
    using namespace uniform_search;
    static_assert(N%2==1);
    if(argc<2||argc>4)return 1;
    K=atoi(argv[1]);
    int stride=argc>2?atoi(argv[2]):1,offset=argc>3?atoi(argv[3]):0;
    if(stride<1||offset<0||offset>=stride||K<1||K>2*N)return 1;
    setup();
    vector<Mask> roots;
    vector<pair<Mask,Mask>> starts[1<<N];
    for(auto m:catalogue(K)){
        lists[row(m,mid)].boards.push_back(m);
        Mask key=m;
        for(int i=1;i<8;i++)key=min(key,pp::image(m,i));
        if(key==m)roots.push_back(m);
        // Reflection in y preserves the fixed plane y=mid pointwise.
        if(pp::image(m,1)>=m)starts[row(m,mid)].push_back({key,m});
    }
    for(auto &ls:lists)ls.init();
    auto start=chrono::steady_clock::now();
    atomic<int> cursor{offset};
    vector<thread> pool;
    Search work[8];
    for(auto &s:work)pool.emplace_back([&s,&cursor,&roots,&starts,stride]{
        for(int i;(i=cursor.fetch_add(stride))<int(roots.size());)
            s.solve(roots[i],starts[row(roots[i],mid)]);
    });
    for(auto &w:pool)w.join();
    Search total;
    for(auto &s:work)total.roots+=s.roots,total.nodes+=s.nodes,total.hits+=s.hits;
    for(int i=N-1;i>=0;i--){
        long long v=0;for(auto &s:work)v+=s.depth[i];
        fprintf(stderr,"open %d nodes %lld\n",i,v);
    }
    printf("DONE %d %d shard %d/%d canonical %zu roots %lld nodes %lld hits %lld time %.3f\n",
        N,K,offset,stride,roots.size(),total.roots,total.nodes,total.hits,
        chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
