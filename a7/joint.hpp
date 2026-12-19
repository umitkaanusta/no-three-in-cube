// Included by budget.cpp with -DJOINT=limit, inside namespace budget.
// With slack s, at most s open planes can miss their cap. Ignore the
// extra points in those planes and seek compatible top boards elsewhere.
// A real completion witnesses this test by restriction. Abort to "maybe"
// after JOINT board trials. No trial limit can justify a rejection.
static_assert(JOINT>0);
atomic<long long> jointCalls{0},jointTrials{0},jointCuts{0},jointLimits{0};
bool coexist(const Node &u,const Mask free[],const int cap[],int open,int slack){
    Stack fixed=u.s;
    int trials=0;
    auto dfs=[&](auto &self,int left,int skips,const Mask avail[])->bool{
        if(pop(left)<=skips)return true;
        int h=-1;
        double best=1e99;
        EACH(i,left){
            int need=cap[i]-pop(fixed[i]);
            double score=choose[pop(avail[i])][need]*density[cap[i]];
            if(score<best)best=score,h=i;
        }
        int rest=left^(1<<h);
        Mask old=fixed[h];
        auto tryBoard=[&](Mask m){
            if(++trials>JOINT || pop(rest)<=skips)return true;
            Stack next;
            // Only triples with a new point in h can add bans. The third
            // point may belong to a previously chosen board or a fixed row.
            EACH(x,rest){
                Mask ban=0;
                for(int a=0;a<N;a++)if(a!=h && a!=(int)x && fixed[a])
                    EACH(j,fixed[a]) EACH(i,m & ~old) ban|=proj[h][a][x][i][j];
                next[x]=avail[x]&~ban;
            }
            fixed[h]=m;
            bool ok=self(self,rest,skips,next.data());
            fixed[h]=old;
            return ok;
        };
        if(fill_rows(avail[h],old,FULL,2*N-cap[h],tryBoard))return true;
        return skips && self(self,rest,skips-1,avail);
    };
    bool ok=dfs(dfs,open,slack,free);
    jointCalls++; jointTrials+=trials;
    if(!ok)jointCuts++;
    if(trials>JOINT)jointLimits++;
    return ok;
}
