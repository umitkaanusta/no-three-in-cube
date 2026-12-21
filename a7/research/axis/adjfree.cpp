// Annealing for sets of N cells in the 7-cube with no (or few) adjacent branch points of the axis graph.
// clang++ -std=c++17 -O3 a7/research/axis/adjfree.cpp -o /tmp/adjfree ; /tmp/adjfree N WEIGHT SECONDS SEED TEMP ALL
// ALL=0: only lines inside coordinate planes. ALL=1: every line. WEIGHT=0 ignores adjacency.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>
using namespace std; int N,W; mt19937_64 R;
vector<vector<int>> L; vector<int> thr[343]; int cnt[5000],ax[343][3]; bool on[343];
int ex(int c){return c>2?(c-2)*(c-1)/2:0;}
int main(int c,char**v){N=atoi(v[1]);W=atoi(v[2]);double sec=atof(v[3]);R.seed(atoi(v[4]));double T0=c>5?atof(v[5]):.25;
 for(int a=-6;a<7;a++)for(int b=-6;b<7;b++)for(int d=-6;d<7;d++){ if(make_tuple(a,b,d)<=make_tuple(0,0,0)||std::gcd(std::gcd(abs(a),abs(b)),abs(d))!=1)continue; if(a&&b&&d&&!(c>6&&atoi(v[6])))continue;
  bool axis=(!!a+!!b+!!d)==1;int dir=a?0:b?1:2;
  for(int p=0;p<343;p++){int x=p/49,y=p/7%7,z=p%7;auto in=[](int x,int y,int z){return x>=0&&x<7&&y>=0&&y<7&&z>=0&&z<7;};if(in(x-a,y-b,z-d))continue;vector<int>l;while(in(x,y,z)){l.push_back(x*49+y*7+z);x+=a;y+=b;z+=d;}if(l.size()<3)continue;for(int q:l){thr[q].push_back(L.size());if(axis)ax[q][dir]=L.size();}L.push_back(l);}}
 vector<int>P(343);iota(P.begin(),P.end(),0);shuffle(P.begin(),P.end(),R);for(int i=0;i<N;i++){on[P[i]]=1;for(int l:thr[P[i]])cnt[l]++;}
 auto br=[&](int p){return on[p]&&cnt[ax[p][0]]>=2&&cnt[ax[p][1]]>=2&&cnt[ax[p][2]]>=2;};
 auto adjl=[&](int l){int k=0;for(int q:L[l])k+=br(q);return max(0,k-1);};
 auto loc=[&](int p,int q){ // axis lines whose branch pairs may change
  static int mark[5000],st=0;st++;int s=0;for(int r:{p,q})for(int i=0;i<3;i++)for(int t:L[ax[r][i]])for(int j=0;j<3;j++){int l=ax[t][j];if(mark[l]!=st){mark[l]=st;s+=adjl(l);}}return s;};
 auto fl=[&](int p){int d=0;if(on[p]){on[p]=0;for(int l:thr[p]){d-=ex(cnt[l]);d+=ex(--cnt[l]);}}else{on[p]=1;for(int l:thr[p]){d-=ex(cnt[l]);d+=ex(++cnt[l]);}}return d;};
 long E=0;for(auto&l:L){(void)l;}for(size_t i=0;i<L.size();i++)E+=ex(cnt[i]);int A=0;for(int i=0;i<3;i++)for(int p=0;p<343;p++)if(L[ax[p][i]][0]==p)A+=adjl(ax[p][i]);
 long best=1e9;int bA=999;auto t0=chrono::steady_clock::now();uniform_real_distribution<double>U;double el=0;
 for(long it=0;;it++){if(it%4096==0){el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();if(el>sec)break;}
  double T=T0*(1-0.6*fmod(el,10)/10);int i=R()%N,j=N+R()%(343-N),p=P[i],q=P[j];int a0=W?loc(p,q):0;int d=fl(p)+fl(q);int a1=W?loc(p,q):0;int dd=d+W*(a1-a0);
  if(dd<=0||U(R)<exp(-dd/T)){swap(P[i],P[j]);E+=d;A+=a1-a0;long F=E+W*A;if(!E&&A<bA){bA=A;}if(F<best){best=F;}if(F==0||(W==0&&E==0)){printf("FOUND %.1fs A=%d\n",el,A);sort(P.begin(),P.begin()+N);for(int k=0;k<N;k++)printf("%d%d%d ",P[k]/49,P[k]/7%7,P[k]%7);puts("");return 0;}}
  else{fl(p);fl(q);}}
 printf("best %ld; least A among zero-violation sets %d\n",best,bA);}
