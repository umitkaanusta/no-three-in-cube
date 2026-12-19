// Included inside namespace budget. Store points in original x coordinates.
// Rotate only while generating boards, preserving all earlier absences.
static Stack rotateView(const Stack &s,int axis){
    if(!axis)return s;
    Stack out{};
    for(int x=0;x<N;x++)EACH(i,s[x]){
        int h=axis==1?i/N:i%N,t=axis==1?i%N:i/N;
        out[h]|=bit(x*N+t);
    }
    return out;
}
static int* limits(Node& u,int d){
    return d==0?u.xcap:d==1?u.ycap:u.zlimits;
}
static int closed(const Node& u,int d){
    return d==0?u.done:d==1?u.closedY:u.closedZ;
}
static void place(Node& u,int d,int h,Mask board){
    if(!d){
        u.s[h]=board;u.done|=1<<h;
    }else{
        EACH(p,board)u.s[p/N]|=bit(d==1?h*N+p%N:(p%N)*N+h);
        (d==1?u.closedY:u.closedZ)|=1<<h;
        if(closed(u,d)==FULL)u.done=FULL;
    }
}
struct AxisView {
    Stack fixed,avail;
    int open,slack;
    void init(const Node &u,const Stack& free,int d,const int cap[]){
        fixed=rotateView(u.s,d);
        avail=rotateView(free,d);
        open=FULL^closed(u,d);
        slack=accumulate(cap,cap+N,0)-goal;
    }
    int next(const int cap[],double& best)const{
        int h=-1;
        best=1e99;
        EACH(i,open){
            int v=cap[i],k=v-pop(fixed[i]);
            double cost=choose[pop(avail[i])][k]*density[v];
            if(cost<best)h=i,best=cost;
        }
        return h;
    }
    // Estimate the entire list, including bands following a missed cap.
    double score(const int cap[],bool normalize)const{
        int tmp[N];copy(cap,cap+N,tmp);
        double total=0,progress=0;
        for(int left=slack;left>=0;left--){
            double cost;
            int h=next(tmp,cost);
            total+=cost;
            progress+=cost*(tmp[h]-pop(fixed[h]));
            if(tmp[h]==pop(fixed[h]))break;
            tmp[h]--;
        }
        // Approximate log branching per newly fixed point.
        if(normalize&&total>0)return log1p(total)/max(1.,progress/total);
        return total;
    }
};
