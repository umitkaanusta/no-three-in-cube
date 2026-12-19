// Extend a shift-invariant core by arbitrary cells. Each viable new
// cell brings along all its shifts as candidates, by core invariance.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace std;
int lines[343][3],cnt[147],occ[42875],goal;
vector<int> boxes[343],core,freepts,extra;
long long nodes[16],ncore;
int point(int i,int x){return 49*x+7*((x+i/7)%7)+(x+i%7)%7;}
void init(){
    vector<int> triples;
    for(int i=0;i<128;i++)if(__builtin_popcount(i)==3)triples.push_back(i);
    for(int p=0;p<343;p++){
        int x=p/49,y=p/7%7,z=p%7;
        lines[p][0]=7*y+z;lines[p][1]=49+7*x+z;lines[p][2]=98+7*x+y;
        int k=0;
        for(int a:triples)for(int b:triples)for(int c:triples){
            if((a>>x&1)&&(b>>y&1)&&(c>>z&1))boxes[p].push_back(k);
            k++;
        }
    }
}
void step(int p,int d){
    for(int i:lines[p])cnt[i]+=d;
    for(int i:boxes[p])occ[i]+=d;
}
bool fits(int p){
    for(int i:lines[p])if(cnt[i]>=2)return false;
    for(int i:boxes[p])if(occ[i]>=9)return false;
    return true;
}
bool extend(int start,int need){
    nodes[extra.size()]++;
    if(!need)return true;
    for(int i=start;i+need<=int(freepts.size());i++){
        int p=freepts[i];
        if(!fits(p))continue;
        step(p,1);extra.push_back(p);
        if(extend(i+1,need-1))return true;
        extra.pop_back();step(p,-1);
    }
    return false;
}
int main(int argc,char**argv){
    if(argc!=3)return 1;
    int n=atoi(argv[1]);goal=atoi(argv[2]);
    assert(goal>=7*n&&goal-7*n<16);
    init();
    int i;
    while(scanf("%d",&i)==1){
        ncore++;
        bool used[49]{};
        for(int j=0;j<n;j++){
            if(j&&scanf("%d",&i)!=1)return 2;
            assert(i>=0&&i<49&&!used[i]);
            used[i]=true;
            for(int x=0;x<7;x++){
                int p=point(i,x);assert(fits(p));step(p,1);core.push_back(p);
            }
        }
        for(int j=0;j<49;j++)if(!used[j]&&fits(point(j,0)))
            for(int x=0;x<7;x++)freepts.push_back(point(j,x));
        if(extend(0,goal-7*n)){
            for(int p:core)printf("%d ",p);
            for(int p:extra)printf("%d ",p);
            puts("");break;
        }
        for(int p:core)step(p,-1);
        core.clear();freepts.clear();
    }
    fprintf(stderr,"cores %lld nodes",ncore);
    for(auto v:nodes)fprintf(stderr," %lld",v);
    fprintf(stderr,"\n");
}
