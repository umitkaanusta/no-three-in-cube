// Audit all seven-triple profiles with edge multiplicities <=5.
// Input: family, followed by permutations preserving it (see weave_cover.py).
#include <array>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <cassert>
using namespace std;
using Profile=array<int,7>;
Profile sizeOf,degree;
vector<Profile> group;
bool good[7][7][7];
int id[7][7],remaining[35],x[21],y[21],family;
int qmax[]={0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,11,10,9,7,6,5,4,3,2,0};
vector<int> includesEdge[21];
long long calls,profiles,live;

bool possible(int todo,int need){
    calls++;
    if(need<=0)return true;
    int sum=0,chosen=-1,small=6;
    for(int mask=todo;mask;mask&=mask-1){
        int j=__builtin_ctz(mask);
        int v=min(5,min(degree[x[j]],degree[y[j]]));
        for(int t:includesEdge[j])v=min(v,remaining[t]);
        sum+=v;
        if(v<small){small=v;chosen=j;}
    }
    if(sum<need)return false;
    for(int v=small;v>=0;v--){
        degree[x[chosen]]-=v;degree[y[chosen]]-=v;
        for(int t:includesEdge[chosen])remaining[t]-=v;
        bool ok=possible(todo^(1<<chosen),need-v);
        degree[x[chosen]]+=v;degree[y[chosen]]+=v;
        for(int t:includesEdge[chosen])remaining[t]+=v;
        if(ok)return true;
    }
    return false;
}

void generate(int d,int left){
    if(d<7){
        int cap=min(14,left);
        for(int a=0;a<d;a++)for(int b=a+1;b<d;b++)
            if(!good[a][b][d])cap=min(cap,34-sizeOf[a]-sizeOf[b]);
        for(int s=max(0,left-14*(6-d));s<=cap;s++){
            sizeOf[d]=s;
            generate(d+1,left-s);
        }
        return;
    }
    for(auto &p:group){
        Profile alt;
        for(int i=0;i<7;i++)alt[i]=sizeOf[p[i]];
        if(alt<sizeOf)return;
    }
    profiles++;
    int k=0;
    for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++)
        if(!good[a][b][c])remaining[k++]=qmax[sizeOf[a]+sizeOf[b]+sizeOf[c]];
    degree=sizeOf;
    if(possible((1<<21)-1,26)){
        live++;printf("%d",family);
        for(int s:sizeOf)printf(" %d",s);
        puts("");fflush(stdout);
    }
}
int main(){
    int j=0;
    for(int a=0;a<7;a++)for(int b=a+1;b<7;b++){x[j]=a;y[j]=b;id[a][b]=j++;}
    int n;
    while(scanf("%d",&n)==1){
        for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++)good[a][b][c]=false;
        for(int t=0;t<7;t++){
            int a,b,c;
            if(scanf("%d%d%d",&a,&b,&c)!=3)return 1;
            good[a][b][c]=true;
        }
        group.resize(n);
        for(auto &p:group)for(int &v:p)if(scanf("%d",&v)!=1)return 1;
        for(auto &v:includesEdge)v.clear();
        int k=0;
        for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++)if(!good[a][b][c]){
            for(int e:{id[a][b],id[a][c],id[b][c]})includesEdge[e].push_back(k);
            k++;
        }
        assert(k==28);
        generate(0,75);
        family++;
    }
    fprintf(stderr,"families %d profiles %lld edge nodes %lld live %lld\n",family,profiles,calls,live);
}
