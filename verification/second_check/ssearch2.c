/*
 * ssearch2.c -- independent second search for S_h-sets in finite abelian groups.
 *
 * Written from the definition only (no code shared with the first search):
 *   A k-subset A of an abelian group G is an S_h-set if the C(k,h) sums of
 *   h distinct elements of A are pairwise distinct.
 *
 * Group representation: Z_{d_0} x ... x Z_{d_{r-1}}, elements encoded by
 * mixed-radix index.  Abelian groups of a given order N are generated from
 * the partitions of the prime exponents of N (classification theorem).
 *
 * Search: translation invariance lets us fix 0 in A; remaining elements are
 * chosen in increasing index order.  A partial set is pruned as soon as two
 * distinct r-subsets (r <= h) have equal sum.  Such a collision is sound
 * pruning for all cases here: if r < h then k - r >= h, so both r-subsets can
 * be extended by the same h - r further elements of the final set, giving two
 * distinct h-subsets with equal sum.  (Collisions at r > h reduce, by
 * complementation inside the partial set, to collisions at m - r <= h.)
 *
 * Usage:
 *   ./ssearch2 k h N count|exists
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define MAXN 200
#define MAXD 10
#define MAXH 5
#define MAXK 12

static int K, H, N, D;
static int mods[MAXD];
static int mult[MAXD];
static int addt[MAXN * MAXN];
static unsigned char seen[MAXH][MAXN];
static int chosen[MAXK];
static int cyclic_group;
static unsigned char is_orbit_rep[MAXN];
static long long solutions;
static int stop_first;
static int only_cyclic = 0;
static int list_only = 0;
static int target_group = -1;
static int group_counter = 0;
static int enforce[MAXH];
static int genmap[256][MAXN];
static int ngen;
static int pair_stamp[MAXN * MAXN];
static int pair_queue[MAXN * MAXN];
static int pair_cur;
static int elem2_group;
static clock_t t_start;
static long long nodes;

static int cur_sums[MAXH][MAXN];
static int cnt[MAXH];
static int new_sums[MAXK][MAXH][MAXN];
static int new_cnt[MAXK][MAXH];

static int add_element(int m, int x) {
    new_cnt[m][1] = 1;
    new_sums[m][1][0] = x;
    if (enforce[1] && seen[1][x]) return 0;
    for (int r = 2; r <= H; r++) {
        int c = 0;
        const int *src = cur_sums[r - 1];
        int sc = cnt[r - 1];
        for (int i = 0; i < sc; i++) {
            int s = addt[src[i] * N + x];
            if (enforce[r] && seen[r][s]) return 0;
            new_sums[m][r][c++] = s;
        }
        new_cnt[m][r] = c;
    }
    for (int r = 1; r <= H; r++) {
        int c = new_cnt[m][r];
        for (int i = 0; i < c; i++) {
            int s = new_sums[m][r][i];
            if (enforce[r]) seen[r][s] = 1;
            if (r < H) cur_sums[r][cnt[r]++] = s;
        }
    }
    chosen[m] = x;
    return 1;
}

static void remove_element(int m, int x) {
    (void)x;
    for (int r = 1; r <= H; r++) {
        int c = new_cnt[m][r];
        for (int i = 0; i < c; i++) {
            int s = new_sums[m][r][i];
            if (enforce[r]) seen[r][s] = 0;
        }
        if (r < H) cnt[r] -= c;
    }
}

static int stab_orbit_min_ok(int x1, int x) {
    pair_cur++;
    int stamp = pair_cur;
    int qh = 0, qt = 0;
    int start = x1 * N + x;
    pair_queue[qt++] = start;
    pair_stamp[start] = stamp;
    int mn = x;
    while (qh < qt) {
        int st = pair_queue[qh++];
        int a = st / N, b = st % N;
        for (int g = 0; g < ngen; g++) {
            int na = genmap[g][a], nb = genmap[g][b];
            int idx = na * N + nb;
            if (pair_stamp[idx] != stamp) {
                pair_stamp[idx] = stamp;
                pair_queue[qt++] = idx;
                if (na == x1 && nb < mn) mn = nb;
            }
        }
    }
    return mn == x;
}

static int progress = 0;
static int maxdepth = 0;
static void dfs(int m, int start) {
    nodes++;
    if (m > maxdepth) maxdepth = m;
    if (progress && (nodes & 0x3FFFFF) == 0) {
        fprintf(stderr, "progress nodes=%lld depth=%d time=%.1f\n", nodes, maxdepth, (double)(clock()-t_start)/CLOCKS_PER_SEC);
    }
    if (stop_first && solutions > 0) return;
    if (m == K) {
        solutions++;
        return;
    }
    int max_x = N - (K - m);
    if (m == 1 && elem2_group && !getenv("NORESTRICT")) {
        /* Elementary abelian 2-group: any two distinct nonzero vectors are
           linearly independent over F2, and GL(r,2) acts transitively on
           ordered independent pairs.  So we may fix 0, e1, e2 (indices
           0,1,2 in the mixed-radix encoding). */
        if (add_element(1, 1)) {
            if (add_element(2, 2)) {
                dfs(3, 3);
                remove_element(2, 2);
            }
            remove_element(1, 1);
        }
        return;
    }
    if (m == 1 && !getenv("NORESTRICT")) {
        /* Symmetry reduction: least-index element of its H-orbit. */
        for (int x = 1; x <= max_x; x++) {
            if (!is_orbit_rep[x]) continue;
            if (add_element(m, x)) {
                dfs(m + 1, x + 1);
                remove_element(m, x);
                if (stop_first && solutions > 0) return;
            }
        }
        return;
    }
    if (m == 2 && !getenv("NORESTRICT")) {
        for (int x = start; x <= max_x; x++) {
            if (!stab_orbit_min_ok(chosen[1], x)) continue;
            if (add_element(m, x)) {
                dfs(m + 1, x + 1);
                remove_element(m, x);
                if (stop_first && solutions > 0) return;
            }
        }
        return;
    }
    for (int x = start; x <= max_x; x++) {
        if (add_element(m, x)) {
            dfs(m + 1, x + 1);
            remove_element(m, x);
            if (stop_first && solutions > 0) return;
        }
    }
}

