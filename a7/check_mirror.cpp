// Audit the reverse projection table and mirror domain sizes independently
// of the fast deficit masks. Same legal-board enumerator as shell.cpp.
#define SHELL_AUDIT
#include "shell.cpp"
#include <cassert>
int main(){
    static_assert(N==7);
    setup();
    for(int d=0;d<3;d++)h[d][0]=2,h[d][1]=4;
    for(int i=0;i<49;i++){
        Reverse table{Board(bit(i))};
        for(int l=0;l<2;l++)for(int k=0;k<49;k++)for(int j=0;j<49;j++){
            // p and q have y=2,4. The third point is at x=2 or 4.
            int dy=k/7-2;
            bool hit=dy!=0&&dy!=2
                && 2*(2+2*l-i%7)==dy*(j%7-i%7)
                && 2*(k%7-i/7)==dy*(j/7-i/7);
            assert(hit==bool(table.hit[l][k]&bit(j)));
        }
    }
    int masks[]={11,35,41,42,67,73};
    long long count[6][6][2]={};
    enumerate(0,11,[&](Mask m){
        int lines[2][7]={};
        EACH(i,m){lines[0][i/7]++;lines[1][i%7]++;}
        int type[2][6]={};
        for(int d=0;d<2;d++){
            auto a=lines[d];
            if(a[2]!=a[4])return false;
            for(int k=0;k<6;k++){
                int sum=0;
                EACH(i,masks[k])sum+=a[i];
                if(a[2]==1&&sum==6)type[d][k]=1;
                if(a[2]==2&&sum==5)type[d][k]=2;
            }
        }
        for(int i=0;i<6;i++)for(int j=0;j<6;j++)
            if(type[0][i]&&type[0][i]==type[1][j])
                count[i][j][type[0][i]-1]++;
        return false;
    });
    for(int i=0;i<6;i++)for(int j=0;j<6;j++)
        printf("%d %d %lld %lld\n",masks[i],masks[j],count[i][j][0],count[i][j][1]);
}
