// Independent check of the two row weight inequalities. Ordinary arrays,
// no tie-breaking between rows of equal marginal gain. The input is
// cap (0 or 9), multiplier, bound and the 16 row weights.
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using Row=array<int,7>;
struct Choice {Row v;int weight;};
vector<Choice> choices;
Row mat[7],totals;
int limit,scale,bound,weight[7][4];
long long nodes[8],budget;
void gen(Row v,int j,int sum,int doubles){
    if(j==7){
        choices.push_back({v,weight[sum][doubles]});return;
    }
    for(int i=0;i<=2&&sum+i<=6;i++){
        v[j]=i;gen(v,j+1,sum+i,doubles+(i==2));
    }
}
// Precompute directly over column totals for each triple of rows.
unsigned char costs[823543];
int key(const Row& v){
    int k=0;for(int x:v)k=k*7+x;return k;
}
int code[7];
// In overlap mode give every unit of multiplicity a separate bit.
// Reconstruct all dense squares directly on each prefix with at least two dense squares.
bool overlap;
bool shares_four(int d){
    using Mask=__uint128_t;
    Mask cells[7][7]{};
    int b=0;
    for(int i=0;i<d;i++)for(int j=0;j<7;j++)
        for(int k=0;k<mat[i][j];k++)cells[i][j]|=Mask(1)<<b++;
    vector<Mask> seen;
    for(int r=0;r<(1<<d);r++)if(__builtin_popcount(r)==3)
        for(int c=0;c<128;c++)if(__builtin_popcount(c)==3){
            Mask m=0;
            for(int i=r;i;i&=i-1)for(int j=c;j;j&=j-1)
                m|=cells[__builtin_ctz(i)][__builtin_ctz(j)];
            if(__builtin_popcountll(m)<9)continue; // at most 42 units
            for(auto a:seen)if(__builtin_popcountll(a&m)>=4)return true;
            seen.push_back(m);
        }
    return false;
}
void dfs(int d,int score,int previous,int dense=0){
    if(++nodes[d]>budget){puts("capped");exit(2);}
    if(overlap&&dense>=2&&shares_four(d))return;
    if(d==7){puts("counterexample");exit(1);}
    bool tie[7]{};
    for(int j=1;j<7;j++){
        tie[j]=true;
        for(int i=0;i<d;i++)if(mat[i][j]!=mat[i][j-1])tie[j]=false;
    }
    for(auto &c:choices){
        int g=c.weight;
        if(score+(7-d)*g<=bound)break;
        bool ok=true;
        for(int j=0;j<7;j++)if(totals[j]+c.v[j]>6||(tie[j]&&c.v[j]>c.v[j-1])){ok=false;break;}
        if(!ok)continue;
        int k=key(c.v),n=dense;
        for(int i=1;i<d&&ok;i++)for(int j=0;j<i;j++){
            int p=costs[k+code[i]+code[j]];
            g-=scale*p;n+=p;
            if(p==255||score+(7-d)*g<=bound){ok=false;break;}
        }
        if(!ok||g>previous)continue;
        mat[d]=c.v;code[d]=k;
        for(int j=0;j<7;j++)totals[j]+=c.v[j];
        dfs(d+1,score+g,g,n);
        for(int j=0;j<7;j++)totals[j]-=c.v[j];
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    budget=atoll(argv[1]);
    if(scanf("%d%d%d",&limit,&scale,&bound)!=3)return 1;
    for(int i=0;i<=6;i++)for(int j=0;j<=i/2;j++)if(scanf("%d",&weight[i][j])!=1)return 1;
    overlap=limit==9&&scale==0;
    gen({},0,0,0);
    sort(choices.begin(),choices.end(),[](const Choice&a,const Choice&b){return a.weight>b.weight;});
    for(int k=0;k<823543;k++){
        Row a;int t=k;
        for(int &e:a){e=t%7;t/=7;}
        sort(a.begin(),a.end());
        if(limit&&a[4]+a[5]+a[6]>limit){costs[k]=255;continue;}
        for(int i=0;i<7;i++)for(int j=0;j<i;j++)for(int h=0;h<j;h++)
            costs[k]+=a[i]+a[j]+a[h]>=9;
    }
    auto start=chrono::steady_clock::now();
    dfs(0,0,1000000);
    for(auto n:nodes)printf("%lld ",n);
    printf("%.4f excluded\n",chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
