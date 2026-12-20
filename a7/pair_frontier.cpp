// SAMPLING ONLY. Frontier of the row-by-row joint enumeration of planes
// x = 0..3 at real levels (agenda item 8). A row is a fixed y; its 28 sites
// are (x,z). Constraints: axis caps (<=2 per x-, y- and z-line inside the four
// planes), no three collinear at any slope inside the 4x7x7 box, optional box
// ceiling C on every Cartesian 3x3x3 box whose x levels lie in {0,1,2,3}, and
// optional plane-size targets with lookahead.
//
// Key fact: a line containing two sites of one row lies in that row's plane,
// so a new row interacts with earlier rows only through cells blocked by
// pairs of earlier points. Rows are added in order y = 0..6.
//
// Usage: pair_frontier C LOOK s0 s1 s2 s3 TOTALMIN SAMPLES SEED
//   C = box ceiling (99 = off); LOOK = 0/1 size lookahead;
//   s_k = exact target size of plane x=k (-1 = free); TOTALMIN = min total.
// Output: Knuth estimates of the number of nodes at each depth (rows placed).
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
#include <random>
#include <numeric>
#include <algorithm>
using namespace std;
typedef unsigned long long u64;
struct B { u64 w[4]={0,0,0,0};
  void set(int i){w[i>>6]|=1ULL<<(i&63);} bool get(int i)const{return w[i>>6]>>(i&63)&1;}
  void orr(const B&o){for(int k=0;k<4;k++)w[k]|=o.w[k];} };
