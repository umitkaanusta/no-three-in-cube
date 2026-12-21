// Given only the x-y and x-z line totals, complete x planes.
// mode 0 enforces coordinate planes, 1 adds body diagonals, 2 enforces all.
// A positive node limit is a pilot. Optional "print" emits complete leaves.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
using Lists=array<vector<Mask>,N>;
struct Search {
    int row[N][N]{},col[N][N]{};
    Stack s{};
    long long limit=0,nodes=0,leaves=0,dead[N+1]{};
    bool print=false,cut=false;
    void generate(vector<Mask>& v,int h,int r,Mask board,Mask free) {
        if(r==N){v.push_back(board);return;}
        Mask need=0;
        for(int j=0;j<N;j++){
            int k=col[h][j]-pop(board&colm[j]);
            if(k>pop(free&colm[j]))return;
            if(!k)free&=~colm[j];
            else if(k==N-r)need|=bit(r*N+j);
        }
        Mask a=free&rowm[r];
        free&=~rowm[r];
        for(Mask b=a;;b=(b-1)&a){
            if(pop(b)==row[h][r] && !(need&~b)){
                Mask next=free;
                EACH(i,b) EACH(j,board) next&=~line[i][j];
                generate(v,h,r+1,board|b,next);
            }
            if(!b)break;
        }
    }
    void dfs(int open,const Lists &options,Stack ban){
        if(limit && nodes>=limit){cut=true;return;}
        nodes++;
        if(!open){
            leaves++;
            if(print){
                printf("SET");
                for(int h=0;h<N;h++)EACH(i,s[h])printf(" %d%d%d",h,int(i/N),int(i%N));
                puts("");
            }
            return;
        }
        int pick=-1;
        Lists valid;
        EACH(h,open){
            auto &v=valid[h];
            for(Mask m:options[h])if(!(ban[h]&m))v.push_back(m);
            if(v.empty()){dead[N-pop(open)]++;return;}
            if(pick<0 || v.size()<valid[pick].size())pick=h;
        }
        int rest=open^int(bit(pick));
        for(Mask m:valid[pick]){
            s[pick]=m;
            Stack next=ban;
            EACH(h,rest) EACH(a,FULL^open){
                auto &p=proj[pick][a][h];
                EACH(i,m) EACH(j,s[a])next[h]|=p[i][j];
            }
            dfs(rest,valid,next);
            if(cut)return;
        }
    }
};
#ifndef VIEWS_LIBRARY
int main(int argc,char**argv){
    if(argc<3)return 1;
    int mode=atoi(argv[1]);
    setup();
    if(mode<2)for(int a=0;a<N;a++)for(int b=0;b<N;b++)
        for(int i=0;i<CELLS;i++)for(int j=0;j<CELLS;j++){
            int u=abs(i/N-j/N),v=abs(i%N-j%N);
            if(u && v && !(mode==1 && u==v && u==abs(a-b)))
                for(int h=0;h<N;h++)proj[a][b][h][i][j]=0;
        }
    int k;
    while(scanf("%d",&k)==1){
        Search t;
        t.limit=atoll(argv[2]);t.print=argc>3;
        for(int i=0;i<k;i++){
            int id;
            if(scanf("%d",&id)!=1 || id<0 || id>=N*CELLS)abort();
            t.row[id/CELLS][id/N%N]++;
            t.col[id/CELLS][id%N]++;
        }
        Lists options;
        for(int h=0;h<N;h++)t.generate(options[h],h,0,0,ALL);
        if(argc>3 && string(argv[3])=="counts"){
            for(auto &v:options)printf("%zu ",v.size());
            puts("");
            continue;
        }
        t.dfs(FULL,options,{});
        printf("END %d %lld %lld",t.cut,t.nodes,t.leaves);
        for(int i=0;i<N;i++)printf(" %lld",t.dead[i]);
        puts("");fflush(stdout);
    }
}
#endif
