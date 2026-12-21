// All complete Latin squares of order n (as n^2 cells (x,y,f(x,y))) with no three collinear cells.
// clang++ -std=c++17 -O3 -pthread a7/research/axis/fullsquare.cpp -o /tmp/fullsquare ; /tmp/fullsquare n [print] [threads]
// Layer x is a permutation board. Layers are placed in the order 0,1,2,...; secants block cells of later layers.
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <numeric>
#include <algorithm>
#include <thread>
#include <vector>
using namespace std; typedef uint64_t u; int n,pr; vector<u> B; vector<vector<int>> Q; mutex mu; atomic<long> nodes[12];
int main(int c,char**v){n=atoi(v[1]);pr=c>2?atoi(v[2]):0;int th=c>3?atoi(v[3]):8;vector<int>p(n);iota(p.begin(),p.end(),0);
 do{bool ok=true;for(int i=0;i<n&&ok;i++)for(int j=i+1;j<n&&ok;j++)for(int k=j+1;k<n;k++)if((p[j]-p[i])*(k-i)==(p[k]-p[i])*(j-i)){ok=false;break;}
  if(ok){u b=0;for(int i=0;i<n;i++)b|=u(1)<<(i*n+p[i]);B.push_back(b);Q.push_back(p);}}while(next_permutation(p.begin(),p.end()));
 fprintf(stderr,"n=%d legal permutation boards %zu\n",n,B.size());
 // reflections of y and z act on the first layer: keep one representative with multiplicity
 vector<pair<int,int>> rep;for(size_t i=0;i<Q.size();i++){int m=0;bool least=true;vector<vector<int>> im;for(int a=0;a<2;a++)for(int b=0;b<2;b++){vector<int>q(n);for(int y=0;y<n;y++)q[a?n-1-y:y]=b?n-1-Q[i][y]:Q[i][y];if(q<Q[i])least=false;im.push_back(q);}
  sort(im.begin(),im.end());m=unique(im.begin(),im.end())-im.begin();if(least)rep.push_back({(int)i,pr?1:m});}
 atomic<size_t> nxt{0};atomic<long> total{0};vector<thread>T;
 // counts are per representative; print mode lists representatives' squares only
 vector<long> per(rep.size());
 for(int t=0;t<th;t++)T.emplace_back([&]{for(size_t i;(i=nxt++)<rep.size();){int c0=rep[i].first;vector<int>st{c0},nx;for(size_t d=0;d<B.size();d++)if(!(B[d]&B[c0]))nx.push_back(d);
   vector<u>blk(n);
   // local recursion with its own counter
   auto rec=[&](auto&&self,int k,vector<int>&s,const vector<int>&cand,const vector<u>&bl)->long{nodes[k]++;if(k==n){if(pr){lock_guard<mutex>g(mu);for(int x=0;x<n;x++)for(int y=0;y<n;y++)printf("%d%d%d%c",x,y,Q[s[x]][y],x==n-1&&y==n-1?'\n':' ');}return 1;}long r=0;
     for(int c:cand){if(B[c]&bl[k])continue;vector<u>b=bl;for(int i=0;i<k;i++)for(int y=0;y<n;y++)for(int w=0;w<n;w++){int z=Q[s[i]][y],t=Q[c][w],D=k-i;for(int x=k+1;x<n;x++){int a=(w-y)*(x-i),e=(t-z)*(x-i);if(a%D||e%D)continue;int Y=y+a/D,Z=z+e/D;if(Y>=0&&Y<n&&Z>=0&&Z<n)b[x]|=u(1)<<(Y*n+Z);}}
      u full=(n*n==64)?~u(0):((u(1)<<(n*n))-1),row=(u(1)<<n)-1;bool ok=true;u col=0;for(int y=0;y<n;y++)col|=u(1)<<(y*n);u used=0;for(int i:s)used|=B[i];used|=B[c];
      for(int x=k+1;x<n&&ok;x++){u f=full&~(b[x]|used);for(int y=0;y<n&&ok;y++)ok=(f>>(y*n)&row)&&(f&(col<<y));}
      if(!ok)continue;vector<int>m;for(int d:cand)if(!(B[d]&B[c]))m.push_back(d);s.push_back(c);r+=self(self,k+1,s,m,b);s.pop_back();}return r;};
   total+=rep[i].second*rec(rec,1,st,nx,blk);}});
 for(auto&t:T)t.join();
 fprintf(stderr,"n=%d complete legal squares: %ld ; nodes by depth:",n,total.load());for(int k=1;k<=n;k++)fprintf(stderr," %ld",nodes[k].load());fprintf(stderr,"\n");}
