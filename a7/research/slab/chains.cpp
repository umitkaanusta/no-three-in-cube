// Persistent Markov chains on legal subsets of a cell list, weight exp(sum c_pp + sum c_pq).
// stdin: n, n rows xyz, then repeatedly: runs steps seed threads, n*n costs. stdout: per chain "k cells..."
#include <cstdio>
#include <cmath>
#include <vector>
#include <random>
#include <thread>
#include <atomic>
#include <array>
using namespace std;
int n; vector<vector<vector<int>>> th; vector<double> c;
struct Chain{
  vector<int> in,b,T; mt19937_64 g;
  void init(unsigned long seed){in.assign(n,0);b.assign(n,0);T.clear();g.seed(seed);}
  void run(long steps){            // Metropolis for weight exp(sum c) on legal sets
    auto U=[&]{return (g()>>11)*0x1p-53;}; vector<double> h(n);
    for(int p=0;p<n;p++){h[p]=c[p*n+p];for(int q:T)if(q!=p)h[p]+=c[p*n+q];}
    auto add=[&](int p){for(int q:T)for(int r:th[p][q])b[r]++;T.push_back(p);in[p]=1;for(int q=0;q<n;q++)if(q!=p)h[q]+=c[p*n+q];};
    auto del=[&](int i){int p=T[i];T[i]=T.back();T.pop_back();in[p]=0;for(int q=0;q<n;q++)if(q!=p)h[q]-=c[p*n+q];for(int q:T)for(int r:th[p][q])b[r]--;};
    for(long s=0;s<steps;s++){
      int p=g()%n;
      if(in[p]){ if(U()<exp(-h[p])){int i=0;while(T[i]!=p)i++;del(i);} }
      else if(!b[p]&&(g()&1)){ if(U()<2*exp(h[p])/1.) add(p); }
      else if(!T.empty()){ int i=g()%T.size(),q=T[i]; double hq=h[q]; del(i);
        if(!b[p]&&U()<exp(h[p]-hq)) add(p); else add(q); }
    }
  }
};
int main(){
  if(scanf("%d",&n)!=1)return 1; vector<array<int,3>> P(n); for(auto&p:P)if(scanf("%d%d%d",&p[0],&p[1],&p[2])!=3)return 1;
  th.assign(n,vector<vector<int>>(n));
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(a!=b)for(int r=0;r<n;r++)if(r!=a&&r!=b){
    int u[3],w[3];for(int k=0;k<3;k++){u[k]=P[b][k]-P[a][k];w[k]=P[r][k]-P[a][k];}
    if(u[1]*w[2]==u[2]*w[1]&&u[2]*w[0]==u[0]*w[2]&&u[0]*w[1]==u[1]*w[0])th[a][b].push_back(r);}
  int runs,nt;long steps;unsigned long seed; c.resize(n*n);
  vector<Chain> ch;
  while(scanf("%d%ld%lu%d",&runs,&steps,&seed,&nt)==4){
    for(auto&x:c)if(scanf("%lf",&x)!=1)return 1;
    while((int)ch.size()<runs){ch.emplace_back();ch.back().init(seed+1000003ul*ch.size());}
    if(steps<0){steps=-steps;for(int i=0;i<runs;i++)ch[i].init(seed+1000003ul*i);} // negative: fresh chains
    atomic<int> k{0}; vector<thread> t;
    for(int j=0;j<nt;j++)t.emplace_back([&]{int i;while((i=k++)<runs)ch[i].run(steps);});
    for(auto&x:t)x.join();
    for(int i=0;i<runs;i++){printf("%zu",ch[i].T.size());for(int p:ch[i].T)printf(" %d",p);puts("");} fflush(stdout);
  }
}
