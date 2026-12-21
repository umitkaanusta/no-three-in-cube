// Second enumeration: append columns one entry at a time in decreasing
// column sum order, sorting rows with equal prefixes. Represent individual
// units in each column by different bits, even in a doubled cell.
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace std;
using Bits=unsigned long long;
int T,Q,tri[35][3],col[7][7],tot[7],prefix[7],hits;
long long calls;
Bits selected[7][35],dense[1225];
int pc(Bits b){return __builtin_popcountll(b);}
void visit(int d,int maxsum,int i,int left,int twos,int s,int n){
    if(twos<0||left<2*twos||left>(7-i)+twos+7*(6-d))return;
    if(left>min(2*(7-i),maxsum-s)+(6-d)*maxsum)return;
    if(i<7){
        int cap=min({left,2,6-tot[i],maxsum-s});
        if(i&&prefix[i]==prefix[i-1])cap=min(cap,col[d][i-1]);
        for(int a=cap;a>=0;a--){
            col[d][i]=a;
            visit(d,maxsum,i+1,left-a,twos-(a==2),s+a,n);
        }
        return;
    }
    if(left>(6-d)*s)return;
    calls++;
    Bits cell[7];int bit=d*6;
    for(int j=0;j<7;j++){
        cell[j]=((1ULL<<col[d][j])-1)<<bit;
        bit+=col[d][j];
    }
    for(int k=0;k<35;k++){
        auto [a,b,c]=tri[k];
        Bits v=selected[d][k]=cell[a]|cell[b]|cell[c];
        for(int x=1;x<d;x++)for(int y=0;y<x;y++){
            Bits m=v|selected[x][k]|selected[y][k];
            if(pc(m)>9)return;
            if(pc(m)==9){
                for(int j=0;j<n;j++)if(pc(m&dense[j])>=4)return;
                dense[n++]=m;
            }
        }
    }
    if(d==6){
        if(left||twos)return;
        hits++;
        for(auto &column:col){for(int a:column)printf("%d",a);printf(" ");}
        puts("");return;
    }
    for(int j=0;j<7;j++){tot[j]+=col[d][j];prefix[j]=3*prefix[j]+col[d][j];}
    visit(d+1,s,0,left,twos,0,n);
    for(int j=0;j<7;j++){tot[j]-=col[d][j];prefix[j]/=3;}
}
int main(int argc,char**argv){
    if(argc!=3)return 1;
    T=atoi(argv[1]);Q=atoi(argv[2]);
    int k=0;
    for(int a=0;a<7;a++)for(int b=0;b<a;b++)for(int c=0;c<b;c++){
        tri[k][0]=a;tri[k][1]=b;tri[k++][2]=c;
    }
    auto start=chrono::steady_clock::now();
    visit(0,6,0,T,Q,0,0);
    fprintf(stderr,"%d calls %lld hits %d seconds %.4f\n",T,calls,hits,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
