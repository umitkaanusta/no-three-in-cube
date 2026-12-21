// Heuristic only. Seek a single set satisfying both families of slab
// inequalities. Ignore geometric lines except those parallel to axes.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
using namespace std;
int wt[2][7][4],bound[2];
struct Term {int axis,row;unsigned mask;};
vector<Term> terms;
int linecnt[3][7][7],levels[3][7];
bool used[343],pairfam[2];
int point[75];
int excess(int x){return max(0,x-2);}
int conflicts;
void change(int p,int delta){
    int c[]={p/49,p/7%7,p%7};
    used[p]=delta>0;
    for(int i=0;i<3;i++){
        levels[i][c[i]]+=delta;
        auto& v=linecnt[i][c[(i+1)%3]][c[(i+2)%3]];
        conflicts-=excess(__builtin_popcount(v));
        v^=1<<c[i];
        conflicts+=excess(__builtin_popcount(v));
    }
}
double score(){
    double total=40*conflicts;
    for(int i=0;i<2;i++)if(pairfam[i])
        for(int j=0;j<2;j++)total+=30*max(0,11-levels[i][j]);
    for(auto [a,r,m]:terms){
        int s=-bound[0],t=-bound[1];
        for(int i=0;i<7;i++){
            int h=0,q=0;
            for(int j=0;j<7;j++){
                int n=__builtin_popcount(m&(r?linecnt[a][j][i]:linecnt[a][i][j]));
                h+=n;q+=n==2;
            }
            if(h>6||q>3)continue;
            s+=wt[0][h][q];t+=wt[1][h][q];
        }
        total+=(max(0,s)+max(0,t))*0.0001;
    }
    return total;
}
int main(int argc,char**argv){
    if(argc!=5)return 1;
    for(int b=0;b<2;b++){
        if(scanf("%d",&bound[b])!=1)return 1;
        for(int i=0;i<=6;i++)for(int j=0;j<=i/2;j++)if(scanf("%d",&wt[b][i][j])!=1)return 1;
    }
    int both=atoi(argv[4]);
    for(int a=0;a<2;a++){
        pairfam[a]=argv[1][a]=='A';
        for(unsigned m=0;m<128;m++)if(__builtin_popcount(m)==3){
            int k=__builtin_popcount(m&(pairfam[a]?3:15));
            if(pairfam[a]?k==2:k==3||k==0)continue;
            terms.push_back({a,a,m});
            if(both)terms.push_back({a,1-a,m});
        }
    }
    mt19937 gen(atoi(argv[2]));
    for(int &p:point){do{p=gen()%343;}while(used[p]);change(p,1);}
    double best=1e9,e=score();
    for(int it=0;it<atoi(argv[3]);it++){
        int i=gen()%75,p=point[i],q=gen()%343;
        if(used[q])continue;
        change(p,-1);change(q,1);
        double v=score();
        if(v>e&&gen()>gen.max()*exp((e-v)/(3*pow(.004,(it%250000)/250000.)))){
            change(q,-1);change(p,1);continue;
        }
        point[i]=q;e=v;
        if(v<best){
            best=v;printf("%d %.4f %d",it,v,conflicts);
            for(int a:point)printf(" %d",a);
            puts("");fflush(stdout);if(!v)break;
        }
    }
}
