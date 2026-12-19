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
void dfs(int d,int score,int previous){
    if(++nodes[d]>budget){puts("capped");exit(2);}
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
        int k=key(c.v);
        for(int i=1;i<d&&ok;i++)for(int j=0;j<i;j++){
            int p=costs[k+code[i]+code[j]];
            g-=scale*p;
            if(p==255||score+(7-d)*g<=bound){ok=false;break;}
        }
        if(!ok||g>previous)continue;
        mat[d]=c.v;code[d]=k;
        for(int j=0;j<7;j++)totals[j]+=c.v[j];
        dfs(d+1,score+g,g);
        for(int j=0;j<7;j++)totals[j]-=c.v[j];
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    budget=atoll(argv[1]);
    if(scanf("%d%d%d",&limit,&scale,&bound)!=3)return 1;
    for(int i=0;i<=6;i++)for(int j=0;j<=i/2;j++)if(scanf("%d",&weight[i][j])!=1)return 1;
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