static int id(int x,int y,int z){return x*49+y*7+z;}
static B blk[196][196];
static vector<uint32_t> opt; static vector<array<uint8_t,140>> optbox; // per (xt,zt)
static int xt[4][3]={{0,1,2},{0,1,3},{0,2,3},{1,2,3}}; static int zt[35][3];
int C,LOOK,S[4],TMIN;
int main(int argc,char**argv){
  if(argc<10){fprintf(stderr,"usage\n");return 1;}
  C=atoi(argv[1]);LOOK=atoi(argv[2]);for(int k=0;k<4;k++)S[k]=atoi(argv[3+k]);
  TMIN=atoi(argv[7]);long SAMP=atol(argv[8]);mt19937_64 rng(atol(argv[9]));
  // block masks
  for(int a=0;a<196;a++)for(int b=0;b<196;b++){ if(a==b)continue;
    int ax=a/49,ay=a/7%7,az=a%7,bx=b/49,by=b/7%7,bz=b%7;
    int dx=bx-ax,dy=by-ay,dz=bz-az,g=std::gcd(std::gcd(abs(dx),abs(dy)),abs(dz));dx/=g;dy/=g;dz/=g;
    for(int t=-20;t<=20;t++){int x=ax+t*dx,y=ay+t*dy,z=az+t*dz;
      if(x<0||x>3||y<0||y>6||z<0||z>6)continue;int c=id(x,y,z);if(c!=a&&c!=b)blk[a][b].set(c);} }
  {int n=0;for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++){zt[n][0]=a;zt[n][1]=b;zt[n][2]=c;n++;}}
  // row options (row-local bit x*7+z)
  vector<vector<int>> pl; for(int m=0;m<128;m++)if(__builtin_popcount(m)<=2){vector<int>v;for(int z=0;z<7;z++)if(m>>z&1)v.push_back(z);pl.push_back(v);}
  for(auto&a:pl)for(auto&b:pl)for(auto&c:pl)for(auto&d:pl){
    const vector<int>* P[4]={&a,&b,&c,&d}; uint32_t m=0; int zc[7]={0}; bool ok=true; vector<int> cs;
    for(int x=0;x<4&&ok;x++)for(int z:*P[x]){if(++zc[z]>2){ok=false;break;} m|=1u<<(x*7+z); cs.push_back(id(x,0,z));}
    if(!ok)continue;
    for(size_t i=0;i<cs.size()&&ok;i++)for(size_t j=i+1;j<cs.size()&&ok;j++)for(size_t k=0;k<cs.size();k++)
      if(k!=i&&k!=j&&blk[cs[i]][cs[j]].get(cs[k])){ok=false;break;}
    if(!ok)continue;
    opt.push_back(m); array<uint8_t,140> bc{};
    for(int t=0;t<4;t++)for(int u=0;u<35;u++){int s=0;for(int i=0;i<3;i++)for(int j=0;j<3;j++)s+=m>>(xt[t][i]*7+zt[u][j])&1;bc[t*35+u]=s;}
    optbox.push_back(bc);
  }
  fprintf(stderr,"row options %zu\n",opt.size());
  if(getenv("REPLAY")){ // control: replay a point file's planes x=X0..X0+3 row by row
    int X0=getenv("X0")?atoi(getenv("X0")):0; FILE*f=fopen(getenv("REPLAY"),"r"); int x,y,z; vector<uint32_t> rows(7,0);
    char line[256]; while(fgets(line,256,f)){ if(sscanf(line," %d %d %d",&x,&y,&z)==3||sscanf(line," (%d , %d , %d",&x,&y,&z)==3||sscanf(line,"%d,%d,%d",&x,&y,&z)==3)
      if(x>=X0&&x<X0+4) rows[y]|=1u<<((x-X0)*7+z);}
    B F; vector<int> placed; int yc[4][7]={{0}}; bool all=true;
    for(int yy=0;yy<7;yy++){ uint32_t m=rows[yy]; bool inopt=binary_search(opt.begin(),opt.end(),m)||find(opt.begin(),opt.end(),m)!=opt.end();
      uint32_t forb=0; for(int a=0;a<4;a++)for(int b=0;b<7;b++)if(F.get(id(a,yy,b))||yc[a][b]>=2)forb|=1u<<(a*7+b);
      bool comp=!(m&forb); printf("replay row %d size %d in-options %d compatible %d\n",yy,__builtin_popcount(m),inopt,comp); all&=inopt&&comp;
      for(int a=0;a<4;a++)for(int b=0;b<7;b++)if(m>>(a*7+b)&1){int c=id(a,yy,b);for(int p:placed)F.orr(blk[c][p]);placed.push_back(c);yc[a][b]++;}}
    printf("replay %s\n",all?"ACCEPTED":"REJECTED"); return 0; }
  vector<double> est(8,0.0),est2(8,0.0); est[0]=SAMP;
  long dead[8]={0};
  for(long s=0;s<SAMP;s++){
    B F; vector<int> placed; int yc[4][7]={{0}}; int cnt[4]={0}; static uint8_t rc[7][140];
    double w=1;
    for(int y=0;y<7;y++){
      uint32_t forb=0; for(int x=0;x<4;x++)for(int z=0;z<7;z++)if(F.get(id(x,y,z))||yc[x][z]>=2)forb|=1u<<(x*7+z);
      int maxpair[140]; for(int q=0;q<140;q++){int mx=-1;for(int a=0;a<y;a++)for(int b=a+1;b<y;b++)mx=max(mx,rc[a][q]+rc[b][q]);maxpair[q]=mx;}
      int rem=6-y; vector<int> ok;
      for(size_t o=0;o<opt.size();o++){ uint32_t m=opt[o]; if(m&forb)continue;
        int c2[4],tot=0;bool g=true;
        for(int x=0;x<4;x++){c2[x]=cnt[x]+__builtin_popcount((m>>(x*7))&127);tot+=c2[x];
          if(S[x]>=0&&c2[x]>S[x]){g=false;break;}
          if(LOOK&&S[x]>=0&&c2[x]+2*rem<S[x]){g=false;break;}}
        if(!g)continue;
        if(LOOK&&tot+8*rem<TMIN)continue;
        if(C<99&&y>=2){for(int q=0;q<140;q++)if(maxpair[q]>=0&&maxpair[q]+optbox[o][q]>C){g=false;break;} if(!g)continue;}
        ok.push_back(o);}
      if(ok.empty()){dead[y]++;w=0;break;}
      w*=ok.size(); est[y+1]+=w;
      int o=ok[rng()%ok.size()]; uint32_t m=opt[o];
      for(int q=0;q<140;q++)rc[y][q]=optbox[o][q];
      for(int x=0;x<4;x++)for(int z=0;z<7;z++)if(m>>(x*7+z)&1){int c=id(x,y,z);
        for(int p:placed)F.orr(blk[c][p]); placed.push_back(c); yc[x][z]++; cnt[x]++;}
      if(y==6){int tot=cnt[0]+cnt[1]+cnt[2]+cnt[3];bool fin=tot>=TMIN;for(int x=0;x<4;x++)if(S[x]>=0&&cnt[x]!=S[x])fin=false; if(fin)est2[7]+=w;}
    }
  }
  for(int d=1;d<=7;d++)printf("rows %d  est nodes %.3e  (walks died at this row: %ld)\n",d,est[d]/SAMP,dead[d-1]);
  printf("complete with targets met: est %.3e\n",est2[7]/SAMP);
}
