// Exhaustive pricing over every legal 7x7 board, returning many columns.
// Boards are grouped by their contents in the first two rows; the best
// `keep` boards of each group are reported, so a batch stays diverse.
#define main unused_planes_main
#include "planes.cpp"
#undef main
#include <queue>
namespace {
using Item = pair<double, Mask>;
struct Search {
    const double *w;
    size_t keep;
    vector<Item> heap;
    long long leaves = 0;
    double at(int i, int j, int k) const { return w[(i * 50 + j) * 50 + k]; }
    double gain(Mask s, int v) const {
        double f = at(v, 49, 49);
        EACH(i, s) {
            f += at(i, v, 49);
            EACH(j, s & (bit(i) - 1)) f += at(j, i, v);
        }
        return f;
    }
    void record(Mask s, double score) {
        leaves++;
        auto cmp = greater<Item>();
        if (heap.size() < keep) {
            heap.push_back({score, s});
            push_heap(heap.begin(), heap.end(), cmp);
        } else if (score > heap[0].first) {
            pop_heap(heap.begin(), heap.end(), cmp);
            heap.back() = {score, s};
            push_heap(heap.begin(), heap.end(), cmp);
        }
    }
    void dfs(Mask s, Mask free, double score) {
        record(s, score);
        while (free) {
            int v = first_bit(free);
            free &= free - 1;
            Mask avail = free;
            EACH(i, s) avail &= ~line[i][v];
            dfs(s | bit(v), avail, score + gain(s, v));
        }
    }
};
} // namespace
extern "C" long long price(const double *w, int keep, int threads, Mask *boards_out,
                           double *scores, long long *leaves) {
    static bool ready = false;
    if (!ready) {
        for (int i = 0; i < 49; i++)
            for (int j = 0; j < 49; j++)
                if (i != j)
                    for (int k = 0; k < 49; k++)
                        if ((i / 7 - k / 7) * (j % 7 - k % 7) == (i % 7 - k % 7) * (j / 7 - k / 7))
                            line[i][j] |= bit(k);
        ready = true;
    }
    vector<Mask> prefix;
    for (Mask s = 0; s < bit(14); s++)
        if (count_bits(s & 127) <= 2 && count_bits(s >> 7) <= 2)
            prefix.push_back(s);
    vector<vector<Item>> found(prefix.size());
    atomic<size_t> next{0};
    atomic<long long> total{0};
    vector<thread> pool;
    for (int t = 0; t < threads; t++)
        pool.emplace_back([&] {
            for (size_t k; (k = next++) < prefix.size();) {
                Search q{w, (size_t)keep, {}};
                Mask s = 0, free = all & ~(bit(14) - 1);
                double score = w[(49 * 50 + 49) * 50 + 49];
                EACH(v, prefix[k]) {
                    score += q.gain(s, v);
                    EACH(i, s) free &= ~line[i][v];
                    s |= bit(v);
                }
                q.dfs(s, free, score);
                total += q.leaves;
                found[k] = q.heap;
            }
        });
    for (auto &t : pool) t.join();
    long long n = 0;
    for (auto &v : found)
        for (auto &[score, s] : v) {
            scores[n] = score;
            boards_out[n++] = s;
        }
    *leaves = total;
    return n;
}
