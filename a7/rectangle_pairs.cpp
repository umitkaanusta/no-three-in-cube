// Count candidate pairs of parallel 7x7 boards by their shared full rows
// and columns. Counts are for two labelled heights, before the other
// five layers, symmetries, or any constraint on completing the boards.
#define main unused_planes_main
#include "planes.cpp"
#undef main
using N = long long;
N freq[15][128][128], total[15];
void collect(Mask m, Mask free) {
    int k = count_bits(m);
    if (k >= 11) {
        int a = 0, b = 0;
        for (int i = 0; i < 7; i++) {
            if (count_bits(row[i] & m) == 2) a |= 1 << i;
            if (count_bits(col[i] & m) == 2) b |= 1 << i;
        }
        freq[k][a][b]++;
        total[k]++;
    }
    while (k + count_bits(free) >= 11 && free) {
        int v = first_bit(free);
        free &= free - 1;
        Mask next = free;
        EACH(i,m) next &= ~line[v][i];
        collect(m | bit(v), next);
    }
}
int main() {
    setup();
    collect(0,all);
    for (int k=11;k<=14;k++) {
        if (k>11 && total[k]!=N(boards[k].size())) abort();
        printf("%d points: %lld boards\n",k,total[k]);
    }
    for (int k=11;k<=14;k++) for (int l=11;l<=k;l++) {
        N both=0;
        for (int a=0;a<128;a++) for (int b=0;b<128;b++) if(freq[k][a][b])
            for (int c=0;c<128;c++) if(count_bits(a&c)>=2)
                for (int d=0;d<128;d++) if(count_bits(b&d)>=2)
                    both+=freq[k][a][b]*freq[l][c][d];
        if(k>=12 && both!=total[k]*total[l]) abort();
        printf("%d+%d: %lld of %lld pairs\n",k,l,both,total[k]*total[l]);
    }
}
