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
            // The z board uses (x,y) rather than (y,z).
            int delta=k%7-2;
            bool zhit=delta!=0&&delta!=2
                && 2*(2+2*l-i/7)==delta*(j/7-i/7)
                && 2*(k/7-i%7)==delta*(j%7-i%7);
            assert(zhit==bool(table.toZ[j][l]&bit(k)));
        }
    }
    int masks[]={11,35,41,42,67,73};
    long long count[6][6][2]={};
    vector<Board> outer[6][6];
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
            if(type[0][i]&&type[0][i]==type[1][j]){
                count[i][j][type[0][i]-1]++;
                if(type[0][i]==1)outer[i][j].emplace_back(m);
            }
        return false;
    });
    // Group candidates by the two x lines as in the search.
    // Single-cell tests suffice because group rejections combine by OR.
    for(auto &row:outer)for(auto &boards:row){
        unordered_map<unsigned,List> groups;
        for(auto &b:boards)groups[key(b.col[2],b.col[4])].push_back(&b);
        for(auto &[k,list]:groups){
            Group group;
            group.init(list);
            for(size_t base=0;base<list.size();base+=64){
                for(int i=-1;i<CELLS;i++){
                    Mask ban=i<0?0:bit(i),want=0;
                    for(size_t j=base;j<min(base+64,list.size());j++)
                        if(!(list[j]->m&ban))want|=bit(j-base);
                    assert(group.filter(base/64,ban,list.size()-base)==want);
                }
            }
        }
    }
    for(int i=0;i<6;i++)for(int j=0;j<6;j++)
        printf("%d %d %lld %lld\n",masks[i],masks[j],count[i][j][0],count[i][j][1]);
}
