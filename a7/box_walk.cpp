// Heuristic for avoiding ten in every Cartesian 3x3x3. No exclusion by this program.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
using namespace std;
constexpr int B=42875,W=(B+63)/64;
using Bits=array<unsigned long long,W>;
Bits mask[343],tight;
vector<int> boxes[343];
int occ[B],lines[343][3],cnt[147];
bool chosen[343];
void init(){
    vector<int> triples;
    for(int s=0;s<128;s++)if(__builtin_popcount(s)==3)triples.push_back(s);
    for(int p=0;p<343;p++){
        int x=p/49,y=p/7%7,z=p%7;
        lines[p][0]=7*y+z;lines[p][1]=49+7*x+z;lines[p][2]=98+7*x+y;
        int i=0;
        for(int a:triples)for(int b:triples)for(int c:triples){
            if((a>>x&1)&&(b>>y&1)&&(c>>z&1)){
                boxes[p].push_back(i);mask[p][i/64]|=1ULL<<(i%64);
            }
            i++;
        }
    }
}
void update(int p,int delta){
    chosen[p]=delta>0;
    for(int l:lines[p])cnt[l]+=delta;
    for(int i:boxes[p]){
        occ[i]+=delta;
        if(occ[i]==(delta>0?9:8))tight[i/64]^=1ULL<<(i%64);
    }
}
int excess(int p){
    int s=0;
    for(int i:boxes[p])s+=occ[i]>9;
    return s;
}
// Optional cyclic permutation mode. Axis excess costs ten per unit.
void cyclic(int seed,int steps){
 mt19937 gen(seed);
 vector<vector<int>> orbs;
 for(int p=0;p<343;p++){
 int q=p%49*7+p/49,r=q%49*7+q/49;
 if(p<q&&p<r)orbs.push_back({p,q,r});
 }
 int best=10000,cost=0;
 auto step=[&](int i,int d){
 int diff=0;
 for(int p:orbs[i]){
 for(int l:lines[p]) {cnt[l]+=d;diff+=10*d*(cnt[l]>(d==1?2:1));}
 for(int j:boxes[p]){occ[j]+=d;diff+=d*(occ[j]>(d==1?9:8));}
 }
 return diff;
 };
 shuffle(orbs.begin(),orbs.end(),gen);
 for(int i=0;i<25;i++)cost+=step(i,1);
 for(int k=0;k<steps;k++){
 int i=gen()%25,j=25+gen()%(orbs.size()-25);
 int diff=step(i,-1)+step(j,1);
 if(diff>0&&gen()>gen.max()*exp(-diff/(12*pow(.03,(k%20000)/20000.)))){step(j,-1);step(i,1);continue;}
 cost+=diff;swap(orbs[i],orbs[j]);
 if(cost<best){
 printf("%d -1 %d",k,cost);
 for(int a=0;a<25;a++)for(int p:orbs[a])printf(" %d",p);
 puts("");fflush(stdout);best=cost;if(!cost)break;
 }
 }
}
int main(int argc,char**argv){
    if(argc!=3)return 1;
    init();
    mt19937 rng(atoi(argv[1]));
    int steps=atoi(argv[2]),best=B*20;
    if(getenv("CYCLIC")){cyclic(atoi(argv[1]),steps);return 0;}
    vector<int> v;
    int x,y,z;
    while(scanf("%d%d%d",&x,&y,&z)==3){
        int p=49*x+7*y+z;
        assert(p>=0&&p<343&&!chosen[p]);
        update(p,1);v.push_back(p);
    }
    assert(v.size()==75);
    for(int c:cnt)assert(c<=2);
    int cost=0,accepted=0;
    for(int c:occ)cost+=max(0,c-9);
    for(int it=0;it<=steps;it++){
        if(cost<best){
            best=cost;
            printf("%d %d %d",it,accepted,best);
            for(int p:v)printf(" %d",p);
            puts("");fflush(stdout);
        }
        if(it==steps||!cost)break;
        // Bias removals toward overfull boxes.
        int i=rng()%75;
        if(rng()%4){
            int j=rng()%B;
            while(occ[j]<=9)j=(j+1)%B;
            while(!(mask[v[i]][j/64]>>(j%64)&1))i=rng()%75;
        }
        int p=v[i],q=rng()%343;
        if(chosen[q])continue;
        bool ok=true;
        for(int k=0;k<3;k++)if(lines[p][k]!=lines[q][k]&&cnt[lines[q][k]]>=2)ok=false;
        if(!ok)continue;
        int diff=-excess(p);
        for(int j=0;j<W;j++)diff+=__builtin_popcountll(mask[q][j]&tight[j]&~mask[p][j]);
        for(int j:boxes[p])if(occ[j]>9&&(mask[q][j/64]>>(j%64)&1))diff++;
        double temp=5*pow(.04,double(it%500000)/500000);
        if(diff>0&&rng()>rng.max()*exp(-diff/temp))continue;
        update(p,-1);update(q,1);v[i]=q;cost+=diff;accepted++;
    }
    for(int c:occ)cost-=max(0,c-9);
    assert(cost==0);
}
