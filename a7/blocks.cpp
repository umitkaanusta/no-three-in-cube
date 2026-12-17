// Exact extension search. Standard input is a verified 7-cube witness in
// results/n7.txt format. The optional argument fixes a number of parity classes.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
using Word = uint64_t;
using Point = array<int, 3>;
constexpr int N = 343;
int color(Point p) { return (p[0] % 2) * 4 + (p[1] % 2) * 2 + p[2] % 2; }
int index3(Point p) { return 49 * p[0] + 7 * p[1] + p[2]; }
bool inside(Point p) {
    for (int x : p)
        if (x < 0 || x > 6)
            return false;
    return true;
}
Point plus_step(Point p, Point d, int k) {
    for (int i = 0; i < 3; i++)
        p[i] += k * d[i];
    return p;
}

struct Set {
    Word w[8] = {};
    void put(int i) { w[i / 64] |= Word(1) << (i % 64); }
    void remove(int i) { w[i / 64] &= ~(Word(1) << (i % 64)); }
    bool has(int i) const { return w[i / 64] >> (i % 64) & 1; }
    int first() const {
        for (int i = 0; i < 8; i++)
            if (w[i])
                return 64 * i + __builtin_ctzll(w[i]);
        return -1;
    }
    void exclude(const Set &other) {
        for (int i = 0; i < 8; i++)
            w[i] &= ~other.w[i];
    }
    void restrict_to(const Set &other) {
        for (int i = 0; i < 8; i++)
            w[i] &= other.w[i];
    }
};
struct Line {
    int c1, c2;
    Word a, b;
};
vector<Line> through[512];
Set conflicts[512];
Point pos[512];
int label[N];
Set universe;
vector<int> chosen;
uint64_t nodes;

void build_lines() {
    int counts[8] = {};
    for (int p = 0; p < N; p++) {
        Point v = {p / 49, p / 7 % 7, p % 7};
        int c = color(v);
        int id = 64 * c + counts[c]++;
        pos[id] = v;
        label[p] = id;
        universe.put(id);
    }
    for (int u = -3; u <= 3; u++)
        for (int v = -3; v <= 3; v++)
            for (int w = -3; w <= 3; w++) {
                Point d = {u, v, w};
                if (d <= Point{} || gcd(gcd(u, v), w) != 1)
                    continue;
                for (int p = 0; p < N; p++) {
                    Point start = pos[label[p]];
                    if (inside(plus_step(start, d, -1)) || !inside(plus_step(start, d, 2)))
                        continue;
                    Set line;
                    for (Point x = start; inside(x); x = plus_step(x, d, 1))
                        line.put(label[index3(x)]);
                    int a = color(start), b = color(plus_step(start, d, 1));
                    if (a == b)
                        abort();
                    for (Point x = start; inside(x); x = plus_step(x, d, 1))
                        through[label[index3(x)]].push_back({a, b, line.w[a], line.w[b]});
                }
            }
}

struct Change {
    Word *address, old;
};
vector<Change> undo;
void update(Word &word, Word more) {
    undo.push_back({&word, word});
    word |= more;
}
void add(int p, Set &available) {
    chosen.push_back(p);
    available.exclude(conflicts[p]);
    // Each remaining point on a line through p now conflicts with every
    // other point on it. A primitive step toggles a nonzero parity vector.
    for (auto l : through[p]) {
        for (int c : {l.c1, l.c2}) {
            Word row = available.w[c] & (c == l.c1 ? l.a : l.b);
            while (row) {
                int q = 64 * c + __builtin_ctzll(row);
                row &= row - 1;
                update(conflicts[q].w[l.c1], l.a);
                update(conflicts[q].w[l.c2], l.b);
            }
        }
    }
}
void restore(size_t marker) {
    while (undo.size() > marker) {
        auto change = undo.back();
        undo.pop_back();
        *change.address = change.old;
    }
}

// Greedily pack vertices into groups of pairwise incompatible choices.
// A legal extension takes at most one point from each such group.
bool search(Set available, int need) {
    nodes++;
    if (need <= 0)
        return true;
    int order[N], len = 0, groups = 0;
    Set left = available;
    while (left.first() >= 0) {
        groups++;
        Set same = left;
        for (int p = same.first(); p >= 0; p = same.first()) {
            left.remove(p);
            same.remove(p);
            same.restrict_to(conflicts[p]);
            // Every successful extension includes a member of these later groups.
            if (groups >= need)
                order[len++] = p;
        }
    }
    while (len) {
        int p = order[--len];
        available.remove(p);
        Set next = available;
        auto marker = undo.size();
        add(p, next);
        if (search(next, need - 1))
            return true;
        restore(marker);
        chosen.pop_back();
    }
    return false;
}

int main(int argc, char **argv) {
    if (argc > 2 ||
        (argc == 2 && (string(argv[1]).size() != 1 || argv[1][0] < '0' || argv[1][0] > '8'))) {
        cerr << "usage: blocks [0..8] < results/n7.txt\n";
        return 2;
    }
    int keep = argc == 2 ? argv[1][0] - '0' : 4;
    build_lines();
    int side;
    if (!(cin >> side) || side != 7)
        return 2;
    vector<int> witness;
    Point v;
    while (cin >> v[0] >> v[1] >> v[2]) {
        if (!inside(v))
            return 2;
        witness.push_back(label[index3(v)]);
    }
    if (witness.size() != 74)
        return 2;
    // Check the input, then exercise a positive search on the first 70 points.
    Set available = universe;
    for (int p : witness) {
        if (!available.has(p))
            return 2;
        available.remove(p);
        add(p, available);
    }
    restore(0);
    chosen.clear();
    available = universe;
    for (int i = 0; i < 70; i++) {
        available.remove(witness[i]);
        add(witness[i], available);
    }
    if (!search(available, 4))
        abort();
    restore(0);
    chosen.clear();
    int cases = 0;
    uint64_t total = 0;
    for (int mask = 0; mask < 256; mask++)
        if (__builtin_popcount(mask) == keep) {
            Set available = universe;
            for (int p : witness)
                if (mask & (1 << (p / 64))) {
                    if (!available.has(p))
                        return 2;
                    available.remove(p);
                    add(p, available);
                }
            nodes = 0;
            if (search(available, 75 - int(chosen.size()))) {
                cout << 7 << '\n';
                for (int p : chosen)
                    cout << pos[p][0] << " " << pos[p][1] << " " << pos[p][2] << '\n';
                return 1;
            }
            restore(0);
            chosen.clear();
            cases++;
            total += nodes;
            cerr << mask << " " << nodes << " nodes\n";
        }
    cerr << cases << " cases, " << total << " nodes, no extension\n";
}
