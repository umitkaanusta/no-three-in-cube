// Independent bounded-distance search. Input comes from model.grid_lines.
// A target at distance k adds k+gain new points, in decreasing order of
// their initial secant counts. Activated pairs force old points out.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using Bits=__uint128_t;
int W,M,limit,goal;
vector<Bits> old[343];
Bits forced[343][343];
vector<int> blocks[343][343];
int order[343],banned[343],picked[343];
long long nodes;
int weight(Bits x){
    return __builtin_popcountll(x)+__builtin_popcountll(x>>64);
}
bool grow(int start,int depth,Bits gone,Bits keep){
    nodes++;
    if(depth==goal){
        printf("HIT");
        for(int i=0;i<depth;i++)printf(" %d",picked[i]);
        puts("");
        return true;
    }
    int need=goal-depth;
    // Screen suffix against the exact costs from old and new pairs.
    struct Choice { Bits remove; int index; };
    Choice options[343];
    int count=0;
    for(int j=start;j<M;j++){
        if(count+M-j<need)return false;
        int p=order[j];
        if(banned[p])continue;
        Bits remove=gone;
        for(int i=0;i<depth;i++)remove|=forced[picked[i]][p];
        if(remove&keep)continue;
        int cost=weight(remove);
        for(Bits e:old[p])if(!(e&remove)){
            if((e&keep)==e){cost=limit+1;break;}
            if(++cost>limit)break;
        }
        if(cost<=limit)options[count++]={remove,j};
    }
    for(int a=0;a<=count-need;a++){
        int j=options[a].index,p=order[j];
        picked[depth]=p;
        for(int i=0;i<depth;i++)for(int q:blocks[picked[i]][p])banned[q]++;
        auto cover=[&](auto &self,int r,Bits del,Bits fixed)->bool{
            for(;r<int(old[p].size());r++){
                Bits e=old[p][r];
                if(e&del)continue;
                Bits x=e&-e,y=e^x;
                if(!(x&fixed)&&self(self,r+1,del|x,fixed))return true;
                if(y&fixed)return false;
                fixed|=x;
                del|=y;
            }
            return grow(j+1,depth+1,del,fixed);
        };
        if(cover(cover,0,options[a].remove,keep))return true;
        for(int i=0;i<depth;i++)for(int q:blocks[picked[i]][p])banned[q]--;
    }
    return false;
}

int main(int argc,char **argv){
    if(argc!=3)return 1;
    limit=atoi(argv[1]);goal=limit+atoi(argv[2]);
    int lines;
    if(scanf("%d%d%d",&W,&M,&lines)!=3||W>=128||M>343)return 1;
    for(int k=0;k<lines;k++){
        int len;if(scanf("%d",&len)!=1)return 1;
        Bits A=0;
        vector<int> B;
        while(len--){
            int x;if(scanf("%d",&x)!=1)return 1;
            if(x<W)A|=Bits(1)<<x;
            else B.push_back(x-W);
        }
        assert(weight(A)<=2);
        for(int i:B){
            if(weight(A)==2)old[i].push_back(A);
            for(int j:B)if(i!=j){
                forced[i][j]=A;
                for(int p:B)if(p!=i&&p!=j)blocks[i][j].push_back(p);
            }
        }
    }
    for(int i=0;i<M;i++)order[i]=i;
    stable_sort(order,order+M,[](int i,int j){return old[i].size()>old[j].size();});
    bool hit=grow(0,0,0,0);
    printf("distance %d need %d nodes %lld hit %d\n",limit,goal,nodes,hit);
}
