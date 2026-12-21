// Independent count of complete legal Latin squares: cell by cell, middle layers first, explicit cross
// products against every earlier pair, no symmetry reduction. Shares no code with fullsquare.cpp.
// clang++ -std=c++17 -O3 a7/research/axis/fullsquare_check.cpp -o /tmp/fsc ; /tmp/fsc n [value of first cell, to shard]
#include <cstdio>
#include <cstdlib>
int only=-1,n,X[64],Y[64],Z[64],ord_[8];bool row[8][8],col[8][8];long cnt,nodes;
void go(int k){if(k==n*n){cnt++;return;}int x=ord_[k/n],y=k%n;
 for(int z=0;z<n;z++){if(row[x][z]||col[y][z]||(!k&&only>=0&&z!=only))continue;bool ok=true;
  for(int i=0;i<k&&ok;i++){int a=X[i]-x,b=Y[i]-y,c=Z[i]-z;for(int j=0;j<i;j++){int d=X[j]-x,e=Y[j]-y,f=Z[j]-z;if(a*e==b*d&&b*f==c*e&&a*f==c*d){ok=false;break;}}}
  if(!ok)continue;nodes++;X[k]=x;Y[k]=y;Z[k]=z;row[x][z]=col[y][z]=true;go(k+1);row[x][z]=col[y][z]=false;}}
int main(int c,char**v){n=atoi(v[1]);if(c>2)only=atoi(v[2]);int m=0;for(int d=0;d<n;d++)for(int x=0;x<n;x++){int t=2*x-(n-1);if((t<0?-t:t)==d)ord_[m++]=x;}go(0);printf("n=%d complete legal squares %ld, nodes %ld\n",n,cnt,nodes);}
