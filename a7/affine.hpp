// Included by budget.cpp with -DAFFINE=board_limit. Variables are the
// remaining free cells. Keep equations common to every admissible board
// in each plane. A truncated list contributes no equations.
static_assert(AFFINE>0);
atomic<long long> affineCalls{0},affineCuts{0};
struct BinarySystem {
    Stack row[N*CELLS]; // RHS in bit CELLS of the final word
    Stack pivots{};
    bool add(Stack v){
        for(int x=0;x<N;x++)while(v[x]&ALL){
            int i=first(v[x]);
            Stack &r=row[x*CELLS+i];
            if(!(pivots[x]&bit(i))){
                pivots[x]|=bit(i);
                r=v;
                return true;
            }
            for(int a=x;a<N;a++)v[a]^=r[a];
        }
        return !v.back();
    }
};
bool affinePossible(const Node &u,const Mask free[],const int cap[]){
    BinarySystem system;
    Stack parity;
    int need=goal;
    for(int x=0;x<N;x++){
        parity[x]=free[x];
        need-=pop(u.s[x]);
    }
    if(need&1)parity.back()|=bit(CELLS);
    if(!system.add(parity))return false;
    for(int axis=0;axis<3;axis++){
        Stack fixed{},avail{};
        int limit[N],slack=-goal;
        if(!axis){
            fixed=u.s;
            for(int i=0;i<N;i++)avail[i]=free[i],limit[i]=cap[i];
        }else{
            for(int x=0;x<N;x++)EACH(p,u.s[x]|free[x]){
                int h=axis==1?p/N:p%N,k=axis==1?p%N:p/N;
                ((u.s[x]&bit(p))?fixed:avail)[h]|=bit(x*N+k);
            }
            for(int h=0;h<N;h++){
                EACH(p,fixed[h])EACH(q,fixed[h]&(bit(p)-1))avail[h]&=~line[p][q];
                limit[h]=capacity(fixed[h],avail[h],axis==1?u.ycap[h]:u.zcap,0);
            }
        }
        for(int c:limit)slack+=c;
        if(slack<0)return false;
        for(int h=0;h<N;h++){
            if(!avail[h])continue;
            int count=0;
            Mask base=0,basis[CELLS]{},nonpivot=avail[h];
            auto visit=[&](Mask board){
                if(++count>AFFINE)return true;
                Mask m=board^fixed[h];
                if(count==1)base=m;
                for(Mask diff=m^base;diff;){
                    int p=first(diff);
                    if(!basis[p]){
                        basis[p]=diff;
                        nonpivot^=bit(p);
                        break;
                    }
                    diff^=basis[p];
                }
                return !nonpivot;
            };
            int floor=max(pop(fixed[h]),limit[h]-slack);
            for(int v=limit[h];v>=floor;--v)
                if(fill_rows(avail[h],fixed[h],FULL,2*N-v,visit))break;
            if(count>AFFINE)continue;
            if(!count)return false;
            // Nullspace of differences gives all common parity checks.
            EACH(i,nonpivot){
                Mask eq=bit(i);
                for(int j=CELLS-1;j>=0;j--)
                    if(__builtin_parityll(eq&basis[j]))eq|=bit(j);
                Stack global{};
                if(!axis)global[h]=eq;
                else EACH(p,eq)global[p/N]|=bit(axis==1?h*N+p%N:(p%N)*N+h);
                if(__builtin_parityll(eq&base))global.back()|=bit(CELLS);
                if(!system.add(global))return false;
            }
        }
    }
    return true;
}
bool affine(const Node &u,const Mask free[],const int cap[]){
    affineCalls++;
    if(affinePossible(u,free,cap))return true;
    affineCuts++;
    return false;
}
