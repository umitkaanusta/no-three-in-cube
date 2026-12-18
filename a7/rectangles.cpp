// Unrestricted side-five search, targets 40 and 41. Try the two fullest
// x planes in size order, with earlier index winning ties. A 41 needs
// at least 9 and 8 points there. They have >=4 and >=3 double rows,
// hence >=2 shared double rows, and likewise for columns.
// Usage: rectangles k threads [stride] [mode] [witness]
// stride >1 samples second boards. Mode 0 uses only x capacities,
// 1 adds the other two projections, 2 also caps every plane by the
// first board (valid after rotating a global maximum into x).
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <random>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;
using M=uint32_t;
using Cube=array<M,5>;
constexpr M all=(1u<<25)-1;
int pop(M m){return __builtin_popcount(m);}
int first(M m){return __builtin_ctz(m);}
M bit(int i){return 1u<<i;}
#define EACH(i,m) for(M r##i=(m),i;r##i && ((i=first(r##i)),true);r##i&=r##i-1)
M line[25][25],rows[5],cols[5];
Cube hit[5][5][25][25];
unsigned char upper[1<<25];
struct Board {M m,y,z;};
vector<Board> boards[11];
int target,mode,stride;
Cube witness{};
bool control=false;
const bool dump=getenv("PRINT_ALL")!=nullptr;
mutex output;
atomic<long long> found{0};
void catalogue(M m,M free){
    M y=0,z=0;
    for(int i=0;i<5;i++){
        if(pop(m&rows[i])==2)y|=bit(i);
        if(pop(m&cols[i])==2)z|=bit(i);
    }
    boards[pop(m)].push_back({m,y,z});
    upper[m]=pop(m);
    while(free){
        int i=first(free);
        free&=free-1;
        M t=free;
        EACH(j,m) t&=~line[i][j];
        catalogue(m|bit(i),t);
    }
}
// Index boards compatible with each half of the ban mask. Intersect
// the two lists of bits to enumerate exactly compatible boards.
struct Index {
    int words;
    vector<uint64_t> table[2];
    void init(int v){
        auto &b=boards[v];
        words=(b.size()+63)/64;
        for(int k=0;k<2;k++){
            int n=1<<(k?12:13);
            auto &t=table[k];
            t.resize(n*words);
            for(int i=0;i<int(b.size());i++){
                M p=(b[i].m>>(13*k))&(n-1);
                t[p*words+i/64]|=uint64_t(1)<<(i%64);
            }
            for(int s=1;s<n;s*=2)for(int j=0;j<n;j++)if(j&s)
                for(int w=0;w<words;w++)t[j*words+w]|=t[(j-s)*words+w];
        }
    }
    template<class F> void each(int v,M free,F take)const{
        auto p=&table[0][(free&8191)*words],q=&table[1][(free>>13)*words];
        for(int i=0;i<words;i++)for(uint64_t r=p[i]&q[i];r;r&=r-1)
            take(boards[v][i*64+__builtin_ctzll(r)].m);
    }
} idx[11];
void setup(){
    for(int i=0;i<25;i++){
        rows[i/5]|=bit(i);cols[i%5]|=bit(i);
        for(int j=0;j<25;j++)if(i!=j)for(int k=0;k<25;k++)
            if((i/5-j/5)*(i%5-k%5)==(i%5-j%5)*(i/5-k/5))line[i][j]|=bit(k);
    }
    catalogue(0,all);
    for(int s=1;s<=int(all);s*=2)
        for(int a=0;a<=int(all);a+=2*s)
            for(int i=a;i<a+s;i++)upper[i+s]=max(upper[i+s],upper[i]);
    for(int v=0;v<=10;v++) idx[v].init(v);
    for(int a=0;a<5;a++)for(int b=0;b<5;b++)if(a!=b)
        for(int c=0;c<5;c++)if(c!=a && c!=b)
            for(int i=0;i<25;i++)for(int j=0;j<25;j++){
                int y=(b-c)*(i/5)+(c-a)*(j/5),z=(b-c)*(i%5)+(c-a)*(j%5);
                if(y%(b-a)||z%(b-a))continue;
                y/=b-a;z/=b-a;
                if(y>=0&&z>=0&&y<5&&z<5)hit[a][b][i][j][c]=bit(5*y+z);
            }
}
M image(M m,int op){
    M r=0;
    EACH(i,m){
        int y=i/5,z=i%5;
        if(op&1)y=4-y;
        if(op&2)z=4-z;
        if(op&4)swap(y,z);
        r|=bit(5*y+z);
    }
    return r;
}
bool canonical(M m){
    for(int op=1;op<8;op++)if(image(m,op)<m)return false;
    return true;
}
struct State {
    Cube chosen{},ban{};
    M open=31;
    int need=target,cap[5]{10,10,10,10,10};
};
void merge(Cube &a,const Cube &b){for(int i=0;i<5;i++)a[i]|=b[i];}
void verify(const Cube &s){
    vector<array<int,3>> p;
    for(int a=0;a<5;a++)EACH(i,s[a])p.push_back({a,int(i/5),int(i%5)});
    if(int(p.size())!=target)abort();
    for(int i=0;i<target;i++)for(int j=0;j<i;j++)for(int k=0;k<j;k++){
        int u[3],v[3];
        for(int t=0;t<3;t++)u[t]=p[i][t]-p[j][t],v[t]=p[i][t]-p[k][t];
        if(u[0]*v[1]==u[1]*v[0]&&u[1]*v[2]==u[2]*v[1]&&u[0]*v[2]==u[2]*v[0])abort();
    }
    if(control && s!=witness)abort();
    if(found++==0 || dump){
        lock_guard<mutex> guard(output);
        printf("SET");for(auto a:p)printf(" %d%d%d",a[0],a[1],a[2]);puts("");fflush(stdout);
    }
}
struct Worker {
    long long nodes=0,pairs=0,cut=0;
    int limit;
    bool transverse(const State &s){
        M y[5]{},z[5]{};
        for(int a=0;a<5;a++){
            M m=(s.open&bit(a))?all^s.ban[a]:s.chosen[a];
            for(int j=0;j<5;j++)y[j]|=((m>>(5*j))&31)<<(5*a);
            EACH(i,m)z[i%5]|=bit(5*a+i/5);
        }
        int sy=0,sz=0;
        for(int h=0;h<5;h++){
            sy+=min(limit,int(upper[y[h]]));
            sz+=min(limit,int(upper[z[h]]));
        }
        return min(sy,sz)>=target;
    }
    void visit(State s){
        nodes++;
        if(!s.open){if(!s.need)verify(s.chosen);return;}
        int sum=0,c=-1,best=-1;
        EACH(h,s.open){
            s.cap[h]=min(s.cap[h],int(upper[all^s.ban[h]]));
            sum+=s.cap[h];
            int score=pop(s.ban[h]);
            if(score>best)c=h,best=score;
        }
        if(sum<s.need)return;
        if(mode && !transverse(s)){cut++;return;}
        s.open^=bit(c);
        Cube add[25]{};
        M ready=0;
        for(int v=min(s.cap[c],s.need);v>=max(0,s.need-sum+s.cap[c]);v--)
            idx[v].each(v,all^s.ban[c],[&](M m){
                if(control && m!=witness[c])return;
                State u=s;
                u.need-=v;u.chosen[c]=m;
                if(s.open){
                    EACH(i,m&~ready)for(int a=0;a<5;a++)
                        EACH(j,s.chosen[a])merge(add[i],hit[c][a][i][j]);
                    ready|=m;
                    EACH(i,m)merge(u.ban,add[i]);
                }
                visit(u);
            });
    }
    void run(int a,Board A,int seed){
        int na=pop(A.m);
        limit=mode==2?na:10;
        unsigned skip=mt19937(seed)()%stride;
        for(int b=0;b<5;b++)if(b!=a){
            Cube add[25]{};
            for(int j=0;j<25;j++)EACH(i,A.m)merge(add[j],hit[a][b][i][j]);
            for(int nb=na-(b<a);nb*4>=target-na;nb--){
                State s;
                s.open^=bit(a)|bit(b);
                s.chosen[a]=A.m;
                s.need-=na+nb;
                int sum=0;
                EACH(c,s.open){
                    s.cap[c]=min(na-(int(c)<a),nb-(int(c)<b));
                    sum+=s.cap[c];
                }
                if(sum<s.need)continue;
                for(auto B:boards[nb]){
                    if(skip){skip--;continue;}
                    skip=stride-1;
                    if(control && B.m!=witness[b])continue;
                    if(target==41 && (pop(A.y&B.y)<2 || pop(A.z&B.z)<2))abort();
                    State u=s;
                    u.chosen[b]=B.m;
                    EACH(j,B.m)merge(u.ban,add[j]);
                    pairs++;visit(u);
                }
            }
        }
    }
};
int main(int argc,char**argv){
    if(argc<3||argc>6)return 2;
    target=atoi(argv[1]);int threads=atoi(argv[2]);
    stride=argc>3?atoi(argv[3]):1;mode=argc>4?atoi(argv[4]):2;
    if(target<40||target>41||threads<1||stride<1||mode<0||mode>2)return 2;
    control=argc==6;
    if(control){
        FILE *f=fopen(argv[5],"r");int side,x,y,z;
        if(!f||fscanf(f,"%d",&side)!=1||side!=5||stride!=1)return 2;
        while(fscanf(f,"%d%d%d",&x,&y,&z)==3){
            if(min({x,y,z})<0||max({x,y,z})>4)return 2;
            witness[x]|=bit(5*y+z);
        }
        fclose(f);
        // Use an orientation satisfying the same reductions as the search.
        Cube orientations[3]{witness,{},{}};
        for(int i=0;i<5;i++)EACH(j,witness[i]){
            orientations[1][j/5]|=bit(5*i+j%5);
            orientations[2][j%5]|=bit(5*i+j/5);
        }
        int high=-1,a=-1;
        for(auto &q:orientations)for(int i=0;i<5;i++)if(pop(q[i])>high)
            high=pop(q[i]),witness=q,a=i;
        if(a>2) reverse(witness.begin(),witness.end());
        a=0;
        while(pop(witness[a])<high)a++;
        for(int op=0;op<8;op++)if(canonical(image(witness[a],op))){
            for(auto &m:witness)m=image(m,op);
            break;
        }
    }
    auto start=chrono::steady_clock::now();
    setup();
    vector<pair<int,Board>> jobs;
    for(int a=0;a<3;a++)for(int v=(target+4)/5;v<=10;v++)
        for(auto A:boards[v])if(canonical(A.m) && (!control||A.m==witness[a]))jobs.emplace_back(a,A);
    atomic<size_t> next{0};
    atomic<long long> nodes{0},pairs{0},cut{0};
    vector<thread> pool;
    for(int i=0;i<threads;i++)pool.emplace_back([&]{
        for(size_t j;(j=next++)<jobs.size();){
            Worker w;
            w.run(jobs[j].first,jobs[j].second,17+j);
            nodes+=w.nodes;pairs+=w.pairs;cut+=w.cut;
        }
    });
    for(auto &t:pool)t.join();
    printf("%s target %d mode %d stride %d: %lld hits, %lld pairs, %lld nodes, %lld transverse cuts, %.3fs\n",
        control?"CONTROL":stride>1?"SAMPLE":"DONE",target,mode,stride,found.load(),pairs.load(),nodes.load(),cut.load(),
        chrono::duration<double>(chrono::steady_clock::now()-start).count());
    if(control && found!=1)return 1;
}
