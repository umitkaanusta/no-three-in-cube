// A legal partial Latin square of size 47 must have five full x layers.
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <vector>
using namespace std;
using M=uint64_t;
constexpr M all=(M(1)<<49)-1;
M bit(int i){return M(1)<<i;}
int pop(M a){return __builtin_popcountll(a);}
int first(M a){return __builtin_ctzll(a);}
M row[7],col[7],ban[343][343][7];
vector<M> boards,reps;
int ord[7],target=47,used[343],n;
long long counts[8];
struct State {M free[7];};
void push(State &s,int p,int live){
 int x=p/49,i=p%49;
 for(int j=0;j<7;j++)s.free[j]&=~bit(i);
 s.free[x]&=~(row[i/7]|col[i%7]);
 for(int k=0;k<n;k++){
  auto b=ban[p][used[k]];
  for(int j=live;j<7;j++)s.free[ord[j]]&=~b[ord[j]];
 }
 used[n++]=p;
}
int cap(M a){
 M rows=(a|(a>>1)|(a>>2)|(a>>3)|(a>>4)|(a>>5)|(a>>6))&col[0];
 M c=(a|(a>>7)|(a>>14)|(a>>21)|(a>>28)|(a>>35)|(a>>42))&127;
 return min(pop(rows),pop(c));
}
void finish(State s){
 counts[6]++;
 if(n>=target){
  printf("found"); for(int i=0;i<n;i++)printf(" %d%d%d",used[i]/49,used[i]/7%7,used[i]%7);
  puts("");return;
 }
 int bound=n,chosen=-1,best=99;M avail=0,un=0;
 for(int i=5;i<7;i++){
  int x=ord[i];M a=s.free[x];un|=a;bound+=cap(a);
  for(int j=0;j<7;j++){
   M opt=a&row[j];
   if(opt&&pop(opt)<best)chosen=x,avail=opt,best=pop(opt);
  }
 }
 if(bound<target||n+pop(un)<target)return;
 for(M a=avail;a;a&=a-1){
  State q=s;push(q,49*chosen+first(a),5);finish(q);n--;
 }
 s.free[chosen]&=~avail;finish(s);
}
void search(int d,State s){
 counts[d]++;
 int x=ord[d];
 for(M b:(d?boards:reps)){
  if(b&~s.free[x])continue;
  State q=s;
  for(M a=b;a;a&=a-1)push(q,x*49+first(a),d+1);
  int upper=n;M un=0;
  for(int i=d+1;i<7;i++){
   M a=q.free[ord[i]];un|=a;int c=cap(a);
   if(i<5&&c<7){upper=0;break;}
   upper+=c;
  }
  if(upper>=target&&n+pop(un)>=target){
   if(d==4){counts[5]++;finish(q);}
   else search(d+1,q);
  }
  n-=7;
 }
}
int main(int argc,char**argv){
 if(argc>2)target=atoi(argv[2]);
 for(int i=0;i<49;i++)row[i/7]|=bit(i),col[i%7]|=bit(i);
 for(int p=0;p<343;p++)for(int q=0;q<343;q++)if(p!=q){
  int dx=q/49-p/49,dy=q/7%7-p/7%7,dz=q%7-p%7;
  for(int j=0;j<7;j++)for(int k=0;k<49;k++){
   int a=j-p/49,b=k/7-p/7%7,c=k%7-p%7;
   if(dx*b==dy*a&&dx*c==dz*a&&dy*c==dz*b)ban[p][q][j]|=bit(k);
  }
 }
 int a[]={0,1,2,3,4,5,6};
 do{
  M b=0,im[8]={};bool ok=true;
  for(int i=0;i<7;i++){
   int p=i*7+a[i];
   for(M r=b;r;r&=r-1)if(ban[p][first(r)][0]&b) {
     if(pop(ban[p][first(r)][0]&b)>1)ok=false;
   }
   b|=bit(p);
   for(int t=0;t<8;t++){
    int y=t&1?6-i:i,z=t&2?6-a[i]:a[i];
    im[t]|=bit(t&4?z*7+y:y*7+z);
   }
  }
  if(ok){boards.push_back(b);if(b==*min_element(im,im+8))reps.push_back(b);}
 }while(next_permutation(a,a+7));
 printf("%zu boards, %zu representatives\n",boards.size(),reps.size());
 for(int mask=0;mask<128;mask++)if(pop(mask)==5){
  int rev=0,k=0;
  for(int j=0;j<7;j++)if(mask>>j&1)ord[k++]=j,rev|=1<<(6-j);
  if(argc>1?atoi(argv[1])!=mask:rev<mask)continue;
  for(int j=0;j<7;j++)if(!(mask>>j&1))ord[k++]=j;
  State s;for(auto &m:s.free)m=all;
  fill(counts,counts+8,0);search(0,s);
  printf("%d",mask);for(int i=1;i<=6;i++)printf(" %lld",counts[i]);puts("");fflush(stdout);
 }
}
