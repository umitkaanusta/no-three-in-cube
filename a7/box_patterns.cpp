// One representative per orbit of subsets of the 3x3x3 box,
// modulo independent level permutations and permutations of axes.
#include <algorithm>
#include <array>
#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std;
using Map=array<int,27>;
vector<Map> group;
int lines[27][3],small[27];
vector<bool> seen(1<<27);
int limit;
void visit(int m,int at,int size){
    if(!seen[m]){
        for(auto &g:group){
            int t=0;
            for(int v=m;v;v&=v-1)t|=1<<g[__builtin_ctz(v)];
            seen[t]=true;
        }
        printf("%d\n",m);
    }
    if(size==limit)return;
    for(int i=at;i<27;i++){
        bool ok=true;
        for(int l:lines[i])if(__builtin_popcount(l&m)==2)ok=false;
        if(ok)visit(m|(1<<i),i+1,size+1);
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    limit=atoi(argv[1]);
    vector<array<int,3>> perms;
    array<int,3> a={0,1,2};
    do{perms.push_back(a);}while(next_permutation(a.begin(),a.end()));
    for(auto p:perms)for(auto x:perms)for(auto y:perms)for(auto z:perms){
        Map g;
        for(int i=0;i<27;i++){
            int v[]={i/9,i/3%3,i%3};
            g[i]=9*x[v[p[0]]]+3*y[v[p[1]]]+z[v[p[2]]];
        }
        group.push_back(g);
    }
    for(int i=0;i<27;i++)for(int j=0;j<27;j++)for(int d=0;d<3;d++)
        if((i/9==j/9||d==0)&&(i/3%3==j/3%3||d==1)&&(i%3==j%3||d==2))lines[i][d]|=1<<j;
    visit(0,0,0);
}
