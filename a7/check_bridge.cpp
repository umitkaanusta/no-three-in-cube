// Replay the three known planes of a positive control, then complete freely.
#define VIEWS_LIBRARY
#include "two_views.cpp"
int main(){
    setup();
    int goal;
    if(scanf("%d",&goal)!=1)abort();
    Search t;
    Stack want{};
    for(int i=0;i<goal;i++){
        int id;
        if(scanf("%d",&id)!=1||id<0||id>=N*CELLS)abort();
        want[id/CELLS]|=bit(id%CELLS);
        t.row[id/CELLS][id/N%N]++;
        t.col[id/CELLS][id%N]++;
    }
    if(verify(want)!=goal)abort();
    Stack s{};
    for(int h:{1,3}){
        vector<Mask> v;
        t.generate(v,h,0,0,ALL);
        if(count(v.begin(),v.end(),want[h])!=1)abort();
        s[h]=want[h];
    }
    int seen=0,hits=0;
    long long nodes=0;
    Profile P{goal,13,{}};
    fill(P.size,P.size+N,-1);
    auto found=[&](const Stack& a){hits+=a==want;};
    enumerate(forbidden(s,10,2),pop(want[2]),[&](Mask m){
        if(m==want[2]){
            seen++;
            s[2]=m;
            complete(s,14,P,nodes,found);
        }
        return false;
    });
    if(hits!=1||seen!=1)abort();
    printf("known %d nodes %lld\n",hits,nodes);
}
