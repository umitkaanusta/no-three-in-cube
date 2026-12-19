// Necessary test on selected planes. First two heights in each list
// form the shell. Every further plane must fit its four shell lines.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
#include <unordered_map>
struct Board {
    Mask m;
    unsigned char row[N],col[N];
    Board(Mask b):m(b){
        for(int i=0;i<N;i++)row[i]=(m>>(N*i))&FULL,col[i]=0;
        EACH(i,m)col[i%N]|=1<<(i/N);
    }
};
int h[3][N],len[3];
vector<Board> pool[3][N];
using Index=unordered_map<unsigned,vector<const Board*>>;
Index index4[3][N];
vector<const Board*> index2[2][1<<(2*N)];
const Board* chosen[3][N];
long long nodes[3*N+1];
unsigned key(int a,int b,int c=0,int d=0){
    return a|(b<<N)|(c<<(2*N))|(d<<(3*N));
}
unsigned signature(int d,const Board& b){
    auto &r=h[(d+1)%3],&c=h[(d+2)%3];
    return key(b.row[r[0]],b.row[r[1]],b.col[c[0]],b.col[c[1]]);
}
void prepare(){
    for(auto &v:index2)for(auto &w:v)w.clear();
    for(int d=0;d<3;d++)for(int i=0;i<len[d];i++){
        index4[d][i].clear();
        for(auto &b:pool[d][i]){
            index4[d][i][signature(d,b)].push_back(&b);
            if(d==1&&i<2)index2[i][key(b.col[h[0][0]],b.col[h[0][1]])].push_back(&b);
        }
    }
}
unsigned need(int d,int i){
    auto &a=chosen[(d+1)%3],&b=chosen[(d+2)%3];
    int t=h[d][i];
    return key(a[0]->col[t],a[1]->col[t],b[0]->row[t],b[1]->row[t]);
}
bool replay;
int code[1<<N];
using List=vector<const Board*>;
const List *lookup[3][5][29*29*29*29];
int encoded(unsigned k){
    int v=0;
    for(int i=0;i<4;i++,k>>=N)v=v*29+code[k&FULL];
    return v;
}
bool fit(int depth){
    nodes[depth]++;
    int best=100000000,axis=-1,pos=-1;
    const vector<const Board*> *options=nullptr;
    for(int d=0;d<3;d++)for(int i=2;i<len[d];i++)if(!chosen[d][i]){
        unsigned k=need(d,i);
        const List *list;
        if(replay){
            auto &idx=index4[d][i];
            auto it=idx.find(k);
            if(it==idx.end())return false;
            list=&it->second;
        }else list=lookup[d][i][encoded(k)];
        if(!list)return false;
        if(int(list->size())<best){
            best=list->size();axis=d;pos=i;options=list;
        }
    }
    if(axis==-1){
        if(replay)return true;
        printf("MATCH");
        for(int d=0;d<3;d++)for(int i=0;i<5;i++)
            printf(" %llu",(unsigned long long)chosen[d][i]->m);
        puts("");
        return false; // enumerate all matches
    }
    int t=h[axis][pos],r=(axis+1)%3,c=(axis+2)%3;
    for(auto p:*options){
        bool ok=true;
        for(int j=2;j<len[r];j++)if(chosen[r][j]&&p->row[h[r][j]]!=chosen[r][j]->col[t])ok=false;
        for(int j=2;j<len[c];j++)if(chosen[c][j]&&p->col[h[c][j]]!=chosen[c][j]->row[t])ok=false;
        if(!ok)continue;
        chosen[axis][pos]=p;
        if(fit(depth+1))return true;
        chosen[axis][pos]=nullptr;
    }
    return false;
}
// For fixed x faces and first y face, intersect the sets of second
// y faces supported separately by each of the five z planes.
int prefix(int a,int b,int c){return (code[a]*29+code[b])*29+code[c];}
vector<Mask> supports[7];
int offset[1<<(2*N)],words;
void precompute(){
    int n=0;
    for(int i=0;i<=FULL;i++)if(pop(i)<=2)code[i]=n++;
    if(n>29)abort();
    for(int d=0;d<3;d++)for(int i=0;i<5;i++)
        for(auto &[k,list]:index4[d][i])lookup[d][i][encoded(k)]=&list;
    words=0;
    for(int g=0;g<(1<<(2*N));g++){
        offset[g]=words;
        words+=(index2[1][g].size()+63)/64;
    }
    for(int i=0;i<len[2];i++){
        vector<vector<Mask>> by_line(1<<N,vector<Mask>(words));
        for(int g=0;g<(1<<(2*N));g++){
            int j=0;
            for(auto q:index2[1][g]){
                by_line[q->row[h[2][i]]][offset[g]+j/64]|=bit(j%64);
                j++;
            }
        }
        auto &v=supports[i];
        v.assign(29*29*29*words,0);
        for(auto &z:pool[2][i]){
            int at=prefix(z.row[h[0][0]],z.row[h[0][1]],z.col[h[1][0]])*words;
            auto &b=by_line[z.col[h[1][1]]];
            for(int j=0;j<words;j++)v[at+j]|=b[j];
        }
    }
}
// For each point on the second x plane, project all its secants
// with the first x plane into the four perpendicular shell planes.
struct Bans {
    Mask y[2]{},z[2]{};
    void merge(const Bans& b){
        for(int i=0;i<2;i++)y[i]|=b.y[i],z[i]|=b.z[i];
    }
};
bool secants;
void project(Mask a,Bans *out){
    for(int j=0;j<CELLS;j++)EACH(i,a)for(int x=0;x<N;x++){
        EACH(k,proj[h[0][0]][h[0][1]][x][i][j]){
            int y=k/N,z=k%N;
            for(int l=0;l<2;l++){
                if(y==h[1][l])out[j].y[l]|=bit(z*N+x);
                if(z==h[2][l])out[j].z[l]|=bit(x*N+y);
            }
        }
    }
}
// For each first y board p, precompute which points on the other
// y board make a triple with p and a given point on either x board.
struct Reverse {
    Mask hit[2][CELLS]{};
    array<Mask,2> toZ[CELLS]{};
    Reverse(const Board& p){
        EACH(i,p.m)for(int j=0;j<CELLS;j++)for(int l=0;l<2;l++){
            int x=h[0][l];
            for(int y=0;y<N;y++){
                Mask k=proj[h[1][0]][h[1][1]][y][i][j];
                if(k&rowm[h[2][l]])toZ[j][l]|=bit((first(k)%N)*N+y);
                if(k&colm[x])hit[l][y*N+first(k)/N]|=bit(j);
            }
        }
    }
};
// Store a bit per board within each two-line group. Any forbidden
// cell removes every board containing it from the candidate list.
struct Group {
    using Word=array<Mask,CELLS>;
    vector<Word> contains;
    void init(const List &boards){
        contains.resize((boards.size()+63)/64);
        for(size_t j=0;j<boards.size();j++){
            EACH(i,boards[j]->m)contains[j/64][i]|=bit(j%64);
        }
    }
    Mask filter(size_t w,Mask ban,size_t n)const{
        Mask bad=0;
        EACH(i,ban)bad|=contains[w][i];
        return ~bad & (n>=64?~Mask(0):bit(n)-1);
    }
};
bool packed,reverseCheck;
bool solve(int limit){
    prepare();
    if(!replay)precompute();
    vector<Reverse> tables;
    if(reverseCheck){
        tables.reserve(pool[1][0].size());
        for(auto &p:pool[1][0])tables.emplace_back(p);
    }
    vector<Group> groups[2];
    vector<Mask> allowed;
    if(packed){
        for(int l=0;l<2;l++){
            groups[l].resize(1<<(2*N));
            for(int k=0;k<(1<<(2*N));k++){
                auto &g=groups[l][k];
                g.init(index2[l][k]);
                if(allowed.size()<g.contains.size())allowed.resize(g.contains.size());
            }
        }
    }
    auto &x=chosen[0],&y=chosen[1],&z=chosen[2];
    for(auto &a:pool[0][0]){
        if(limit--==0){puts("LIMIT");return false;}
        x[0]=&a;
        Bans table[CELLS];
        if(secants)project(a.m,table);
        for(auto &b:pool[0][1]){
            x[1]=&b;
            nodes[2]++;
            auto &u=index2[0][key(a.row[h[1][0]],b.row[h[1][0]])];
            auto &v=index2[1][key(a.row[h[1][1]],b.row[h[1][1]])];
            if(v.empty())continue;
            int g=key(a.row[h[1][1]],b.row[h[1][1]]);
            if(u.empty())continue;
            Bans ban;
            if(secants){EACH(j,b.m)ban.merge(table[j]);}
            if(packed){
                Mask any=0;
                for(size_t w=0;64*w<v.size();w++){
                    allowed[w]=groups[1][g].filter(w,ban.y[1],v.size()-64*w);
                    any|=allowed[w];
                }
                if(!any)continue;
            }
            int f=key(a.row[h[1][0]],b.row[h[1][0]]);
            for(size_t base=0;base<u.size();base+=64){
              size_t left=u.size()-base;
              Mask candidates=packed?groups[0][f].filter(base/64,ban.y[0],left)
                  :(left>=64?~Mask(0):bit(left)-1);
              EACH(jp,candidates){
                auto p=u[base+jp];
                if(p->m&ban.y[0])continue;
                Mask reject=ban.y[1];
                if(reverseCheck){
                    auto &r=tables[p-pool[1][0].data()];
                    EACH(i,a.m)reject|=r.hit[0][i];
                    EACH(i,b.m)reject|=r.hit[1][i];
                }
                const Mask *support[7];
                if(!replay)for(int k=0;k<len[2];k++){
                    int t=h[2][k];
                    int at=prefix(a.col[t],b.col[t],p->row[t])*words+offset[g];
                    support[k]=supports[k].data()+at;
                }
                for(size_t w=0;w*64<v.size();w++){
                    Mask valid=1;
                    if(!replay){
                        valid=packed?allowed[w]:~Mask(0);
                        for(int k=0;k<len[2];k++)valid&=support[k][w];
                    }
                    EACH(jj,valid){
                        auto q=v[w*64+jj];
                        if(q->m&reject)continue;
                        y[0]=p;y[1]=q;
                        nodes[4]++;
                        auto i=index4[2][0].find(need(2,0));
                        if(i==index4[2][0].end())continue;
                        auto j=index4[2][1].find(need(2,1));
                        if(j==index4[2][1].end())continue;
                        Mask ban0=ban.z[0],ban1=ban.z[1];
                        if(packed&&reverseCheck){
                            auto &r=tables[p-pool[1][0].data()];
                            EACH(k,q->m){
                                ban0|=r.toZ[k][0];
                                ban1|=r.toZ[k][1];
                            }
                        }
                        for(auto s:i->second){
                          if(s->m&ban0)continue;
                          for(auto t:j->second){
                            if(t->m&ban1)continue;
                            z[0]=s;z[1]=t;
                            if(fit(6))return true;
                          }
                        }
                    }
                }
              }
            }
        }
    }
    return false;
}
#ifndef SHELL_AUDIT
int main(int argc,char**argv){
    setup();
    packed=getenv("PACKED")!=nullptr;
    reverseCheck=getenv("REVERSE")!=nullptr;
    secants=reverseCheck||getenv("SECANTS")!=nullptr;
    if(argc==1){
        replay=true;
        int total=0;
        while(scanf("%d",&len[0])==1){
            for(int d=0;d<3;d++){
                len[d]=len[0];
                for(int i=0;i<len[d];i++){
                    unsigned long long m;
                    if(scanf("%d%llu",&h[d][i],&m)!=2)abort();
                    pool[d][i].assign(1,Board(m));
                    chosen[d][i]=nullptr;
                }
            }
            puts(solve(1)?"YES":"NO");
            total++;
        }
        fprintf(stderr,"controls %d\n",total);
        return 0;
    }
#if N==7
    if(argc!=6&&argc!=8)return 1;
    int u=argc==8?atoi(argv[6]):0,v=argc==8?atoi(argv[7]):1;
    if(u<0||u>=3||v<0||v>6||v==3||u==v)return 1;
    bool symmetricPair=v==6-u;
    int ends=(1<<u)|(1<<(6-u)),high[3]={};
    auto start=chrono::steady_clock::now();
    int flip=atoi(argv[4]);
    for(int d=0;d<3;d++){
        len[d]=5;
        int t=atoi(argv[d+1]);
        // For a reversal-invariant pair pass a bitmask of the other
        // three high heights on each axis. Their order is irrelevant.
        if(symmetricPair){
            if(t<0||t>FULL||(t&ends)||pop(t)!=3)return 1;
            h[d][0]=u;h[d][1]=6-u;
            int j=2;
            EACH(k,t)h[d][j++]=k;
        }else{
            int a[]={u,6-u,v,6-v,t};
            copy(a,a+5,h[d]);
        }
        for(int j=0;j<5;j++){
            int k=h[d][j];
            if(k<0||k>=7||(high[d]>>k&1))return 1;
            high[d]|=1<<k;
        }
    }
    auto take=[&](Mask m){
        Board b(m);
        int deficit[2]={};
        for(int i=0;i<N;i++){
            if(pop(b.row[i])<2)deficit[0]|=1<<i;
            if(pop(b.col[i])<2)deficit[1]|=1<<i;
        }
        for(int d=0;d<3;d++){
            int r=(d+1)%3,c=(d+2)%3;
            int a=deficit[0]&high[r],w=deficit[1]&high[c];
            if(symmetricPair){
                // Non-shell planes have one deficit on each transverse
                // high triple. Shared line checks enforce the bijections.
                bool outer=a==ends&&w==ends;
                bool inner=!(ends&(a|w))&&pop(a)==1&&pop(w)==1;
                if(!outer&&!inner)continue;
                bool ok=true;
                for(int j=0;j<5;j++)if(!b.row[h[r][j]]||!b.col[h[c][j]])ok=false;
                if(ok)for(int i=outer?0:2;i<(outer?2:5);i++)pool[d][i].push_back(b);
                continue;
            }
            auto want=[&](int axis,int edge,int i){
                if(i==4)return 1<<h[axis][4];
                int side=(i&1)^((flip>>edge)&1);
                return (1<<h[axis][side])|(i<2?1<<h[axis][side+2]:0);
            };
            for(int i=0;i<5;i++)if(a==want(r,d,i)&&w==want(c,c,i)){
                bool ok=true;
                for(int j=0;j<5;j++)if(!b.row[h[r][j]]||!b.col[h[c][j]])ok=false;
                if(ok)pool[d][i].push_back(b);
            }
        }
        return false;
    };
    enumerate(0,11,take);
    for(auto &v:pool)for(int i=0;i<5;i++)printf("%zu ",v[i].size());
    puts("");
    solve(atoi(argv[5]));
    printf("nodes");
    for(int i=2;i<=15;i++)printf(" %lld",nodes[i]);
    printf(" seconds %.4f\n",chrono::duration<double>(chrono::steady_clock::now()-start).count());
#endif
    return 0;
}
#endif
