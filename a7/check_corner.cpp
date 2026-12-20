// Verify each reported side-six set and count single-cell extensions by
// walking the line through each pair in the surrounding eight-cube.
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
using P=array<int,3>;
int id(P a){return (a[0]+1)*64+(a[1]+1)*8+a[2]+1;}
bool inside(P a){
    for(int x:a)if(x< -1||x>6)return false;
    return true;
}
bool addable(const vector<P>& pts,P p){
    for(size_t i=0;i<pts.size();i++)for(size_t j=0;j<i;j++){
        bool line=true;
        for(int a=0;a<3;a++)for(int b=0;b<a;b++)
            if((pts[i][a]-p[a])*(pts[j][b]-p[b])!=(pts[i][b]-p[b])*(pts[j][a]-p[a]))
                line=false;
        if(line)return false;
    }
    return true;
}
int best;
void extend(vector<P>&pts,const vector<P>&available,int from){
    if(int(pts.size())>best)best=pts.size();
    for(int i=from;i<int(available.size());i++){
        if(int(pts.size()+available.size())-i<=best)break;
        if(addable(pts,available[i])){
            pts.push_back(available[i]);
            extend(pts,available,i+1);
            pts.pop_back();
        }
    }
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    int k=atoi(argv[1]),count=0;
    long long hist[128]{};
    string line;
    while(getline(cin,line)){
        istringstream f(line);
        string tag;
        f>>tag;
        if(tag=="DONE")continue;
        if(tag!="SET")return 1;
        vector<P> points;
        int cell[512]{};
        string s;
        while(f>>s){
            if(s.size()!=3||s.find_first_not_of("012345")!=string::npos)return 1;
            P p{s[0]-'0',s[1]-'0',s[2]-'0'};
            if(cell[id(p)])return 1;
            cell[id(p)]=1;
            points.push_back(p);
        }
        if(int(points.size())!=k)return 1;
        count++;
        for(int i=0;i<k;i++)for(int j=0;j<i;j++){
            P a=points[i],b=points[j],d{};
            int g=0;
            for(int h=0;h<3;h++)g=gcd(g,d[h]=b[h]-a[h]);
            for(int &v:d)v/=g;
            for(int sign:{1,-1}){
                P p=a;
                while(true){
                    for(int h=0;h<3;h++)p[h]+=sign*d[h];
                    if(!inside(p))break;
                    if(p==b)continue;
                    if(cell[id(p)]==1)return 2;
                    cell[id(p)]=2;
                }
            }
        }
        for(int v=0;v<8;v++){
            vector<P> available;
            for(int p=0;p<512;p++)if(!cell[p]){
                int sides=0;bool ok=true;
                for(int h=0;h<3;h++){
                    int a=(p>>(3*h))&7;
                    if(a==0||a==7){
                        sides++;
                        if((a==7)!=bool((v>>h)&1))ok=false;
                    }
                }
                if(ok&&sides)available.push_back({p/64-1,p/8%8-1,p%8-1});
            }
            hist[available.size()]++;
            extend(points,available,0);
        }
    }
    printf("%d roots %d",k,count);
    for(int i=0;i<128;i++)if(hist[i])printf(" %d:%lld",i,hist[i]);
    printf(" maximum %d\n",best);
}
