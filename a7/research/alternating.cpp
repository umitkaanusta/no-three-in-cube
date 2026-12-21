// clang++ -O3 -std=c++17 a7/research/alternating.cpp -o /tmp/alternating
#include <cstdio>
#include <algorithm>
#include <cstdint>
using Mask=uint64_t;
Mask through[49][49];
int a,b,path[15],best[2],globalBest[2],w[2][17];
long long countByLength[15];
Mask bit(int i){return Mask(1)<<i;}
void record(int n,int cycle){
    best[cycle]=std::max(best[cycle],n);
    if(n>globalBest[cycle]){
        globalBest[cycle]=n;
        w[cycle][0]=a; w[cycle][1]=b;
        std::copy(path,path+n,w[cycle]+2);
    }
}
void dfs(int n,Mask used,Mask banned){
    record(n,0);
    if(n>=4 && n%2==0 && (through[b][path[n-1]]&bit(path[0]))){
        record(n,1); ++countByLength[n];
        return;
    }
    if(n==14)return;
    Mask next=through[n%2?a:b][path[n-1]]&~banned;
    while(next){
        int v=__builtin_ctzll(next);next&=next-1;
        Mask ban=banned|bit(v),s=used;
        while(s){
            int i=__builtin_ctzll(s);s&=s-1;
            ban|=through[v][i];
        }
        path[n]=v;dfs(n+1,used|bit(v),ban);
    }
}
int main(){
    for(int i=0;i<49;i++)for(int j=0;j<49;j++)if(i!=j)
        for(int h=0;h<49;h++)
            if((j/7-i/7)*(h%7-i%7)==(h/7-i/7)*(j%7-i%7))through[i][j]|=bit(h);
    int hist[2][15]={};
    for(a=0;a<49;a++)for(b=0;b<49;b++)if(a!=b){
        best[0]=best[1]=0;
        for(int p=0;p<49;p++)if(!(through[a][b]&bit(p))){
            path[0]=p;dfs(1,bit(p),through[a][b]|bit(p));
        }
        for(int j=0;j<2;j++)hist[j][best[j]]++;
    }
    for(int j=0;j<2;j++){
        printf("%s max %d: ",j?"cycle":"path (closure allowed)",globalBest[j]);
        for(int i=0;i<globalBest[j]+2;i++)printf("%d%d ",w[j][i]/7,w[j][i]%7);
        puts("");
        for(int i=0;i<=14;i++)if(hist[j][i])printf("%d: %d pairs\n",i,hist[j][i]);
    }
    for(int i=4;i<=14;i+=2)printf("%d-cycles %lld\n",i,countByLength[i]/(2*i));
}
