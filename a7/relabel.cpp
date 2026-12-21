// All independent coordinate permutations of an incidence pattern,
// modulo reversing each *output* axis. Input n, then k and k triples
// per pattern. Patterns must already obey the axis-parallel line caps.
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <vector>
using namespace std;
using Point=array<int,3>;
using Perm=array<int,7>;
using Bits=array<uint64_t,40>;
int n,words;
vector<Perm> orders;
static unsigned char ratioId[2520][343];
static Bits equalRatio[343][128];
static Bits edges[3][2520];
static Bits all;
int triple(int i,int j,int k){return (i*7+j)*7+k;}
void setup(){
    Perm p{0,1,2,3,4,5,6};
    do{
        if(p[0]>p[n-1])continue;
        int r=orders.size();
        orders.push_back(p);
        uint64_t bit=uint64_t(1)<<(r%64);
        all[r/64]|=bit;
        for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<n;k++){
            if(i==j||i==k||j==k)continue;
            // Reduced signed fraction (p[k]-p[i])/(p[j]-p[i]).
            int a=p[j]-p[i],b=p[k]-p[i],g=gcd(a,b)*(a<0?-1:1);
            int t=triple(i,j,k),v=13*(a/g)+6+b/g;
            ratioId[r][t]=v;
            equalRatio[t][v][r/64]|=bit;
        }
    }while(next_permutation(p.begin(),p.begin()+n));
    words=(orders.size()+63)/64;
}
struct Rule {int a,b;};
// x-y, x-z, y-z compatibility, using only triples constant in the third axis.
void pairs(const vector<Point>&s,int axis,int x,int y){
    int z=3-x-y;
    vector<vector<Point>> layers(n);
    for(auto p:s)layers[p[z]].push_back(p);
    stable_sort(layers.begin(),layers.end(),[](auto&a,auto&b){return a.size()>b.size();});
    vector<vector<Rule>> rules(n);
    for(int h=0;h<n;h++){
        auto &layer=layers[h];
        for(auto p:layer)for(auto q:layer)if(p[y]<q[y])for(auto t:layer)
            if(q[y]<t[y] && p[x]!=q[x] && q[x]!=t[x] && t[x]!=p[x])
                rules[h].push_back({triple(p[x],q[x],t[x]),triple(p[y],q[y],t[y])});
    }
    long long counts[7]{};
    for(int r=0;r<(int)orders.size();r++){
        Bits &live=edges[axis][r];
        live=all;
        for(int h=0;h<n;h++){
            for(auto [a,b]:rules[h]){
                auto &bad=equalRatio[b][ratioId[r][a]];
                for(int w=0;w<words;w++)live[w]&=~bad[w];
            }
            int size=0;
            for(int w=0;w<words;w++)size+=__builtin_popcountll(live[w]);
            counts[h]+=size;
            if(!size)break;
        }
    }
    for(int h=0;h<n;h++)printf(" %lld",counts[h]);
}
bool legal(const vector<Point>&s){
    for(int i=0;i<(int)s.size();i++)for(int j=0;j<i;j++)for(int k=0;k<j;k++){
        Point a,b;
        for(int d=0;d<3;d++)a[d]=s[j][d]-s[i][d],b[d]=s[k][d]-s[i][d];
        if(a[0]*b[1]==a[1]*b[0] && a[1]*b[2]==a[2]*b[1] && a[0]*b[2]==a[2]*b[0])return false;
    }
    return true;
}
void solve(const vector<Point>&s){
    for(int d=0;d<3;d++){
        int count[7][7]{};
        for(auto p:s)if(++count[p[d]][p[(d+1)%3]]>2)abort();
    }
    printf("PAIR");
    pairs(s,0,0,1); pairs(s,1,0,2); pairs(s,2,1,2);
    long long triangles=0,hits=0;
    vector<array<int,3>> found;
    for(int x=0;x<(int)orders.size();x++)for(int w=0;w<words;w++)
        for(uint64_t ys=edges[0][x][w];ys;ys&=ys-1){
            int y=w*64+__builtin_ctzll(ys);
            for(int u=0;u<words;u++)for(uint64_t zs=edges[1][x][u]&edges[2][y][u];zs;zs&=zs-1){
                int z=u*64+__builtin_ctzll(zs);
                triangles++;
                auto t=s;
                for(auto &p:t)p={orders[x][p[0]],orders[y][p[1]],orders[z][p[2]]};
                if(legal(t)){hits++;found.push_back({x,y,z});}
            }
        }
    printf(" %lld %lld\n",triangles,hits);
    for(auto p:found)printf("HIT %d %d %d\n",p[0],p[1],p[2]);
    fflush(stdout);
}
int main(){
    if(scanf("%d",&n)!=1||n<3||n>7)return 1;
    auto start=chrono::steady_clock::now();
    setup();
    int k,cases=0;
    while(scanf("%d",&k)==1){
        vector<Point>s(k);
        for(auto &p:s)for(int &i:p)if(scanf("%d",&i)!=1||i<0||i>=n)return 1;
        solve(s);cases++;
    }
    fprintf(stderr,"n=%d orders=%zu cases=%d %.4fs\n",n,orders.size(),cases,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
