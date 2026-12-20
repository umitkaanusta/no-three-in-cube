// Family A special pair under box ceiling nine. Planes 0,1 are boards F,G (row/column
// sums <=2), H=F&G, U=F+G. For each H type (special_types.py) enumerate F'=F-H as
// lexicographically least under Stab(H) (row x column permutations), then all G'=G-H
// least under Stab(H,F'). Require every U window <=9 and (|F|,|G|,|H|) in table.in.
// Filter: window R can hold at most Vmax(R) points of the other five planes
// (per plane <=min(6,9-U[R]), pairs <=9-max(F[R],G[R]), triples <=9), so at least
// zeros(R)-Vmax(R) of its U-empty sites stay empty. A hitting-set DFS checks that the
// total number of empty sites can stay within the edge-model slack.
// Usage: special_pairs table.in [survivors.out] < H.txt
#include <algorithm>
#include <functional>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <vector>
using namespace std;
typedef unsigned long long u64;
int win[1225][9]; vector<int> cellwin[49];
int slackT[15][15][12]; // -1 if not allowed
int vmax[7][10];        // per-plane cap a (0..6), pair cap f (0..9)
int H[7][7],Fp[7][7],Gp[7][7],U[7][7],rdF[7],cdF[7],rdG[7],cdG[7];
int m; int minF,maxF,pmin=99,pmax=0;
struct El{int s[7]; u64 cm[128];};
vector<El> stab, stab2;
u64 img(const El&e,u64 x){u64 r=0;for(int i=0;i<7;i++)r|=e.cm[(x>>(7*i))&127]<<(7*e.s[i]);return r;}
u64 maskOf(int A[7][7]){u64 r=0;for(int i=0;i<7;i++)for(int j=0;j<7;j++)if(A[i][j])r|=1ULL<<(i*7+j);return r;}
long long nFrep,nPairs,nPass,nodesG; map<tuple<int,int>,array<long long,2>> bySize;
FILE*out;
bool winOK(int c){for(int w:cellwin[c]){int s=0;for(int k=0;k<9;k++){int x=win[w][k];s+=U[x/7][x%7];}if(s>9)return false;}return true;}
// filter: minimum number of empty sites forced by window capacities
int dem[1225];
bool hit(int budget,u64 chosen){
    for(int w=0;w<1225;w++){
        if(dem[w]<=0)continue;
        int have=0;for(int k=0;k<9;k++)if(chosen>>win[w][k]&1)have++;
        if(have>=dem[w])continue;
        if(budget==0)return false;
        for(int k=0;k<9;k++){int x=win[w][k];if(U[x/7][x%7]==0&&!(chosen>>x&1))
            if(hit(budget-1,chosen|1ULL<<x))return true;}
        return false;
    }
    return true;
}
bool filter(int slack){
    for(int w=0;w<1225;w++){
        int u=0,f=0,g=0,z=0,s=0;
        for(int k=0;k<9;k++){int x=win[w][k],i=x/7,j=x%7;u+=U[i][j];f+=H[i][j]+Fp[i][j];g+=H[i][j]+Gp[i][j];z+=U[i][j]==0;s+=2-U[i][j];}
        int a=min(6,9-u),pf=9-max(f,g); int v=min(vmax[a][pf],s);
        dem[w]=z-v;
    }
    return hit(slack,0);
}
void leaf(int nF,int nG){
    int p0=m+nF,p1=m+nG; if(p0>14||p1>14)return; int sl=slackT[p0][p1][m]; if(sl<0)return;
    u64 g=maskOf(Gp); for(auto&e:stab2)if(img(e,g)<g)return;
    nPairs++; bool ok=filter(sl); if(ok)nPass++;
    auto&b=bySize[{p0,p1}]; b[0]++; if(ok)b[1]++;
    if(ok&&out){fprintf(out,"%d %d %d %llu %llu %llu\n",p0,p1,m,maskOf(H),maskOf(Fp),g);}
}
void dfsG(int c,int nG,int nF){
    nodesG++;
    leaf(nF,nG);
    if(m+nG>=14)return;
    for(int x=c;x<49;x++){int i=x/7,j=x%7;if(H[i][j]||Fp[i][j]||rdG[i]>=2||cdG[j]>=2)continue;
        U[i][j]++; if(winOK(x)){Gp[i][j]=1;rdG[i]++;cdG[j]++;dfsG(x+1,nG+1,nF);Gp[i][j]=0;rdG[i]--;cdG[j]--;}
        U[i][j]--;}
}
void processF(int nF){
    u64 f=maskOf(Fp);
    for(auto&e:stab)if(img(e,f)<f)return;
    nFrep++;
    stab2.clear();for(auto&e:stab)if(img(e,f)==f)stab2.push_back(e);
    memcpy(rdG,rdF,sizeof rdG);memcpy(cdG,cdF,sizeof cdG);
    for(int i=0;i<7;i++){rdG[i]=0;cdG[i]=0;for(int j=0;j<7;j++){rdG[i]+=H[i][j];cdG[i]+=H[j][i];}}
    dfsG(0,0,nF);
}
void dfsF(int c,int nF){
    if(nF>=minF)processF(nF);
    if(nF>=maxF)return;
    for(int x=c;x<49;x++){int i=x/7,j=x%7;if(H[i][j]||rdF[i]>=2||cdF[j]>=2)continue;
        U[i][j]++; if(winOK(x)){Fp[i][j]=1;rdF[i]++;cdF[j]++;dfsF(x+1,nF+1);Fp[i][j]=0;rdF[i]--;cdF[j]--;}
        U[i][j]--;}
}
int main(int argc,char**argv){
    int w=0;for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++)for(int x=0;x<7;x++)for(int y=x+1;y<7;y++)for(int z=y+1;z<7;z++){int r[3]={a,b,c},q[3]={x,y,z};int k=0;for(int u:r)for(int v:q){win[w][k]=u*7+v;cellwin[u*7+v].push_back(w);k++;}w++;}
    for(int a=0;a<7;a++)for(int f=0;f<10;f++){int best=0;int b[5];
        for(b[0]=0;b[0]<=a;b[0]++)for(b[1]=0;b[1]<=b[0];b[1]++)for(b[2]=0;b[2]<=b[1];b[2]++)for(b[3]=0;b[3]<=b[2];b[3]++)for(b[4]=0;b[4]<=b[3];b[4]++){
            if(b[0]+b[1]>f||b[0]+b[1]+b[2]>9)continue; best=max(best,b[0]+b[1]+b[2]+b[3]+b[4]);}
        vmax[a][f]=best;}
    memset(slackT,-1,sizeof slackT);
    FILE*t=fopen(argv[1],"r");int n;fscanf(t,"%d",&n);for(int i=0;i<n;i++){int a,b,c,d;fscanf(t,"%d %d %d %d",&a,&b,&c,&d);slackT[a][b][c]=d;pmin=min(pmin,a);pmax=max(pmax,a);}
    out=argc>2?fopen(argv[2],"w"):nullptr;
    int nh;cin>>nh;
    long long TP=0,TS=0;
    for(int h=0;h<nh;h++){
        auto st=chrono::steady_clock::now();
        cin>>m;memset(H,0,sizeof H);memset(U,0,sizeof U);memset(rdF,0,sizeof rdF);memset(cdF,0,sizeof cdF);memset(Fp,0,sizeof Fp);memset(Gp,0,sizeof Gp);
        for(int e=0;e<m;e++){string s;cin>>s;int i=s[0]-'0',j=s[1]-'0';H[i][j]=1;U[i][j]=2;rdF[i]++;cdF[j]++;}
        stab.clear();int s[7]={0,1,2,3,4,5,6};
        do{ // column perms compatible with s
            int tau[7];bool used[7]={};
            function<void(int)> bt=[&](int j){
                if(j==7){El e;memcpy(e.s,s,sizeof s);for(int x=0;x<128;x++){u64 r=0;for(int k=0;k<7;k++)if(x>>k&1)r|=1ULL<<tau[k];e.cm[x]=r;}stab.push_back(e);return;}
                for(int c=0;c<7;c++)if(!used[c]){bool ok=true;for(int i=0;i<7;i++)if(H[s[i]][c]!=H[i][j]){ok=false;break;}
                    if(ok){used[c]=1;tau[j]=c;bt(j+1);used[c]=0;}}
            };bt(0);
        }while(next_permutation(s,s+7));
        minF=max(1,pmin-m);maxF=pmax-m;  // plane sizes from the table
        nFrep=nPairs=nPass=nodesG=0;bySize.clear();
        dfsF(0,0);
        double sec=chrono::duration<double>(chrono::steady_clock::now()-st).count();
        printf("H%d m=%d stab=%zu Freps=%lld Gnodes=%lld pairs=%lld pass=%lld %.2fs |",h,m,stab.size(),nFrep,nodesG,nPairs,nPass,sec);
        for(auto&[k,v]:bySize)printf(" %d,%d:%lld/%lld",get<0>(k),get<1>(k),v[1],v[0]);
        printf("\n");fflush(stdout);TP+=nPairs;TS+=nPass;
    }
    printf("TOTAL pairs=%lld pass=%lld\n",TP,TS);
}
