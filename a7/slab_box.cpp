// Enumerate nonnegative 7x7 matrices with entries <=2, row and column
// sums <=6, total T, and every three rows by three columns summing to <=8.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <vector>
using namespace std;
using Row=array<int,7>;
vector<Row> choices[7];
Row rows[7],cols{},profile;
long long nodes[8],hits;
int best=-1;
bool latin;
bool ok(const Row &r,int d){
    for(int j=0;j<7;j++){
        if(cols[j]+r[j]>6)return false;
        if(j && r[j]>r[j-1]){
            bool tie=true;
            for(int i=0;i<d;i++)if(rows[i][j]!=rows[i][j-1])tie=false;
            if(tie)return false;
        }
    }
    for(int i=0;i<d;i++)for(int l=0;l<i;l++){
        int a=0,b=0,c=0;
        bool uneven[7]{};
        for(int j=0;j<7;j++){
            int t=r[j]+rows[i][j]+rows[l][j];
            if(t>a)swap(a,t);
            if(t>b)swap(b,t);
            c=max(c,t);
            if(!latin&&a+b+c>8)return false;
            if(latin){
                if(a+b+c>9)return false;
                uneven[j]=r[j]!=1||rows[i][j]!=1||rows[l][j]!=1;
                if(uneven[j]){
                    int x=0,y=0;
                    for(int k=0;k<7;k++)if(k!=j){
                        int w=r[k]+rows[i][k]+rows[l][k];
                        if(w>x)swap(w,x);
                        y=max(y,w);
                    }
                    if(x+y+r[j]+rows[i][j]+rows[l][j]>8)return false;
                }
            }
        }
    }
    return true;
}
void visit(int d,int pairs){
    nodes[d]++;
    if(d==7){
        hits++;
        best=max(best,pairs);
        return;
    }
    for(auto &r:choices[profile[d]]){
        if(d&&profile[d]==profile[d-1]&&rows[d-1]<r)continue;
        if(!ok(r,d))continue;
        rows[d]=r;
        for(int j=0;j<7;j++)cols[j]+=r[j];
        visit(d+1,pairs+count(r.begin(),r.end(),2));
        for(int j=0;j<7;j++)cols[j]-=r[j];
    }
}
void profiles(int i,int left,int top){
    if(i==7){
        if(left)return;
        hits=0;best=-1;
        visit(0,0);
        for(int a:profile)printf("%d",a);
        printf(" hits %lld max2 %d\n",hits,best);
        fflush(stdout);
        return;
    }
    for(int x=min(top,left);x>=0&&x*(7-i)>=left;x--){
        if(!latin&&i==2&&profile[0]+profile[1]+x>16)continue;
        profile[i]=x;profiles(i+1,left-x,x);
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    latin=getenv("LATIN")!=nullptr;
    for(int k=0;k<2187;k++){
        int s=0,v=k;Row r;
        for(int &x:r){x=v%3;s+=x;v/=3;}
        if(s<=6)choices[s].push_back(r);
    }
    auto start=chrono::steady_clock::now();
    profiles(0,atoi(argv[1]),6);
    for(auto x:nodes)printf("%lld ",x);
    printf("seconds %.4f\n",chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