static void print_group(void) {
    for (int i = 0; i < D; i++) {
        if (i) printf("x");
        printf("Z%d", mods[i]);
    }
}

static int primes[16], exps[16], nprimes;

static void factor(int n) {
    nprimes = 0;
    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; e++; }
            primes[nprimes] = p; exps[nprimes] = e; nprimes++;
        }
    }
    if (n > 1) { primes[nprimes] = n; exps[nprimes] = 1; nprimes++; }
}

static int parts[16];
static void gen_partitions(int e, int maxpart, int len, int pi,
                           int (*cb)(int*, int, int)) {
    if (e == 0) { cb(parts, len, pi); return; }
    for (int p = (maxpart < e ? maxpart : e); p >= 1; p--) {
        parts[len] = p;
        gen_partitions(e - p, p, len + 1, pi, cb);
    }
}

#define MAXCHOICES 32
static int choices[16][MAXCHOICES][MAXD];
static int choicelen[16][MAXCHOICES];
static int nchoices[16];

static int collect_partition(int *pp, int len, int pi) {
    int idx = nchoices[pi]++;
    choicelen[pi][idx] = len;
    for (int i = 0; i < len; i++) {
        int m = 1;
        for (int j = 0; j < pp[i]; j++) m *= primes[pi];
        choices[pi][idx][i] = m;
    }
    return 0;
}

