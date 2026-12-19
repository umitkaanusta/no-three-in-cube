// Exact best excess within a small exchange radius of an axis-legal input.
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
constexpr int B=42875,W=(B+63)/64;
using U=unsigned long long;
U masks[343][W],tight[W];
vector<int> boxes[343],inside,outside;
int lines[343][3],cnt[147],occ[B],cost,best;
bool used[343];
long long nodes,leaves,tries;
void step(int p,int d){
    used[p]=d>0;
    for(int l:lines[p])cnt[l]+=d;
    for(int j:boxes[p]){
        occ[j]+=d;
        if(occ[j]==(d==1?9:8))tight[j/64]^=1ULL<<(j%64);
        if(occ[j]>(d==1?9:8))cost+=d;
    }
}
int marginal(int p,int budget){
    tries++;
    for(int l:lines[p])if(cnt[l]>=2)return budget+1;
    int m=0;
    for(int j=0;j<W;j++){
        m+=__builtin_popcountll(tight[j]&masks[p][j]);
        if(m>budget)break;
    }
    return m;
}
using List=vector<pair<int,int>>;
void add(const List& a,int first,int left){
    nodes++;
    for(int i=first;i+left<=int(a.size());i++){
        if(cost+left*a[i].first>=best)break;
        int p=a[i].second;
        if(cost+marginal(p,best-cost-1)+(left-1)*a[i].first>=best)continue;
        step(p,1);
        if(left==1){
            best=cost;
            printf("best %d",best);
            for(int q=0;q<343;q++)if(used[q])printf(" %d",q);
            puts("");fflush(stdout);
        }else add(a,i+1,left-1);
        step(p,-1);
    }
}
void remove_set(int first,int left,int k){
    if(left){
        for(int i=first;i+left<=int(inside.size());i++){
            step(inside[i],-1);
            remove_set(i+1,left-1,k);
            step(inside[i],1);
        }
        return;
    }
    leaves++;
    if(cost>=best)return;
    List a;
    for(int p:outside){
        int m=marginal(p,best-cost-1);
        if(m+cost<best)a.emplace_back(m,p);
    }
    sort(a.begin(),a.end());
    add(a,0,k);
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    vector<int> t;
    for(int i=0;i<128;i++)if(__builtin_popcount(i)==3)t.push_back(i);
    for(int p=0;p<343;p++){
        int x=p/49,y=p/7%7,z=p%7,j=0;
        lines[p][0]=7*y+z;lines[p][1]=49+7*x+z;lines[p][2]=98+7*x+y;
        for(int a:t)for(int b:t)for(int c:t){
            if((a>>x&1)&&(b>>y&1)&&(c>>z&1)){
                boxes[p].push_back(j);masks[p][j/64]|=1ULL<<(j%64);
            }
            j++;
        }
    }
    int p;
    while(scanf("%d",&p)==1){
        assert(p>=0&&p<343&&!used[p]);inside.push_back(p);step(p,1);
    }
    for(int n:cnt)assert(n<=2);
    for(int i=0;i<343;i++)if(!used[i])outside.push_back(i);
    best=cost;
    for(int k=1;k<=atoi(argv[1]);k++){
        nodes=leaves=tries=0;
        auto start=chrono::steady_clock::now();
        remove_set(0,k,k);
        printf("radius %d best %d deletions %lld nodes %lld tries %lld seconds %.4f\n",k,best,leaves,nodes,tries,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
