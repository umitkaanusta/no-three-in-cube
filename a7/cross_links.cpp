// Necessary conditions on partial stacks. Sample mode gives no general exclusion.
// Usage: cross_links h pairs limit seed   (test heights h,h+1,h+2)
//        cross_links control             (k then k coordinate triples, repeat)
// DIRECT=1 also completes the same pilot stacks via central.cpp for comparison.
// Use the existing catalogue, primitive-line checks and independent plane caps.
// Renaming main removes its implicit return. The driver is never called here.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
#include <memory>
#include <cstring>

namespace links {
struct Board {
    Mask m;
    // In plane d=h, r[i] fixes coordinate d+1 to i and varies d+2.
    // c[j] fixes d+2 to j and varies d+1. Directions are cyclic.
    unsigned char r[N]{}, c[N]{};
    explicit Board(Mask b):m(b) {
        EACH(p,b) r[p/N] |= 1 << (p%N), c[p%N] |= 1 << (p/N);
    }
};

struct Plane {
    vector<Board> boards;
    vector<int> rows[N][1<<N], cols[N][1<<N];
    // At (i,j) with row mask r, which column masks occur?
    // Masks with <=2 ones have at most 29 codes. Use a bit per code.
    unsigned rc[N][N][1<<N]{}, cr[N][N][1<<N]{};
    void index();
};
unsigned code[1<<N];
void init() {
    setup();
    int num=0;
    for(int m=0;m<=FULL;m++) if(pop(m)<=2) code[m]=1u<<num++;
}
void Plane::index() {
    for(auto &a:rows) for(auto &v:a) v.clear();
    for(auto &a:cols) for(auto &v:a) v.clear();
    memset(rc,0,sizeof rc);
    memset(cr,0,sizeof cr);
    for(int k=0;k<(int)boards.size();k++) {
        auto &b=boards[k];
        for(int i=0;i<N;i++) {
            rows[i][b.r[i]].push_back(k);
            cols[i][b.c[i]].push_back(k);
            for(int j=0;j<N;j++) {
                rc[i][j][b.r[i]] |= code[b.c[j]];
                cr[i][j][b.c[j]] |= code[b.r[i]];
            }
        }
    }
}

struct Trial {
    Plane planes[3][N];
    int goal;
    long long generated=0;
    // Return -1 at the storage limit, 0 on rejection by y/z matching,
    // 1 on rejection adding x, 2 when all lists are ready.
    int build(const Stack &s,int sel,int k,int ceiling,const Stack *truth=nullptr) {
        goal=k;
        Stack fixed[3]{}, free[3]{};
        for(int h=0;h<N;h++) {
            bool chosen=sel>>h&1;
            auto &t=chosen?fixed:free;
            t[0][h]=chosen?s[h]:ALL&~forbidden(s,sel,h);
            EACH(p,t[0][h]) {
                t[1][p/N]|=bit((p%N)*N+h);
                t[2][p%N]|=bit(h*N+p/N);
            }
        }
        // Try y and z boards first. Both encode the same 49 x rows.
        for(int d:{1,2,0}) {
            if(d==0) {
                if(!propagate(0,truth)) return 0;
                Stack possible{};
                for(int y=0;y<N;y++) {
                    Mask cells=0;
                    for(auto &b:planes[1][y].boards) cells|=b.m;
                    EACH(p,cells) possible[p%N]|=bit(y*N+p/N);
                }
                for(int h=0;h<N;h++) free[0][h]&=possible[h];
            }
            int top[N],sum=0;
            for(int h=0;h<N;h++) {
                Mask m=fixed[d][h];
                EACH(p,m) EACH(q,m&(bit(p)-1)) free[d][h]&=~line[p][q];
                int cap=truth?pop(truth[d][h]):ceiling;
                top[h]=capacity(m,free[d][h],cap,max(0,k-(N-1)*ceiling));
                sum+=top[h];
            }
            if(sum<k) return 1;
            for(int h=0;h<N;h++) {
                auto &out=planes[d][h].boards;
                auto take=[&](Mask b) {
                    Board a(b);
                    if(d==0 && !supported(a,d,h,1)) return false;
                    out.push_back(a);
                    return ++generated>500000;
                };
                int lower=max(pop(fixed[d][h]),top[h]-(sum-k));
                for(int v=top[h];v>=lower;v--)
                    if(fill_rows(free[d][h],fixed[d][h],FULL,2*N-v,take)) return -1;
                if(out.empty()) return 1;
            }
        }
        return 2;
    }
    // A is on D=h, B on E=i, and C on F=j, cyclically.
    // Along A's row i, B must supply the same mask. At each occupied
    // endpoint C must see the same two partner lines as A and B.
    bool supported(const Board &a,int d,int h,int level) const {
        auto &E=planes[(d+1)%3], &F=planes[(d+2)%3];
        for(int i=0;i<N;i++) {
            auto &eb=E[i].cols[h][a.r[i]];
            auto &fb=F[i].rows[h][a.c[i]];
            if(level==0) {
                if((d==1?eb:fb).empty()) return false;
                continue;
            }
            if(eb.empty() || fb.empty()) return false;
            if(level==1) continue;
            // Require one common third arm (or singleton) at each point.
            EACH(j,a.r[i])
                if(!(E[i].cr[j][h][a.r[i]] & F[j].rc[h][i][a.c[j]])) return false;
            if(level==2) continue;
            // One board must work at both ends of a full line. At level
            // four also require support at the unoccupied positions.
            if(level==4 || pop(a.r[i])==2) {
                bool any=false;
                for(int id:eb) {
                    auto &b=E[i].boards[id];
                    bool ok=true;
                    EACH(j,level==4?FULL:a.r[i]) {
                        if(!(F[j].rc[h][i][a.c[j]] & code[b.r[j]])) {ok=false;break;}
                    }
                    if(ok){any=true;break;}
                }
                if(!any) return false;
            }
            if(level==4 || pop(a.c[i])==2) {
                bool any=false;
                for(int id:fb) {
                    auto &b=F[i].boards[id];
                    bool ok=true;
                    EACH(j,level==4?FULL:a.c[i]) {
                        if(!(E[j].cr[i][h][a.r[j]] & code[b.c[j]])) {ok=false;break;}
                    }
                    if(ok){any=true;break;}
                }
                if(!any) return false;
            }
        }
        return true;
    }
    bool propagate(int level,const Stack *truth=nullptr) {
        bool changed=true;
        int firstAxis=level?0:1;
        for(int d=firstAxis;d<3;d++) for(auto &p:planes[d]) p.index();
        while(changed) {
            changed=false;
            for(int d=firstAxis;d<3;d++) {
                // Lists are largest first. Reindex each list immediately
                // after filtering so references in later axes stay valid.
                int sum=0;
                for(auto &p:planes[d]) sum+=pop(p.boards.front().m);
                if(sum<goal) return false;
                for(int h=0;h<N;h++) {
                    auto &p=planes[d][h];
                    auto &v=p.boards;
                    int lower=pop(v.front().m)-(sum-goal);
                    auto end=remove_if(v.begin(),v.end(),[&](const Board &a) {
                        return pop(a.m)<lower || !supported(a,d,h,level);
                    });
                    if(end==v.begin()) return false;
                    if(end!=v.end()) {
                        v.erase(end,v.end());
                        p.index();
                        changed=true;
                    }
                    if(truth && none_of(v.begin(),v.end(),[&](auto &a){return a.m==truth[d][h];})) abort();
                }
            }
        }
        return true;
    }
};

void control() {
    int passed=0,skip=0,k;
    while(scanf("%d",&k)==1) {
        Stack truth[3]{};
        int p[3];
        for(int i=0;i<k;i++) {
            if(scanf("%d%d%d",p,p+1,p+2)!=3) abort();
            for(int d=0;d<3;d++)
                truth[d][p[d]]|=bit(p[(d+1)%3]*N+p[(d+2)%3]);
        }
        if(verify(truth[0])!=k) abort();
        for(int d=0;d<3;d++) {
            int sel=7<<((N-3)/2);
            Stack s{};
            EACH(h,sel) s[h]=truth[0][h];
            auto t=make_unique<Trial>();
            if(t->build(s,sel,k,2*N,truth)!=2) skip++;
            else {
                if(!t->propagate(4,truth)) abort();
                passed++;
            }
            rotate(truth,truth+1,truth+3);
        }
    }
    printf("CONTROL %d passed, %d oversize\n",passed,skip);
    if(!passed || skip) abort();
}
}
int main(int argc,char **argv) {
    using namespace links;
    init();
    if(argc==2 && string(argv[1])=="control"){control();return 0;}
    if(argc!=5 || N!=7) return 2;
    int h=atoi(argv[1]), pairs=atoi(argv[2]), limit=atoi(argv[3]);
    if(h<0 || h>2 || pairs<=0 || limit<=0) return 2;
    mt19937_64 rng(atoi(argv[4])), sample(4242);
    auto start=chrono::steady_clock::now();
    auto secs=[&]{return chrono::duration<double>(chrono::steady_clock::now()-start).count();};
    auto pool=catalogue(11);
    if(pool.size()!=4399596) abort();
    int sel=7<<h;
    auto P=make(75,11,h,h+1,h+2,11,11,11);
    vector<Stack> kept;
    long long tried=0,passed=0;
    for(int t=0;t<pairs;t++) {
        Stack s{};
        s[h]=pool[rng()%pool.size()];
        s[h+2]=pool[rng()%pool.size()];
        enumerate(forbidden(s,sel^(1<<(h+1)),h+1),11,[&](Mask m){
            s[h+1]=m;
            tried++;
            Mask ban[N];int cap[N];
            if(test(s,sel,P,ban,cap)==3) {
                passed++;
                if(passed<=limit) kept.push_back(s);
                else if(auto i=sample()%passed;i<(unsigned)limit) kept[i]=s;
            }
            return false;
        });
    }
    printf("SAMPLE heights %d%d%d pairs %d triples %lld independent %lld pilot %zu %.3fs\n",
           h,h+1,h+2,pairs,tried,passed,kept.size(),secs());fflush(stdout);
    long long nodes=0,remain[5]{},oversize=0;
    double times[5]{};
    for(auto &s:kept) {
        auto t=make_unique<Trial>();
        double a=secs();
        int stage=t->build(s,sel,75,11);
        times[0]+=secs()-a;
        nodes+=t->generated;
        if(stage<0){oversize++;continue;}
        if(stage==0) continue;
        remain[0]++;
        if(stage==1) continue;
        for(int l=1;l<=4;l++) {
            double b=secs();
            bool survives=t->propagate(l);
            times[l]+=secs()-b;
            if(!survives) break;
            remain[l]++;
        }
    }
    printf("boards %lld oversize %lld\n",nodes,oversize);
    for(int l=0;l<=4;l++) printf("level %d survived %lld %.3fs\n",l,remain[l],times[l]);
    printf("total %.3fs\n",secs());fflush(stdout);
    if(getenv("DIRECT")) {
        long long calls=0,sets=0;
        double a=secs();
        for(auto &s:kept) {
            auto found=[&](const Stack &t) {
                sets++;
                printf("SET");
                for(int x=0;x<N;x++) EACH(i,t[x]) printf(" %d%d%d",x,int(i/N),int(i%N));
                puts("");
            };
            complete(s,sel,P,calls,found);
        }
        printf("DIRECT %lld nodes %lld sets %.3fs\n",calls,sets,secs()-a);
    }
}
