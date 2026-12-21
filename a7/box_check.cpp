// Counterexample search independent of slab_box.cpp. Sort columns by
// their total only. Break row symmetry by grouping equal prefixes.
// Each vertical triple permits at most 8 units across any three columns.
#include <array>
#include <algorithm>
#include <cstdio>
#include <cassert>
#include <chrono>
using namespace std;
int triples[35][3],goal,required;
long long calls;
struct State {
    int sum[7]{},level[7]{},peak[35]{},second[35]{};
    int total=0,doubles=0;
    void next(int h,int last,int j,int v,int *col)const{
        if(total+v+(7-j)*2+(6-h)*last<goal)return;
        if(j!=7){
            int up=min({2,6-sum[j],last-v,goal-total-v});
            if(j&&level[j]==level[j-1])up=min(up,col[j-1]);
            for(int x=up;x>=0;x--){
                col[j]=x;next(h,last,j+1,v+x,col);
            }
            return;
        }
        if(total+v*(7-h)<goal)return;
        State t=*this;
        for(int i=0;i<35;i++){
            auto [a,b,c]=triples[i];
            int amount=col[a]+col[b]+col[c];
            if(amount+peak[i]+second[i]>8)return;
            t.peak[i]=max(peak[i],amount);
            t.second[i]=max(second[i],min(amount,peak[i]));
        }
        t.total+=v;
        for(int i=0;i<7;i++){
            t.sum[i]+=col[i];t.level[i]=3*level[i]+col[i];t.doubles+=col[i]==2;
        }
        if(t.doubles+(goal-t.total)/2<required)return;
        calls++;
        if(h==6){assert(t.total!=goal||t.doubles<required);return;}
        int other[7];
        t.next(h+1,v,0,0,other);
    }
};
int main(){
    int i=0;
    for(int a=0;a<7;a++)for(int b=0;b<a;b++)for(int c=0;c<b;c++){
        triples[i][0]=a;triples[i][1]=b;triples[i++][2]=c;
    }
    for(auto p:{pair{34,0},pair{33,1},pair{32,3},pair{31,4}}){
        auto start=chrono::steady_clock::now();
        goal=p.first;required=p.second;calls=0;
        int col[7];
        State{}.next(0,6,0,0,col);
        printf("%d %d %lld %.4f\n",goal,required,calls,chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
