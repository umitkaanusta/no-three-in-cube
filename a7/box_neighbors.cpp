// Search ternary slab projections. A row triple selects a vector of seven
// column sums. Every maximum triple is made from three largest entries.
// When the third and fourth tie, swapping them preserves the total.
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using Row=array<int,7>;
struct Item{int weight;Row a;};
vector<Item> rows;
Row byrow[7],bycol[7];
int bound,threshold,w[7][4];
long long nodes[8],budget;
bool hit;
bool valid(Row s,int len){
    sort(s.begin(),s.begin()+len,greater<int>());
    int total=s[0]+s[1]+s[2];
    if(total>9)return false;
    return total<9||len<4||s[2]!=s[3]||s[2]>threshold;
}
// Compare every new dense square with the ones already seen in this slab.
struct Square{int r,c;};
Square squares[1225];
int sizes[8];
bool common(int d){
    int n=sizes[d];
    for(int i=0;i<d;i++)for(int j=0;j<i;j++){
        int r=(1<<d)|(1<<i)|(1<<j);
        Row v;
        for(int k=0;k<7;k++)v[k]=byrow[i][k]+byrow[j][k]+byrow[d][k];
        if(!valid(v,7))return false;
        for(int x=0;x<7;x++)for(int y=0;y<x;y++)for(int z=0;z<y;z++){
            if(v[x]+v[y]+v[z]!=9)continue;
            int c=(1<<x)|(1<<y)|(1<<z);
            for(int h=0;h<n;h++){
                int count=0;
                for(int a=r&squares[h].r;a;a&=a-1)
                    for(int b=c&squares[h].c;b;b&=b-1)
                        count+=byrow[__builtin_ctz(a)][__builtin_ctz(b)];
                if(count>=-threshold)return false;
            }
            squares[n++]={r,c};
        }
    }
    sizes[d+1]=n;
    return true;
}
bool check(int d){
    if(threshold<0)return common(d);
    for(int i=0;i<d;i++)for(int j=0;j<i;j++){
        Row v;
        for(int h=0;h<7;h++)v[h]=byrow[i][h]+byrow[j][h]+byrow[d][h];
        if(!valid(v,7))return false;
    }
    if(d>=3)for(int i=0;i<7;i++)for(int j=0;j<i;j++)for(int h=0;h<j;h++){
        Row v{};
        for(int r=0;r<=d;r++)v[r]=bycol[i][r]+bycol[j][r]+bycol[h][r];
        if(!valid(v,d+1))return false;
    }
    return true;
}
void visit(int d,int start,int value,Row sums){
    if(++nodes[d]>budget){puts("capped");exit(2);}
    if(d==7){
        for(auto &r:byrow){
            for(int v:r)printf("%d",v);
            printf(" ");
        }
        printf("%d\n",value);
        bound=value;hit=true;return;
    }
    for(int i=start;i<int(rows.size());i++){
        const auto &[wt,a]=rows[i];
        if(value+(7-d)*wt<=bound)break;
        Row t=sums;
        bool ok=true;
        for(int j=0;j<7;j++){
            t[j]+=a[j];
            if(t[j]>6||(j&&a[j]>a[j-1]&&bycol[j]==bycol[j-1])){ok=false;break;}
        }
        if(!ok)continue;
        byrow[d]=a;
        for(int j=0;j<7;j++)bycol[j][d]=a[j];
        if(check(d))visit(d+1,i,value+wt,t);
        for(int j=0;j<7;j++)bycol[j][d]=0;
    }
}
#ifndef WEAVE_SLABS
int main(int argc,char**argv){
    if(argc!=3)return 1;
    threshold=atoi(argv[1]);budget=atoll(argv[2]);
    for(int h=0;h<=6;h++)for(int q=0;q<=h/2;q++)
        if(scanf("%d",&w[h][q])!=1)return 1;
    for(int i=0;i<2187;i++){
        Row r;int v=i,h=0,q=0;
        for(int &a:r){a=v%3;v/=3;h+=a;q+=a==2;}
        if(h<=6)rows.push_back({w[h][q],r});
    }
    sort(rows.begin(),rows.end(),[](auto&a,auto&b){
        return a.weight!=b.weight?a.weight>b.weight:a.a>b.a;
    });
    auto start=chrono::steady_clock::now();
    visit(0,0,0,{});
    for(auto n:nodes)printf("%lld ",n);
    printf("%.4f %s\n",chrono::duration<double>(chrono::steady_clock::now()-start).count(),hit?"found":"excluded");
}
#endif
