// Under ceiling 11 keep five 11-planes on each of two axes. Enumerate
// seven units of missing line capacity in the 5x5 intersection.
// Each output mask lists placements witnessing a union of at least 31.
// Pass a mask to check a cover, or no arguments for lower-bound witnesses.
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <vector>
using namespace std;
using Mask=uint64_t;
using Five=array<int,5>;
vector<Five> heights;
int pairId[7][7];
Mask hit[12][4][243];
int power[]={1,3,9,27,81};
void setup(){
    int next=0;
    for(int i=0;i<7;i++)for(int j=i+1;j<7;j++)if(i+j<=6){
        pairId[i][j]=pairId[6-j][6-i]=next++;
        Five h{};
        int n=0;
        for(int k=0;k<7;k++)if(k!=i&&k!=j)h[n++]=k;
        heights.push_back(h);
    }
    if(next!=12)abort();
    for(int s=0;s<12;s++)for(int v=0;v<243;v++)for(int i=0;i<5;i++)for(int j=i+1;j<5;j++){
        if(v/power[i]%3+v/power[j]%3<2)continue;
        int p=pairId[heights[s][i]][heights[s][j]];
        for(int d=0;d<4;d++)hit[s][d][v]|=Mask(1)<<(12*d+p);
    }
}
long long matrices,placements,misses;
// With a second mask, report every set of hits missing the cover.
// Only an exact match to that exceptional mask is permitted.
Mask cover,exceptionMask;
map<Mask,long long> uncovered;
map<Mask,pair<int,Five>> clauses;
Five row{},col{},rs{},cs{};
void record(){
    matrices++;
    for(int a=0;a<12;a++)for(int b=a;b<(cover?12:a+1);b++){
        Mask m=0;
        for(int i=0;i<5;i++){
            int x=heights[a][i],y=heights[b][i];
            m|=hit[b][min(x,6-x)][row[i]]|hit[a][min(y,6-y)][col[i]];
        }
        if(!m)abort();
        placements++;
        if(cover){
            if(!(m&cover)){
                if(exceptionMask)uncovered[m]++;
                misses+=m!=exceptionMask;
            }
        }
        else if(__builtin_popcountll(m)<=3)clauses.try_emplace(m,a,row);
    }
}
void visit(int start,int left){
    if(!left){record();return;}
    for(int cell=start;cell<25;cell++){
        int i=cell/5,j=cell%5;
        if(rs[i]>=3||cs[j]>=3||row[i]/power[j]%3==2)continue;
        rs[i]++;cs[j]++;row[i]+=power[j];col[j]+=power[i];
        visit(cell,left-1);
        rs[i]--;cs[j]--;row[i]-=power[j];col[j]-=power[i];
    }
}
int main(int argc,char**argv){
    if(argc>3)return 1;
    if(argc==3 && !(exceptionMask=strtoull(argv[2],nullptr,0)))return 1;
    if(argc>=2 && !(cover=strtoull(argv[1],nullptr,0)))return 1;
    setup();
    auto start=chrono::steady_clock::now();
    visit(0,7);
    for(auto [m,num]:uncovered)printf("exception %#llx %lld\n",(unsigned long long)m,num);
    for(auto &[m,w]:clauses){
        printf("%llu %d",(unsigned long long)m,w.first);
        for(int v:w.second)printf(" %d",v);
        puts("");
    }
    fprintf(stderr,"matrices %lld placements %lld misses %lld clauses %zu seconds %.4f\n",
            matrices,placements,misses,clauses.size(),chrono::duration<double>(chrono::steady_clock::now()-start).count());
    return misses!=0;
}