static void run_current_group(void) {
    for (int i = 0; i < D; i++)
        for (int j = i + 1; j < D; j++)
            if (mods[j] < mods[i]) { int t = mods[i]; mods[i] = mods[j]; mods[j] = t; }

    static int coord[MAXN][MAXD];
    int mm = 1;
    for (int j = D - 1; j >= 0; j--) { mult[j] = mm; mm *= mods[j]; }
    if (mm != N) { fprintf(stderr, "order mismatch\n"); exit(1); }
    for (int a = 0; a < N; a++) {
        int t = a;
        for (int j = D - 1; j >= 0; j--) { coord[a][j] = t % mods[j]; t /= mods[j]; }
    }
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++) {
            int v = 0;
            for (int j = 0; j < D; j++)
                v += ((coord[a][j] + coord[b][j]) % mods[j]) * mult[j];
            addt[a * N + b] = v;
        }
    /* Compute H-orbits on nonzero elements, where H <= Aut(G) is generated
       by coordinate-wise unit scalings and swaps of equal cyclic factors.
       Restricting the smallest nonzero element of A to the least-index
       member of its H-orbit is sound: the lexicographically least image of
       A under H has this property. */
    cyclic_group = 1;
    for (int i = 0; i < D; i++)
        for (int j = i + 1; j < D; j++) {
            int a = mods[i], b = mods[j];
            while (b) { int t = a % b; a = b; b = t; }
            if (a != 1) cyclic_group = 0;
        }
    elem2_group = (D >= 2);
    for (int j = 0; j < D; j++) if (mods[j] != 2) elem2_group = 0;
    ngen = 0;
    for (int j = 0; j < D; j++) {
        for (int u = 2; u < mods[j]; u++) {
            int a = u, b = mods[j];
            while (b) { int t = a % b; a = b; b = t; }
            if (a != 1) continue;
            for (int y = 0; y < N; y++) {
                int cj = coord[y][j];
                int nc = (cj * u) % mods[j];
                genmap[ngen][y] = y + (nc - cj) * mult[j];
            }
            ngen++;
        }
    }
    for (int j = 0; j + 1 < D; j++) {
        if (mods[j] != mods[j + 1]) continue;
        for (int y = 0; y < N; y++) {
            int c0 = coord[y][j], c1 = coord[y][j + 1];
            genmap[ngen][y] = y + (c1 - c0) * mult[j] + (c0 - c1) * mult[j + 1];
        }
        ngen++;
    }
    /* Transvections on the elementary abelian 2-part: add coordinate i to
       coordinate j (i != j), both of modulus 2.  Together with swaps these
       generate GL(r,2) acting on the Z2^r direct factor. */
    for (int i = 0; i < D; i++) {
        if (mods[i] != 2) continue;
        for (int j = 0; j < D; j++) {
            if (j == i || mods[j] != 2) continue;
            for (int y = 0; y < N; y++) {
                int cj = coord[y][j], ci = coord[y][i];
                int ncj = (cj + ci) & 1;
                genmap[ngen][y] = y + (ncj - cj) * mult[j];
            }
            ngen++;
        }
    }
    memset(pair_stamp, 0, sizeof(pair_stamp));
    pair_cur = 0;
    memset(is_orbit_rep, 0, sizeof(is_orbit_rep));
    {
        static int stamp[MAXN];
        static int queue[MAXN];
        memset(stamp, 0, sizeof(stamp));
        int cur_stamp = 0;
        /* generator application: scalar units per coordinate, swaps */
        for (int x0 = 1; x0 < N; x0++) {
            cur_stamp++;
            int qh = 0, qt = 0, mn = x0;
            queue[qt++] = x0;
            stamp[x0] = cur_stamp;
            while (qh < qt) {
                int cur = queue[qh++];
                /* unit scalings */
                for (int j = 0; j < D; j++) {
                    int cj = coord[cur][j];
                    for (int u = 1; u < mods[j]; u++) {
                        int a = u, b = mods[j];
                        while (b) { int t = a % b; a = b; b = t; }
                        if (a != 1) continue;
                        int nc = (cj * u) % mods[j];
                        int y = cur + (nc - cj) * mult[j];
                        if (stamp[y] != cur_stamp) {
                            stamp[y] = cur_stamp;
                            queue[qt++] = y;
                            if (y < mn) mn = y;
                        }
                    }
                }
                /* swaps of equal adjacent factors */
                for (int j = 0; j + 1 < D; j++) {
                    if (mods[j] != mods[j + 1]) continue;
                    int c0 = coord[cur][j], c1 = coord[cur][j + 1];
                    int y = cur + (c1 - c0) * mult[j] + (c0 - c1) * mult[j + 1];
                    if (stamp[y] != cur_stamp) {
                        stamp[y] = cur_stamp;
                        queue[qt++] = y;
                        if (y < mn) mn = y;
                    }
                }
            }
            if (mn == x0) is_orbit_rep[x0] = 1;
        }
    }
    for (int r = 1; r <= H; r++) enforce[r] = (r == H) || (K - r >= H);
    memset(seen, 0, sizeof(seen));
    memset(cnt, 0, sizeof(cnt));
    seen[1][0] = 1;
    cur_sums[1][0] = 0;
    cnt[1] = 1;
    chosen[0] = 0;
    solutions = 0;
    nodes = 0;
    maxdepth = 0;
    t_start = clock();
    dfs(1, 1);
    double secs = (double)(clock() - t_start) / CLOCKS_PER_SEC;

    printf("%d | ", N);
    print_group();
    printf(" | k=%d h=%d | %s | %lld | %.3f | nodes=%lld\n", K, H,
           stop_first ? "exists" : "count", solutions, secs, nodes);
    fflush(stdout);
}

static void enumerate_groups_and_run(int idx, int curd) {
    if (idx == nprimes) {
        D = curd;
        if (only_cyclic) {
            int isc = 1;
            for (int i = 0; i < D; i++)
                for (int j = i + 1; j < D; j++) {
                    int a = mods[i], b = mods[j];
                    while (b) { int t = a % b; a = b; b = t; }
                    if (a != 1) isc = 0;
                }
            if (!isc) return;
        }
        if (list_only) {
            for (int i = 0; i < D; i++) { if (i) printf("x"); printf("Z%d", mods[i]); }
            printf("\n");
            group_counter++;
            return;
        }
        if (target_group >= 0 && group_counter != target_group) { group_counter++; return; }
        group_counter++;
        run_current_group();
        return;
    }
    for (int c = 0; c < nchoices[idx]; c++) {
        int len = choicelen[idx][c];
        for (int i = 0; i < len; i++) mods[curd + i] = choices[idx][c][i];
        enumerate_groups_and_run(idx + 1, curd + len);
    }
}

int main(int argc, char **argv) {
    if (argc < 5) {
        fprintf(stderr, "usage: %s k h N count|exists\n", argv[0]);
        return 1;
    }
    K = atoi(argv[1]); H = atoi(argv[2]); N = atoi(argv[3]);
    stop_first = (strcmp(argv[4], "exists") == 0);
    for (int ai = 5; ai < argc; ai++) {
        if (strcmp(argv[ai], "cyclic") == 0) only_cyclic = 1;
        else if (strcmp(argv[ai], "list") == 0) list_only = 1;
        else target_group = atoi(argv[ai]);
    }
    progress = getenv("PROGRESS") != NULL;
    if (K < H || H < 1 || K > MAXK || H > MAXH || N > MAXN) return 1;

    factor(N);
    for (int i = 0; i < nprimes; i++) {
        nchoices[i] = 0;
        gen_partitions(exps[i], exps[i], 0, i, collect_partition);
    }
    enumerate_groups_and_run(0, 0);
    return 0;
}
