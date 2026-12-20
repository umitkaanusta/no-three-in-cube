// Independent check of special_pairs.cpp. Plane 0 runs over F types (sizes 12..14,
// S7xS7 orbit representatives from special_types.py); plane 1 over ALL labelled boards G
// with U=F+G windows <=9, kept if lexicographically least under Stab(F). No H list,
// no F' step. Allowed (|F|,|G|,m) and slack come from table2.in (m up to 14).
// The forced-empty filter is reimplemented by subset enumeration.
// Usage: check_special_pairs table2.in F.txt [survivors.out]  (prints per-key counts)
#include <algorithm>
#include <functional>
#include <cstdio>
#include <cstring>
#include <map>
#include <tuple>
#include <vector>
using namespace std;
typedef unsigned long long u64;
int R3[35][3]; int F[7][7],G[7][7],U[7][7],rg[7],cg[7],nF,sl[15][15][15];
int VM[7][10];
vector<pair<vector<int>,vector<int>>> st;  // (sigma,tau)
map<tuple<int,int,int>,pair<long long,long long>> cnt;
FILE*dumpf=nullptr;
bool windowsAt(int i,int j){ // all windows containing (i,j) have U-sum <=9
    for(int a=0;a<35;a++){bool ri=R3[a][0]==i||R3[a][1]==i||R3[a][2]==i;if(!ri)continue;
        for(int b=0;b<35;b++){bool cj=R3[b][0]==j||R3[b][1]==j||R3[b][2]==j;if(!cj)continue;
            int s=0;for(int x=0;x<3;x++)for(int y=0;y<3;y++)s+=U[R3[a][x]][R3[b][y]];if(s>9)return false;}}
    return true;}
u64 enc(int A[7][7]){u64 r=0;for(int i=0;i<7;i++)for(int j=0;j<7;j++)if(A[i][j])r|=1ULL<<(i*7+j);return r;}
bool canonical(){u64 g=enc(G);
    for(auto&[s,t]:st){u64 r=0;for(int i=0;i<7;i++)for(int j=0;j<7;j++)if(G[i][j])r|=1ULL<<(s[i]*7+t[j]);if(r<g)return false;}
    return true;}
