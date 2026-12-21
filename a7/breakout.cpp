// Fixed-cardinality local search. A violated line chooses the deletion
// candidates. Penalize lines that stay violated at local minima.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
constexpr int MAX=343, L=5000;
int n,k,m,steps,occ[L],pen[L],cost[MAX],tabu[MAX],loc[L],excess;
bool used[MAX];
vector<int> cells[L],through[MAX],bad;
mt19937 rng;
void alter(int p,int d){
    used[p]=d>0;
    for(int l:through[p]){
        int was=occ[l];
        occ[l]+=d;
        if(min(was,occ[l])==1)
            for(int q:cells[l])cost[q]+=d*pen[l];
        if(max(was,occ[l])>=3)excess+=d;
        if(min(was,occ[l])!=2)continue;
        if(d>0){
            loc[l]=bad.size();
            bad.push_back(l);
        }else{
            bad[loc[l]]=bad.back();
            loc[bad.back()]=loc[l];
            bad.pop_back();
        }
    }
}

void snapshot(int t){
    int check=0;
    for(int l=0;l<m;l++){
        int count=0;
        for(int q:cells[l])count+=used[q];
        assert(count==occ[l]);
        check+=max(0,count-2);
    }
    assert(check==excess&&accumulate(used,used+n,0)==k);
    printf("%d %d",t,excess);
    for(int p=0;p<n;p++)if(used[p])printf(" %d",p);
    puts("");fflush(stdout);
}

int main(int argc,char**argv){
    if(argc!=4||scanf("%d%d%d",&n,&k,&m)!=3||n>MAX||m>L)return 1;
    steps=atoi(argv[1]);rng.seed(atoi(argv[2]));
    int tenure=atoi(argv[3]);
    for(int l=0;l<m;l++){
        int size,p;
        if(scanf("%d",&size)!=1)return 1;
        while(size--){
            if(scanf("%d",&p)!=1)return 1;
            cells[l].push_back(p);
            through[p].push_back(l);
        }
        pen[l]=1;
    }
    for(int i=0;i<k;i++){
        int p;
        if(scanf("%d",&p)!=1||used[p])return 1;
        alter(p,1);
    }
    int best=excess;
    snapshot(0);
    for(int t=1;t<=steps&&!bad.empty();t++){
        int l=bad[rng()%bad.size()];
        int a=-1,b=-1,delta=1000000,ties=0;
        for(int p:cells[l])if(used[p]){
            int gain=0;
            for(int h:through[p])if(occ[h]>=3)gain+=pen[h];
            alter(p,-1);
            for(int q=0;q<n;q++)if(!used[q]&&q!=p&&t>=tabu[q]){
                int diff=cost[q]-gain;
                if(diff>delta)continue;
                if(diff<delta)delta=diff,ties=0;
                if(rng()%++ties==0)a=p,b=q;
            }
            alter(p,1);
        }
        if(a<0)return 2;
        if(delta>=0&&rng()%4==0)for(int h:bad){
            pen[h]++;
            for(int p:cells[h])cost[p]++;
        }
        if(t%512==0)for(int h=0;h<m;h++)if(pen[h]>1){
            pen[h]--;
            if(occ[h]>=2)for(int p:cells[h])cost[p]--;
        }
        alter(a,-1);alter(b,1);
        tabu[a]=t+1+(tenure?rng()%tenure:0);
        if(excess<best){
            best=excess;
            snapshot(t);
        }
    }
}
