/*
 * Simulated annealing for "no three in line", on a problem already reduced by symmetry.
 *
 *   usage: ls PROBLEM SECONDS SEED TEMPERATURE
 *
 * An "orbit" is a point together with its mirror images or rotations; we choose whole orbits.
 * Each grid line may hold at most 2 chosen points. The current choice always obeys this rule:
 * a move adds one orbit and removes whichever orbits block it.
 *
 * PROBLEM file (written by run.py):
 *   number of orbits, number of lines
 *   the size of each orbit
 *   for each line: how many orbits meet it, then pairs (orbit, points of that orbit on the line)
 *
 * Output: first line "best size, seconds to reach it, iterations"; second line the chosen orbits.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PER_LINE 2
#define NUM_BUCKETS 4        /* 0, 1, 2, and "3 or more" blocking lines */
#define NO_BUCKET (-1)
#define REHEAT_SECONDS 20.0
#define CLOCK_INTERVAL 4096  /* iterations between looks at the clock; a power of two */

/* One meeting of an orbit and a line. `id` is the index of the other party. */
typedef struct {
    int id;
    int points;
} Incidence;

/* ---- the problem (fixed) ---- */
static int num_orbits, num_lines;
static int *orbit_size;
static int *orbit_degree;           /* number of lines meeting each orbit */
static int *line_degree;            /* number of orbits meeting each line */
static Incidence **lines_of_orbit;
static Incidence **orbits_on_line;

/* ---- the current choice ---- */
static int *chosen;                 /* 1 if the orbit is in the current set */
static int *line_count;             /* chosen points on each line */
static int *blocking_lines;         /* lines that would overflow if the orbit were added */

/* Orbits not chosen, grouped by how many lines block them, so we can draw an easy one fast. */
static int *bucket[NUM_BUCKETS];
static int bucket_size[NUM_BUCKETS];
static int *bucket_of;              /* which bucket an orbit is in, or NO_BUCKET */
static int *bucket_position;        /* where it sits in that bucket */

/* ---- random numbers (xorshift64*) ---- */
static uint64_t rng_state;

static inline uint64_t random_bits(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return rng_state * 2685821657736338717ULL;
}

/* Uniform integer in 0 .. n-1. */
static inline int random_below(int n) {
    return (int)((random_bits() >> 32) * (uint64_t)n >> 32);
}

/* Uniform real in [0, 1). */
static inline double random_unit(void) {
    return (random_bits() >> 11) * 0x1p-53;
}

/* ---- helpers ---- */
static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

static void *new_array(int count, size_t item_size) {
    void *p = calloc((size_t)count + 1, item_size);
    if (!p) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    return p;
}

static int read_int(FILE *f) {
    int x;
    if (fscanf(f, "%d", &x) != 1) {
        fprintf(stderr, "bad problem file\n");
        exit(1);
    }
    return x;
}

static void read_problem(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        perror(path);
        exit(1);
    }
    num_orbits = read_int(f);
    num_lines = read_int(f);

    orbit_size = new_array(num_orbits, sizeof(int));
    orbit_degree = new_array(num_orbits, sizeof(int));
    lines_of_orbit = new_array(num_orbits, sizeof(Incidence *));
    line_degree = new_array(num_lines, sizeof(int));
    orbits_on_line = new_array(num_lines, sizeof(Incidence *));

    for (int o = 0; o < num_orbits; o++) orbit_size[o] = read_int(f);
    for (int l = 0; l < num_lines; l++) {
        line_degree[l] = read_int(f);
        orbits_on_line[l] = new_array(line_degree[l], sizeof(Incidence));
        for (int i = 0; i < line_degree[l]; i++) {
            int o = read_int(f);
            int points = read_int(f);
            orbits_on_line[l][i] = (Incidence){o, points};
            orbit_degree[o]++;
        }
    }
    fclose(f);

    /* The same incidences, indexed the other way round. */
    for (int o = 0; o < num_orbits; o++) {
        lines_of_orbit[o] = new_array(orbit_degree[o], sizeof(Incidence));
        orbit_degree[o] = 0;
    }
    for (int l = 0; l < num_lines; l++)
        for (int i = 0; i < line_degree[l]; i++) {
            Incidence e = orbits_on_line[l][i];
            lines_of_orbit[e.id][orbit_degree[e.id]++] = (Incidence){l, e.points};
        }
}

/* ---- buckets ---- */
static void bucket_remove(int orbit) {
    int b = bucket_of[orbit];
    if (b == NO_BUCKET) return;
    /* Fill the gap with the last member. */
    int last = bucket[b][--bucket_size[b]];
    bucket[b][bucket_position[orbit]] = last;
    bucket_position[last] = bucket_position[orbit];
    bucket_of[orbit] = NO_BUCKET;
}

/* Put an orbit in the bucket that matches its present state. */
static void bucket_update(int orbit) {
    int b = NO_BUCKET;
    if (!chosen[orbit])
        b = blocking_lines[orbit] < NUM_BUCKETS ? blocking_lines[orbit] : NUM_BUCKETS - 1;
    if (b == bucket_of[orbit]) return;
    bucket_remove(orbit);
    if (b != NO_BUCKET) {
        bucket_position[orbit] = bucket_size[b];
        bucket[b][bucket_size[b]++] = orbit;
        bucket_of[orbit] = b;
    }
}

