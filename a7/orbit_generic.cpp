// Minimize the sum of involution overlaps minus five times population
// on the 48-cell orbit. Six blocks indexed by permutations of 1,2,3.
// Input gives the three swapped position pairs for each parity block.
#include <cstdio>
#include <algorithm>
using namespace std;
struct Pattern {
    int count[3][2]{},cost;
} p[81];
int edge[3][3];
int main(){
    for(auto &row:edge)for(auto &k:row)if(scanf("%d",&k)!=1||k<0||k>=3)return 1;
    // A sign triple up to global reversal can be written (+,u,v).
    // The three bits indicate opposite signs on 01,02,12.
    for(int i=0;i<81;i++){
        int s=0,r=i;
        for(int j=0;j<4;j++){
            int t=r%3,u=j/2,v=j%2;
            s+=t;r/=3;
            p[i].count[0][u]+=t;p[i].count[1][v]+=t;p[i].count[2][u^v]+=t;
        }
        p[i].cost=s*(s-6);
    }
    int best=0;
    for(auto &a:p)for(auto &b:p)for(auto &c:p){
        const Pattern *left[]={&a,&b,&c};
        int val=a.cost+b.cost+c.cost;
        for(int j=0;j<3;j++){
            int low=0;
            for(auto &r:p){
                int t=r.cost;
                for(int i=0;i<3;i++){
                    int k=edge[i][j];
                    for(int h=0;h<2;h++)t+=2*r.count[k][h]*left[i]->count[k][h];
                }
                low=min(low,t);
            }
            val+=low;
        }
        best=min(best,val);
    }
    printf("%d\n",best);
}
