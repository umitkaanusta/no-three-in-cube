// All H-invariant legal sets of size >= target, by layers. Used by nearsym.py (input format there). Compile with -DNN=5 or 7.
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <map>
#include <functional>
#include <algorithm>
#include <numeric>
using namespace std; typedef unsigned __int128 U; typedef unsigned long long L;
int no,nl,T;double cap;vector<vector<int>>c;vector<int>lev;const int N=NN;U blk[200][200];long nodes=0,found=0;map<int,long> sizes;int mx=0;
struct C{U m;int s;};vector<vector<C>> lists;clock_t t0;bool out=false;
static inline U bit(int i){return U(1)<<i;}
template<class F>void each(U m,F f){L a=m,b=m>>64;while(a){f(__builtin_ctzll(a));a&=a-1;}while(b){f(64+__builtin_ctzll(b));b&=b-1;}}
void rec(vector<vector<C>>&ls,U cur,int sz){
  if(out)return; if(!(++nodes&1023)&&double(clock()-t0)/CLOCKS_PER_SEC>cap){out=true;return;}
  int k=ls.size(); if(!k){found++;sizes[sz]++;printf("S");each(cur,[&](int i){printf(" %d",i);});puts("");return;}
  int tot=sz;vector<int>M(k);for(int i=0;i<k;i++){M[i]=ls[i].empty()?-1:ls[i][0].s;if(M[i]<0)return;tot+=M[i];}
  if(tot<T)return; int slack=tot-T;size_t bestn=~0ull;int bi=0;
  for(int i=0;i<k;i++){size_t n=0;while(n<ls[i].size()&&ls[i][n].s>=M[i]-slack)n++;if(n<bestn)bestn=n,bi=i;}
  for(size_t j=0;j<bestn&&!out;j++){C x=ls[bi][j];U B=0;
    each(x.m,[&](int a){each(cur|x.m,[&](int b){B|=blk[a][b];});});
    if(B&cur)continue; vector<vector<C>> nx;int sum=sz+x.s;bool ok=true;
    for(int i=0;i<k&&ok;i++)if(i!=bi){vector<C>v;int lim=M[i]-slack+(M[bi]-x.s);for(auto&y:ls[i]){if(y.s<lim)break;if(!(y.m&B))v.push_back(y);}if(v.empty())ok=false;else sum+=v[0].s;nx.push_back(std::move(v));}
    if(ok&&sum>=T)rec(nx,cur|x.m,sz+x.s);}
}
int main(){scanf("%d%d%d%lf",&no,&nl,&T,&cap);c.resize(no);lev.resize(no);vector<int>of(N*N*N,-1);
 for(int i=0;i<no;i++){int s;scanf("%d%d",&lev[i],&s);c[i].resize(s);for(int&x:c[i]){scanf("%d",&x);of[x]=i;}}
 for(int a=0;a<no;a++)for(int b=0;b<no;b++)for(int p:c[a])for(int q:c[b])if(p!=q){int P[3]={p/(N*N),p/N%N,p%N},Q[3]={q/(N*N),q/N%N,q%N},d[3],g=0;for(int k=0;k<3;k++)d[k]=Q[k]-P[k],g=std::gcd(g,abs(d[k]));for(int k=0;k<3;k++)d[k]/=g;
   for(int t=-N;t<=N;t++){int X[3];bool in=true;for(int k=0;k<3;k++){X[k]=P[k]+t*d[k];in&=X[k]>=0&&X[k]<N;}if(!in)continue;int x=X[0]*N*N+X[1]*N+X[2];if(x!=p&&x!=q&&of[x]>=0)blk[a][b]|=bit(of[x]);}}
 lists.resize(nl);t0=clock();
 for(int l=0;l<nl;l++){vector<int>o;for(int i=0;i<no;i++)if(lev[i]==l&&!(blk[i][i]&bit(i)))o.push_back(i);
  function<void(size_t,U,U,int)>g=[&](size_t i,U m,U B,int s){if(i==o.size()){lists[l].push_back({m,s});return;}g(i+1,m,B,s);int a=o[i];if(B&bit(a))return;U B2=B|blk[a][a];each(m,[&](int b){B2|=blk[a][b]|blk[b][a];});if(B2&(m|bit(a)))return;g(i+1,m|bit(a),B2,s+c[a].size());};
  g(0,0,0,0);stable_sort(lists[l].begin(),lists[l].end(),[](const C&a,const C&b){return a.s>b.s;});fprintf(stderr,"level %d orbits %zu configs %zu max %d\n",l,o.size(),lists[l].size(),lists[l][0].s);}
 rec(lists,0,0);fprintf(stderr,"%s found %ld nodes %ld cpu %.1f sizes",out?"TIMEOUT":"COMPLETE",found,nodes,double(clock()-t0)/CLOCKS_PER_SEC);for(auto[a,b]:sizes)fprintf(stderr," %d:%ld",a,b);fprintf(stderr,"\n");}
