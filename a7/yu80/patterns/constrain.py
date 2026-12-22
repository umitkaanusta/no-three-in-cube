"""Write copies of perpplane.cpp and budget.cpp with a size-pattern constraint on all three directions.

    python3 a7/yu80/patterns/constrain.py OUTPUT_DIR        # from the repository root
    clang++ -O3 -std=c++17 -pthread -DREUSE -DN=7 OUTPUT_DIR/budget.cpp -o OUTPUT_DIR/b7
RES=file then lists the allowed patterns, one per line, hex digits, both orientations.
"""
import shutil
import sys
from pathlib import Path

out = Path(sys.argv[1])
out.mkdir(parents=True, exist_ok=True)
for f in [*Path('a7').glob('*.cpp'), *Path('a7').glob('*.hpp')]:
    shutil.copy(f, out)
s = Path('a7/perpplane.cpp').read_text()
helper = r'''
static vector<array<int,N>> &patterns(){
    static vector<array<int,N>> v=[]{
        vector<array<int,N>> r;
        if(getenv("RES")){
            FILE *f=fopen(getenv("RES"),"r");char t[64];
            if(!f)abort();
            while(fscanf(f,"%63s",t)==1){
                array<int,N> a{};
                for(int i=0;i<N;i++)a[i]=t[i]<='9'?t[i]-'0':t[i]-'a'+10;
                r.push_back(a);
            }
            fclose(f);
        }
        return r;
    }();
    return v;
}
// Tighten upper bounds hi to the patterns with lo <= pattern <= hi; false if there is none.
static bool fit(const int lo[N],int hi[N]){
    auto &v=patterns();
    if(v.empty())return true;
    int m[N]{};bool ok=false;
    for(auto &a:v){
        bool g=true;
        for(int i=0;i<N;i++)g&=lo[i]<=a[i]&&a[i]<=hi[i];
        if(g){ok=true;for(int i=0;i<N;i++)m[i]=max(m[i],a[i]);}
    }
    if(ok)copy(m,m+N,hi);
    return ok;
}
'''
edits = [
    ("\nint test(const Node &u, Mask free[N], int cap[N]", helper + "int test(const Node &u, Mask free[N], int cap[N]"),
    ("            if (l < 0) return 1 + axis;\n        }\n",
     "            if (l < 0) return 1 + axis;\n        }\n"
     "        {int lo[N];for(int j=0;j<N;j++)lo[j]=pop(fixed[j]);if(!fit(lo,tcap))return 1+axis;}\n"),
    ("central) { centralCuts++; return 0; }\n    return 3;",
     "central) { centralCuts++; return 0; }\n"
     "    {int lo[N];for(int h=0;h<N;h++)lo[h]=pop(u.s[h]);if(!fit(lo,cap))return 0;}\n    return 3;"),
]
for a, b in edits:
    assert s.count(a) == 1, a
    s = s.replace(a, b)
(out / 'perpplane.cpp').write_text(s)
