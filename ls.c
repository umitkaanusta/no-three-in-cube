/* Annealed swap local search on the orbit-reduced problem.
   ls PROBLEM SECONDS SEED TEMP  -> prints best weight and chosen orbits.
   State is always feasible. A move inserts one orbit and evicts whatever blocks it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
static uint64_t s; static inline uint64_t rn(void){s^=s<<13;s^=s>>7;s^=s<<17;return s*2685821657736338717ULL;}
static inline int ri(int n){return (int)((rn()>>32)*(uint64_t)n>>32);}
static inline double rd(void){return (rn()>>11)*0x1p-53;}
typedef struct{int id,k;}E;
int N,M,*w,*cn,*on,*cnt,*conf,*in,*bk,*pos; E **cl,**ol; 
#define B 4
int *bl[B],bs[B]; /* outside orbits bucketed by number of blocking lines */
static void brem(int o){int b=bk[o];if(b<0)return;int l=bl[b][--bs[b]];bl[b][pos[o]]=l;pos[l]=pos[o];bk[o]=-1;}
static void bput(int o){int b=in[o]?-1:(conf[o]<B-1?conf[o]:B-1);if(b==bk[o])return;brem(o);if(b>=0){pos[o]=bs[b];bl[b][bs[b]++]=o;bk[o]=b;}}
static void flip(int o,int sg){in[o]=sg>0;
 for(int i=0;i<on[o];i++){int c=ol[o][i].id,a=cnt[c],b=a+sg*ol[o][i].k;cnt[c]=b;
  for(int j=0;j<cn[c];j++){E e=cl[c][j];int d=(b+e.k>2)-(a+e.k>2);if(d){conf[e.id]+=d;bput(e.id);}}}
 bput(o);}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int ac,char**av){FILE*f=fopen(av[1],"r");double T=atof(av[2]),temp=atof(av[4]);s=strtoull(av[3],0,10)*0x9E3779B97F4A7C15ULL+1;
 if(fscanf(f,"%d %d",&N,&M)!=2)return 1;
 #define A(p,n) p=calloc((n)+1,sizeof *p)
 A(w,N);A(on,N);A(ol,N);A(conf,N);A(in,N);A(bk,N);A(pos,N);A(cn,M);A(cl,M);A(cnt,M);
 for(int b=0;b<B;b++)A(bl[b],N);
 for(int i=0;i<N;i++)if(fscanf(f,"%d",w+i)!=1)return 1;
 for(int c=0;c<M;c++){if(fscanf(f,"%d",cn+c)!=1)return 1;A(cl[c],cn[c]);for(int j=0;j<cn[c];j++){if(fscanf(f,"%d %d",&cl[c][j].id,&cl[c][j].k)!=2)return 1;on[cl[c][j].id]++;}}
 for(int i=0;i<N;i++){A(ol[i],on[i]);on[i]=0;}
 for(int c=0;c<M;c++)for(int j=0;j<cn[c];j++){int o=cl[c][j].id;ol[o][on[o]++]=(E){c,cl[c][j].k};}
 for(int i=0;i<N;i++){bk[i]=-1;bput(i);}
 int *best,*rem;A(best,N);A(rem,N);int W=0,bw=0;double t0=now(),tb=0;uint64_t it=0;double hot=temp;
 for(;;it++){if(!(it&4095)){double t=now()-t0;if(t>T)break;double ph=fmod(t,20)/20;hot=temp*(1.6-1.2*ph);} /* 20s reheats */
  int b;if(bs[0])b=0;else{double r=rd();b=r<0.85?1:r<0.98?2:3;if(!bs[b])continue;}
  int o=bl[b][ri(bs[b])];
  if(b==0){flip(o,1);W+=w[o];}
  else{int nr=0,rw=0;
   for(int i=0;i<on[o];i++){int c=ol[o][i].id,k=ol[o][i].k,v=cnt[c]+k;if(v<=2)continue;
    for(int q=0;q<nr;q++)for(int j=0;j<cn[c];j++)if(cl[c][j].id==rem[q])v-=cl[c][j].k;
    while(v>2){int st=ri(cn[c]),j;for(int z=0;;z++){j=(st+z)%cn[c];int e=cl[c][j].id,dup=0;if(!in[e])continue;for(int q=0;q<nr;q++)dup|=rem[q]==e;if(!dup)break;}
     rem[nr++]=cl[c][j].id;rw+=w[cl[c][j].id];v-=cl[c][j].k;}}
   int d=w[o]-rw;if(d<0&&rd()>=exp(d/hot))continue;
   for(int q=0;q<nr;q++)flip(rem[q],-1);flip(o,1);W+=d;}
  if(W>bw){bw=W;memcpy(best,in,N*sizeof(int));tb=now()-t0;}}
 printf("%d %.1f %llu\n",bw,tb,(unsigned long long)it);for(int i=0;i<N;i++)if(best[i])printf("%d ",i);puts("");}
