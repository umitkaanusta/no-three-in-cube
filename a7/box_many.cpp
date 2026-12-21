// Check sum of row weights - scale * number of dense squares <= bound
// in a 7x7 ternary matrix with row and column sums <=6. A dense square
// uses three arbitrary rows and columns and has sum >=9. Input as in
// check_box_many.cpp. Output improving matrices for weight discovery.
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
struct Row{int key,w;};
vector<Row> rows;
unsigned char penalty[1<<21];
int scale,bound,wt[7][4];
long long nodes[8],limit;
bool capped,found;
int chosen[7];
int ties[1<<21];
int equalmask(int k){
    int t=k^(k>>3);
    return ~(t|(t>>1)|(t>>2))&0111111;
}
int ascents(int k){
    int m=0;
    for(int j=0;j<18;j+=3)if(((k>>j)&7)>((k>>(j+3))&7))m|=1<<j;
    return m;
}
bool visit(int d,int score,int upper,int tied,int sums,int last){
    if(++nodes[d]>limit){capped=true;return true;}
    if(d==7){
        if(score>bound){
            for(int k:chosen)printf("%07o ",k);
            printf("%d\n",score);
            bound=score;found=true;
        }
        return false;
    }
    // Order the remaining rows greedily by marginal score. Each later
    // gain only decreases as more triples of rows become chargeable.
    // For ties, take the lexicographically largest greedy matrix over
    // all column permutations, reading rows from the high digit first.
    for(auto [r,w]:rows){
        if(score+(7-d)*min(w,upper)<=bound)break;
        if(ties[r]&tied)continue;
        if((sums>>1)&sums&r&02222222)continue; // 6+2 would carry
        int v=sums+r;
        if(v>=(1<<21)||penalty[v]==254)continue;
        int gain=w;
        for(int i=0;i<d&&score+(7-d)*gain>bound;i++)for(int j=0;j<i;j++){
            int p=penalty[r+chosen[i]+chosen[j]];
            if(p==255){gain=-1000000;break;}
            gain-=scale*p;
        }
        if(gain>upper||(gain==upper&&r>last)||score+(7-d)*gain<=bound)continue;
        chosen[d]=r;
        if(visit(d+1,score+gain,gain,tied&equalmask(r),v,r))return true;
    }
    return false;
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    limit=atoll(argv[1]);
    int cap;
    if(scanf("%d%d%d",&cap,&scale,&bound)!=3)return 1;
    if((cap!=0&&cap!=9)||scale<1||scale>1000||abs(bound)>100000)return 1;
    for(int h=0;h<=6;h++)for(int q=0;q<=h/2;q++)
        if(scanf("%d",&wt[h][q])!=1||abs(wt[h][q])>50000)return 1;
    for(int k=0;k<(1<<21);k++){
        int v[7],sum=0,q=0,m=0;
        for(int i=0;i<7;i++){
            v[i]=(k>>(3*i))&7;sum+=v[i];q+=v[i]==2;m=max(m,v[i]);
        }
        if(m>=7){penalty[k]=254;continue;}
        if(m<=2&&sum<=6){rows.push_back({k,wt[sum][q]});ties[k]=ascents(k);}
        int p=0;
        for(int i=0;i<7;i++)for(int j=0;j<i;j++)for(int h=0;h<j;h++){
            int x=v[i]+v[j]+v[h];if(x>=9)p++;if(cap&&x>9)p=255;
        }
        penalty[k]=min(255,p);
    }
    sort(rows.begin(),rows.end(),[](Row a,Row b){return a.w!=b.w?a.w>b.w:a.key>b.key;});
    auto start=chrono::steady_clock::now();
    visit(0,0,100000,0111111,0,0);
    for(auto n:nodes)printf("%lld ",n);
    printf("%.4f %s\n",chrono::duration<double>(chrono::steady_clock::now()-start).count(),capped?"capped":found?"found":"excluded");
    return capped?2:found?1:0;
}
