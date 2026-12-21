#include <cassert>
// Compare all three adaptive branch lists on exactly the same saved
// prefix. No recursion, so the code never needs to rotate a child back.
#define BUDGET_LIBRARY
#include "budget.cpp"
#include <iostream>
#include <sstream>
using namespace budget;
struct View {
    Node u;
    Stack avail{};
    void build(const Node& src,const Mask free[],const int cap[],int axis){
        for(int i=0;i<N;i++){
            if(!axis){
                u.s[i]=src.s[i];avail[i]=free[i];u.xcap[i]=cap[i];
                continue;
            }
            EACH(k,src.s[i]|free[i]){
                int j=axis==1?k/N:k%N,t=axis==1?k%N:k/N;
                (src.s[i]&bit(k)?u.s:avail)[j]|=bit(i*N+t);
            }
        }
        u.done=!axis?src.done:axis==1?1<<src.J:0;
        if(!axis)return;
        for(int j=0;j<N;j++){
            EACH(p,u.s[j])EACH(q,u.s[j]&(bit(p)-1))avail[j]&=~line[p][q];
            u.xcap[j]=capacity(u.s[j],avail[j],axis==1?src.ycap[j]:src.zcap,pop(u.s[j]));
            if(u.done>>j&1)assert(!avail[j]);
        }
    }
    size_t count(){
        int slack=accumulate(u.xcap,u.xcap+N,0)-goal;
        vector<Mask> boards;
        while(slack>=0){
            int h=-1;
            double best=1e99;
            EACH(i,FULL^u.done){
                int v=u.xcap[i],k=v-pop(u.s[i]);
                double cost=choose[pop(avail[i])][k]*density[v];
                if(cost<best)h=i,best=cost;
            }
            int v=u.xcap[h];
            partialS(u,avail.data(),h,v,1,boards);
            if(v==pop(u.s[h]))break;
            u.xcap[h]--;slack--;
        }
        return boards.size();
    }
};
int main(){
    setup();scores();
    string row;
    while(getline(cin,row)){
        istringstream f(row);
        string tag;
        f>>tag;if(tag!="SNAP")continue;
        Node u;
        int id,parent,probe,depth,slack;
        size_t fan;
        double weight;
        f>>id>>parent>>probe>>depth>>fan>>goal>>u.J>>slack>>u.done>>u.zcap>>weight;
        Stack avail; int cap[N];
        auto read=[&](auto& arr){f>>tag;for(auto &v:arr)f>>v;};
        read(u.s);read(avail);read(cap);read(u.xcap);read(u.ycap);
        assert(f&&u.J>=0&&depth==pop(u.done));
        printf("%d %d %d",id,depth,slack);
        for(int d=0;d<3;d++){
            View v;v.build(u,avail.data(),cap,d);
            auto start=chrono::steady_clock::now();
            auto n=v.count();
            double t=chrono::duration<double>(chrono::steady_clock::now()-start).count();
            if(!d)assert(n==fan);
            printf(" %zu %.8g",n,t);
        }
        puts("");fflush(stdout);
    }
}