int dem[1225],dz[1225][9],nd;
bool coverable(int slack){
    // collect demanded windows, candidate zero cells; try all subsets of size <=slack
    vector<int> cand;
    for(int w=0;w<nd;w++)for(int k=0;k<9;k++)if(dz[w][k]>=0&&find(cand.begin(),cand.end(),dz[w][k])==cand.end())cand.push_back(dz[w][k]);
    int n=cand.size();
    vector<int> pick;
    function<bool(int,int)> rec=[&](int from,int left)->bool{
        bool ok=true;
        for(int w=0;w<nd&&ok;w++){int h=0;for(int c:pick)for(int k=0;k<9;k++)if(dz[w][k]==c)h++; if(h<dem[w])ok=false;}
        if(ok)return true; if(!left)return false;
        for(int x=from;x<n;x++){pick.push_back(cand[x]);if(rec(x+1,left-1))return true;pick.pop_back();}
        return false;};
    return rec(0,slack);
}
bool filter(int slack){
    nd=0;
    for(int a=0;a<35;a++)for(int b=0;b<35;b++){
        int u=0,f=0,g=0,z=0,free=0;int zc[9];int k=0;
        for(int x=0;x<3;x++)for(int y=0;y<3;y++){int i=R3[a][x],j=R3[b][y];u+=U[i][j];f+=F[i][j];g+=G[i][j];free+=2-U[i][j];
            zc[k++]=U[i][j]==0?i*7+j:-1; z+=U[i][j]==0;}
        int cap=min(free,VM[min(6,9-u)][9-max(f,g)]);
        if(z-cap>0){if(z-cap>slack)return false;dem[nd]=z-cap;memcpy(dz[nd],zc,sizeof zc);nd++;}
    }
    return coverable(slack);
}
int fsuf[50],mmin=99,gmin=99;
void dfs(int c,int n){
    int m=0;for(int i=0;i<7;i++)for(int j=0;j<7;j++)m+=F[i][j]&G[i][j];
    if(n-m>14-mmin||m+fsuf[c]<mmin)return;  // final m>=mmin, |G|<=14
    if(c<49){int r=c/7; if(n+(2-rg[r])+2*(6-r)<gmin)return;}  // |G| must reach gmin
    if(n>=gmin&&sl[nF][n][m]>=0&&canonical()){auto&e=cnt[{nF,n,m}];e.first++;if(filter(sl[nF][n][m])){e.second++; if(dumpf){u64 f=enc(F),g=enc(G); fprintf(dumpf,"%d %d %d %llu %llu %llu\n",nF,n,m,f&g,f&~g,g&~f);}}}
    if(n==14)return;
    for(int x=c;x<49;x++){int i=x/7,j=x%7;if(rg[i]==2||cg[j]==2)continue;
        G[i][j]=1;U[i][j]++;rg[i]++;cg[j]++;
        if(windowsAt(i,j))dfs(x+1,n+1);
        G[i][j]=0;U[i][j]--;rg[i]--;cg[j]--;}
}
int main(int argc,char**argv){
    int k=0;for(int a=0;a<7;a++)for(int b=a+1;b<7;b++)for(int c=b+1;c<7;c++){R3[k][0]=a;R3[k][1]=b;R3[k][2]=c;k++;}
    for(int a=0;a<7;a++)for(int f=0;f<10;f++){int best=0;
        for(int t=0;t<16807;t++){int v[5],x=t;bool ok=true;for(int q=0;q<5;q++){v[q]=x%7;x/=7;if(v[q]>a)ok=false;}if(!ok)continue;
            for(int p=0;p<5&&ok;p++)for(int q=p+1;q<5&&ok;q++){if(v[p]+v[q]>f)ok=false;for(int r=q+1;r<5;r++)if(v[p]+v[q]+v[r]>9)ok=false;}
            if(ok)best=max(best,v[0]+v[1]+v[2]+v[3]+v[4]);}
        VM[a][f]=best;}
    memset(sl,-1,sizeof sl);FILE*t=fopen(argv[1],"r");int n;fscanf(t,"%d",&n);
    for(int i=0;i<n;i++){int a,b,c,d;fscanf(t,"%d %d %d %d",&a,&b,&c,&d);sl[a][b][c]=d;mmin=min(mmin,c);gmin=min(gmin,b);}
    if(argc>3)dumpf=fopen(argv[3],"w");
    FILE*f=fopen(argv[2],"r");int nt;fscanf(f,"%d",&nt);
    for(int q=0;q<nt;q++){
        fscanf(f,"%d",&nF);memset(F,0,sizeof F);memset(G,0,sizeof G);memset(rg,0,sizeof rg);memset(cg,0,sizeof cg);
        for(int e=0;e<nF;e++){char s[4];fscanf(f,"%s",s);F[s[0]-'0'][s[1]-'0']=1;}
        memcpy(U,F,sizeof U);
        st.clear();vector<int> s={0,1,2,3,4,5,6};
        do{ // tau must send column j of F to column tau[j] of the row-permuted F
            vector<int> tau(7,-1);vector<int> used(7,0);
            function<void(int)> bt=[&](int j){ if(j==7){st.push_back({s,tau});return;}
                for(int c=0;c<7;c++)if(!used[c]){bool ok=true;for(int i=0;i<7;i++)if(F[i][j]!=F[s[i]][c]){ok=false;break;}
                    if(ok){used[c]=1;tau[j]=c;bt(j+1);used[c]=0;}}};
            bt(0);
        }while(next_permutation(s.begin(),s.end()));
        // check: each element really fixes F
        for(auto&[a,b]:st)for(int i=0;i<7;i++)for(int j=0;j<7;j++)if(F[a[i]][b[j]]!=F[i][j]){puts("bad stab");return 1;}
        fsuf[49]=0;for(int x=48;x>=0;x--)fsuf[x]=fsuf[x+1]+F[x/7][x%7];
        dfs(0,0);
        fprintf(stderr,"type %d done stab=%zu\n",q,st.size());
    }
    long long A=0,B=0;
    for(auto&[k,v]:cnt){printf("%d %d %d %lld %lld\n",get<0>(k),get<1>(k),get<2>(k),v.first,v.second);A+=v.first;B+=v.second;}
    printf("TOTAL %lld %lld\n",A,B);
}
