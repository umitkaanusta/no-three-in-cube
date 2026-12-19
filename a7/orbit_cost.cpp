// Minimum weighted involution overlap by selected size on one cell orbit.
// Each earlier neighbour appears in the masks for the bits of its weight.
#include <iostream>
#include <algorithm>
using namespace std;
int n,f[24],bits[24][8],width,best[25];
void visit(int start,int mask,int size,int cost){
    best[size]=min(best[size],cost);
    for(int i=start;i<n;i++){
        int delta=f[i];
        for(int b=0;b<width;b++)delta+=__builtin_popcount(mask&bits[i][b])<<(b+1);
        visit(i+1,mask|(1<<i),size+1,cost+delta);
    }
}
int main(){
    while(cin>>n>>width){
        if(n<1||n>24||width<1||width>8)return 1;
        for(int i=0;i<n;i++){
            cin>>f[i];
            for(int j=0;j<width;j++)cin>>bits[i][j];
        }
        fill(best,best+n+1,1000000);
        visit(0,0,0,0);
        for(int i=0;i<=n;i++)cout<<best[i]<<' ';
        cout<<'\n';
    }
}
