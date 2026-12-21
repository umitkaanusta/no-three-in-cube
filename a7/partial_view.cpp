// Keep the two margins of every x plane. The mask says which yz cells
// have a known total along x. All other x lines still have capacity two.
#define VIEWS_LIBRARY
#include "two_views.cpp"
struct Partial: Search {
    Mask known=0,one=0,two=0;
    void visit(int open,const Lists &options,const Stack &ban,Mask once,Mask twice){
        if(limit && nodes>=limit){cut=true;return;}
        nodes++;
        // once means >=1. Need one or two additional occurrences.
        Mask need2=known&two&~once;
        Mask need1=known&((one&~once)|(two&once&~twice));
        if(!open){
            if(need1||need2)return;
            leaves++;
            if(print){
                printf("SET");
                for(int h=0;h<N;h++)EACH(i,s[h])printf(" %d%d%d",h,int(i/N),int(i%N));
                puts("");
            }
            return;
        }
        Mask full=twice|(known&(~(one|two)|(one&once)));
        Lists valid;
        Stack support{};
        Mask any=0,multi=0,three=0;
        EACH(h,open){
            auto &v=valid[h];
            Mask skip=full|ban[h],a=0;
            for(Mask m:options[h])if(!(m&skip)){v.push_back(m);a|=m;}
            if(v.empty())return;
            support[h]=a;
            three|=multi&a;multi|=any&a;any|=a;
        }
        if((need2&~multi)||(need1&~any))return;
        // If k occurrences are needed and exactly k planes can supply
        // the cell, every such plane must use it.
        Mask tight=(need2&~three)|(need1&~multi);
        int pick=-1;
        EACH(h,open){
            auto &v=valid[h];
            Mask must=tight&support[h];
            if(must)v.erase(remove_if(v.begin(),v.end(),[&](Mask m){return (m&must)!=must;}),v.end());
            if(v.empty())return;
            if(pick<0||v.size()<valid[pick].size())pick=h;
        }
        int rest=open^(1<<pick);
        for(Mask m:valid[pick]){
            s[pick]=m;
            Stack next=ban;
            EACH(h,rest)EACH(a,FULL^open){
                auto &p=proj[pick][a][h];
                EACH(i,m)EACH(j,s[a])next[h]|=p[i][j];
            }
            visit(rest,valid,next,once|m,twice|(once&m));
            if(cut)return;
        }
    }
};
int main(int argc,char **argv){
    if(argc<3)return 1;
    setup();
    if(atoi(argv[1])==0)for(int a=0;a<N;a++)for(int b=0;b<N;b++)
        for(int i=0;i<CELLS;i++)for(int j=0;j<CELLS;j++)
            if(i/N!=j/N&&i%N!=j%N)
                for(int h=0;h<N;h++)proj[a][b][h][i][j]=0;
    int k;
    unsigned long long mask;
    while(scanf("%d%llu",&k,&mask)==2){
        Partial t;
        t.known=mask;t.limit=atoll(argv[2]);t.print=argc>3;
        for(int i=0;i<k;i++){
            int id;
            if(scanf("%d",&id)!=1||id<0||id>=N*CELLS)abort();
            t.row[id/CELLS][id/N%N]++;
            t.col[id/CELLS][id%N]++;
            Mask m=bit(id%CELLS);
            if(t.two&m)abort();
            t.two|=t.one&m;t.one^=m;
        }
        Lists options;
        for(int h=0;h<N;h++)t.generate(options[h],h,0,0,ALL);
        t.visit(FULL,options,{},0,0);
        printf("END %d %lld %lld\n",t.cut,t.nodes,t.leaves);fflush(stdout);
    }
}