static void init_state(void) {
    chosen = new_array(num_orbits, sizeof(int));
    line_count = new_array(num_lines, sizeof(int));
    blocking_lines = new_array(num_orbits, sizeof(int));
    bucket_of = new_array(num_orbits, sizeof(int));
    bucket_position = new_array(num_orbits, sizeof(int));
    for (int b = 0; b < NUM_BUCKETS; b++) bucket[b] = new_array(num_orbits, sizeof(int));
    for (int o = 0; o < num_orbits; o++) {
        bucket_of[o] = NO_BUCKET;
        bucket_update(o);
    }
}

/* ---- moves ---- */

/* Add an orbit (sign = +1) or remove it (sign = -1), and update everything that depends on it. */
static void toggle(int orbit, int sign) {
    chosen[orbit] = sign > 0;
    for (int i = 0; i < orbit_degree[orbit]; i++) {
        Incidence e = lines_of_orbit[orbit][i];
        int before = line_count[e.id];
        int after = before + sign * e.points;
        line_count[e.id] = after;
        for (int j = 0; j < line_degree[e.id]; j++) {
            Incidence other = orbits_on_line[e.id][j];
            int change = (after + other.points > MAX_PER_LINE) - (before + other.points > MAX_PER_LINE);
            if (change) {
                blocking_lines[other.id] += change;
                bucket_update(other.id);
            }
        }
    }
    bucket_update(orbit);
}

static int contains(const int *list, int length, int x) {
    for (int i = 0; i < length; i++)
        if (list[i] == x) return 1;
    return 0;
}

/* A random chosen orbit on `line` that is not in `removed` yet. */
static Incidence random_blocker(int line, const int *removed, int num_removed) {
    int start = random_below(line_degree[line]);
    for (int step = 0;; step++) {
        Incidence e = orbits_on_line[line][(start + step) % line_degree[line]];
        if (chosen[e.id] && !contains(removed, num_removed, e.id)) return e;
    }
}

/* List in `removed` the orbits that must go before `orbit` can be added. Returns how many. */
static int find_removals(int orbit, int *removed) {
    int num_removed = 0;
    for (int i = 0; i < orbit_degree[orbit]; i++) {
        int line = lines_of_orbit[orbit][i].id;
        int count = line_count[line] + lines_of_orbit[orbit][i].points;
        if (count <= MAX_PER_LINE) continue;
        /* Orbits already marked for removal may have freed this line. */
        for (int j = 0; j < line_degree[line]; j++)
            if (contains(removed, num_removed, orbits_on_line[line][j].id))
                count -= orbits_on_line[line][j].points;
        while (count > MAX_PER_LINE) {
            Incidence blocker = random_blocker(line, removed, num_removed);
            removed[num_removed++] = blocker.id;
            count -= blocker.points;
        }
    }
    return num_removed;
}

/* Prefer orbits that fit freely; otherwise mostly those blocked by a single line. */
static int pick_bucket(void) {
    if (bucket_size[0]) return 0;
    double r = random_unit();
    return r < 0.85 ? 1 : r < 0.98 ? 2 : 3;
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "usage: %s PROBLEM SECONDS SEED TEMPERATURE\n", argv[0]);
        return 1;
    }
    double time_limit = atof(argv[2]);
    rng_state = strtoull(argv[3], NULL, 10) * 0x9E3779B97F4A7C15ULL + 1;
    double base_temperature = atof(argv[4]);

    read_problem(argv[1]);
    init_state();

    int *best = new_array(num_orbits, sizeof(int));
    int *removed = new_array(num_orbits, sizeof(int));
    int size = 0, best_size = 0;
    double start = now(), best_time = 0, temperature = base_temperature;
    uint64_t iteration = 0;

    for (;; iteration++) {
        if (iteration % CLOCK_INTERVAL == 0) {
            double elapsed = now() - start;
            if (elapsed > time_limit) break;
            /* Cool from 1.6 to 0.4 times the base temperature, then reheat. */
            double phase = fmod(elapsed, REHEAT_SECONDS) / REHEAT_SECONDS;
            temperature = base_temperature * (1.6 - 1.2 * phase);
        }

        int b = pick_bucket();
        if (!bucket_size[b]) continue;
        int orbit = bucket[b][random_below(bucket_size[b])];

        int num_removed = find_removals(orbit, removed);
        int gain = orbit_size[orbit];
        for (int i = 0; i < num_removed; i++) gain -= orbit_size[removed[i]];

        /* Always take a gain or a tie; take a loss with probability exp(gain / temperature). */
        if (gain < 0 && random_unit() >= exp(gain / temperature)) continue;

        for (int i = 0; i < num_removed; i++) toggle(removed[i], -1);
        toggle(orbit, +1);
        size += gain;

        if (size > best_size) {
            best_size = size;
            best_time = now() - start;
            memcpy(best, chosen, num_orbits * sizeof(int));
        }
    }

    printf("%d %.1f %llu\n", best_size, best_time, (unsigned long long)iteration);
    for (int o = 0; o < num_orbits; o++)
        if (best[o]) printf("%d ", o);
    puts("");
    return 0;
}
