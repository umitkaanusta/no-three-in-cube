// Search for nine or ten orbits under (1,1,1) mod 7 with every 3x3x3 sum <=9.
// Each orbit indexed by (y-x,z-x). Two of these have equal first index.
// Affine changes with common multiplier put those at (0,0),(0,1).
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace std;
constexpr int N=6125;
unsigned char add[49][N],s[12][N];
int target;
int lines[3][7],sel[11];
long long nodes[12];
int rot(int a){return (a*2)%128+a/64;}
void dfs(int d,int start){
    nodes[d]++;
    if(d==target){
        for(int i=0;i<target;i++)printf("%d ",sel[i]);
        puts("");return;
    }
    for(int i=start;i<=(d<2?d:49-(target-d));i++){
        int a=i/7,b=i%7,c=(b+7-a)%7;
        if(lines[0][a]==2||lines[1][b]==2||lines[2][c]==2)continue;
        bool ok=true;
        for(int k=0;k<N;k+=128){
            int m=0;
            for(int j=k;j<min(k+128,N);j++){
                s[d+1][j]=s[d][j]+add[i][j];
                m=max(m,int(s[d+1][j]));
            }
            if(m>9){ok=false;break;}
        }
        if(!ok)continue;
        sel[d]=i;
        lines[0][a]++;lines[1][b]++;lines[2][c]++;
        dfs(d+1,i+1);
        lines[0][a]--;lines[1][b]--;lines[2][c]--;
    }
}
int main(int argc,char**argv){
    target=argc==2?atoi(argv[1]):10;
    assert(target==9||target==10);
    vector<int> triples;
    for(int i=0;i<128;i++)if(__builtin_popcount(i)==3)triples.push_back(i);
    int k=0;
    for(int x:triples){
        int a=rot(x);
        while(a>x)a=rot(a);
        if(a<x)continue;
        for(int y:triples)for(int z:triples){
            for(int i=0;i<49;i++){
                int u=y,v=z;
                for(int j=i/7;j<7;j++)u=rot(u);
                for(int j=i%7;j<7;j++)v=rot(v);
                add[i][k]=__builtin_popcount(x&u&v);
            }
            k++;
        }
    }
    assert(k==N);
    dfs(0,0);
    for(auto n:nodes)fprintf(stderr,"%lld ",n);
    fprintf(stderr,"\n");
}
