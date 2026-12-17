#define main unused_planes_main
#include "planes.cpp"
#undef main
double w[50][50][50], best = -1e20;
Mask opt;
long long leaves;
void dfs(Mask s, Mask free, double score) {
    leaves++;
    if (score > best) {
        best = score;
        opt = s;
    }
    while (free) {
        int v = first_bit(free);
        free &= free - 1;
        double f = score + w[v][49][49];
        Mask avail = free;
        EACH(i, s) {
            avail &= ~line[i][v];
            f += w[i][v][49];
            EACH(j, s & (bit(i) - 1)) f += w[j][i][v];
        }
        dfs(s | bit(v), avail, f);
    }
}
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    setup();
    FILE *f = fopen(argv[1], "rb");
    if (!f || fread(w, sizeof(w), 1, f) != 1)
        return 2;
    fclose(f);
    dfs(0, all, w[49][49][49]);
    printf("%lld boards max %.12g board %llx\n", leaves, best, opt);
}
