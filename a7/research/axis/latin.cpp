// Annealing for legal sets with at most one point on every axis line ("legal partial Latin squares").
// clang++ -std=c++17 -O3 a7/research/axis/latin.cpp -o /tmp/latin ; /tmp/latin n SIZE SECONDS SEED [T]
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>
#include <algorithm>
using namespace std;
int main(int c,char**v){int n=atoi(v[1]),N=atoi(v[2]);double sec=atof(v[3]);mt19937_64 R(atoi(v[4]));double T=c>5?atof(v[5]):.25;int M=n*n*n;
 vector<vector<int>> L,th(M);vector<int> cap;
 for(int a=-n+1;a<n;a++)for(int b=-n+1;b<n;b++)for(int d=-n+1;d<n;d++){if(make_tuple(a,b,d)<=make_tuple(0,0,0)||gcd(gcd(a,b),d)!=1)continue;bool ax=(!!a+!!b+!!d)==1;
  auto in=[&](int x,int y,int z){return x>=0&&x<n&&y>=0&&y<n&&z>=0&&z<n;};
  for(int p=0;p<M;p++){int x=p/n/n,y=p/n%n,z=p%n;if(in(x-a,y-b,z-d))continue;vector<int>l;while(in(x,y,z)){l.push_back((x*n+y)*n+z);x+=a;y+=b;z+=d;}if(l.size()<3&&!ax)continue;for(int q:l)th[q].push_back(L.size());L.push_back(l);cap.push_back(ax?1:2);}}
 vector<int>P(M),k(L.size());vector<char>on(M);iota(P.begin(),P.end(),0);shuffle(P.begin(),P.end(),R);for(int i=0;i<N;i++){on[P[i]]=1;for(int l:th[P[i]])k[l]++;}
 auto ex=[&](int l){int t=max(0,k[l]-cap[l]);return t*(t+1)/2;};long E=0,best=1e9;for(size_t l=0;l<L.size();l++)E+=ex(l);
 auto fl=[&](int p){int d=0,s=on[p]?-1:1;on[p]^=1;for(int l:th[p]){d-=ex(l);k[l]+=s;d+=ex(l);}return d;};
 uniform_real_distribution<double>U;auto t0=chrono::steady_clock::now();
 for(long it=0;;it++){if(!E||it%4096==0){double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();if(!E){printf("n=%d size %d found %.1fs:",n,N,el);sort(P.begin(),P.begin()+N);for(int i=0;i<N;i++)printf(" %d%d%d",P[i]/n/n,P[i]/n%n,P[i]%n);puts("");return 0;}if(el>sec)break;}
  int i=R()%N,j=N+R()%(M-N),p=P[i],q=P[j];int d=fl(p)+fl(q);if(d<=0||U(R)<exp(-d/T)){swap(P[i],P[j]);E+=d;best=min(best,E);}else{fl(p);fl(q);}}
 printf("n=%d size %d best energy %ld\n",n,N,best);}
