// clang++ -std=c++17 -O3 a7/research/triple_cost.cpp -o /tmp/triple_cost
// /tmp/triple_cost < a7/research/shared/archive7.txt
#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
using namespace std;
struct Point {int x,y,z;};
Point operator-(Point a,Point b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
Point cross(Point a,Point b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
int dot(Point a,Point b){return a.x*b.x+a.y*b.y+a.z*b.z;}
Point P[343];
using Mask=unsigned __int128;
Mask bit(int a){return Mask(1)<<a;}
int first(Mask x){return (uint64_t)x?__builtin_ctzll((uint64_t)x):64+__builtin_ctzll((uint64_t)(x>>64));}
int sizeM(Mask x){return __builtin_popcountll(x)+__builtin_popcountll(x>>64);}
Mask forced[343][343],adj[80],active[343];
vector<pair<int,int>> edges[343];
int cover(Mask s, bool &hard){
 int c=0;
 while(s){
  int v=-1;
  for(Mask r=s;r;r&=r-1){
   int i=first(r);Mask m=adj[i]&s;
   if(!m){s^=bit(i);continue;}
   if(!(m&(m-1))){s^=m;++c;v=-2;break;}
   v=i;
  }
  if(v==-2)continue;
  if(v<0)return c;
  hard=true;
  Mask m=adj[v]&s;
  return c+min(1+cover(s^bit(v),hard),sizeM(m)+cover(s^m,hard));
 }
 return c;
}
int main(){
 int n,d;string tag;cin>>n>>d>>tag;assert(n==74);
 vector<int>S,H;bool occ[343]={};
 for(int i=0;i<343;i++)P[i]={i/49,i/7%7,i%7};
 for(int i=0;i<n;i++){int t;cin>>t;int j=t/100*49+t/10%10*7+t%10;S.push_back(j);occ[j]=true;}
 for(int i=0;i<343;i++)if(!occ[i])H.push_back(i);
 auto line=[](int a,int b,int c){Point t=cross(P[a]-P[b],P[a]-P[c]);return !dot(t,t);};
 for(int x:H)for(int i=0;i<n;i++){
  for(int j=0;j<i;j++)if(line(x,S[i],S[j])){edges[x].push_back({i,j});active[x]|=bit(i)|bit(j);}
  for(int y:H)if(x<y&&line(x,y,S[i]))forced[x][y]|=bit(i);
 }
 int hist[75]={},hardCount=0,oddIn=0,oddOut=0,skip=0;
 for(int x:H)for(int y:H)if(x<y)for(int z:H)if(y<z){
  Point normal=cross(P[y]-P[x],P[z]-P[x]);
  if(!dot(normal,normal)){skip++;continue;}
  Mask f=forced[x][y]|forced[x][z]|forced[y][z],s=(active[x]|active[y]|active[z])&~f;
  fill(adj,adj+n,Mask(0));
  for(int h:{x,y,z})for(auto [i,j]:edges[h]){adj[i]|=bit(j);adj[j]|=bit(i);}
  bool hard=false;int cost=sizeM(f)+cover(s,hard);hist[cost]++;hardCount+=hard;
  bool in=false,out=false;
  while(s){
   int i=first(s);Mask front=bit(i),colors[2]={0,0};int c=0;
   bool odd=false;
   while(front){
    colors[c]|=front;s&=~front;Mask next=0;
    for(;front;front&=front-1)next|=adj[first(front)];
    if(next&colors[c])odd=true;
    front=next&s;c^=1;
   }
   if(odd){
    if(dot(normal,P[S[i]]-P[x]))out=true;else in=true;
   }
  }
  oddIn+=in;oddOut+=out;
 }
 cout<<"collinear "<<skip<<" residual after leaf reduction "<<hardCount<<" odd inside "<<oddIn<<" outside "<<oddOut<<"\n";
 for(int i=0;i<=74;i++)if(hist[i])cout<<i<<":"<<hist[i]<<" ";
 cout<<"\n";
}
