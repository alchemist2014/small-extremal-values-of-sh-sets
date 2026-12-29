// Backtracking search for S_4-sets of size 8 in an arbitrary finite abelian group
// given by invariant factors. 0 is fixed by translation.
// Usage: search8_ab g1 g2 ...
#include <bits/stdc++.h>
using namespace std;

int N, d;
vector<int> mods;
vector<array<int,8>> coords;
vector<vector<int>> addt;
unsigned __int128 used2, used3, used4;
long long sols = 0, nodes = 0;
int a[8];

static inline bool bit(unsigned __int128 m, int s){ return (m >> s) & 1; }

void rec(int k) {
    if (k == 8) { ++sols; return; }
    int start = (k==0) ? 1 : a[k-1]+1;
    for (int x = start; x < N - (7 - k); ++x) {
        unsigned __int128 t2=0, t3=0, t4=0;
        bool ok = true;
        for (int i = 0; i < k && ok; ++i) { int s = addt[a[i]][x]; if (bit(used2,s)||bit(t2,s)) ok=false; t2 |= (unsigned __int128)1 << s; }
        for (int i = 0; i < k && ok; ++i)
          for (int j = i+1; j < k && ok; ++j) {
            int s = addt[addt[a[i]][a[j]]][x];
            if (bit(used3,s)||bit(t3,s)) ok=false; t3 |= (unsigned __int128)1 << s;
          }
        for (int i = 0; i < k && ok; ++i)
          for (int j = i+1; j < k && ok; ++j)
            for (int l = j+1; l < k && ok; ++l) {
              int s = addt[addt[addt[a[i]][a[j]]][a[l]]][x];
              if (bit(used4,s)||bit(t4,s)) ok=false; t4 |= (unsigned __int128)1 << s;
            }
        if (!ok) continue;
        used2 |= t2; used3 |= t3; used4 |= t4;
        a[k] = x; ++nodes;
        rec(k+1);
        used2 &= ~t2; used3 &= ~t3; used4 &= ~t4;
    }
}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) mods.push_back(atoi(argv[i]));
    d = mods.size(); N = 1; for (int m : mods) N *= m;
    coords.resize(N);
    for (int x = 0; x < N; ++x) { int y = x; coords[x].fill(0); for (int j = 0; j < d; ++j) { coords[x][j] = y % mods[j]; y /= mods[j]; } }
    addt.assign(N, vector<int>(N));
    for (int x = 0; x < N; ++x) for (int y = 0; y < N; ++y) {
        int r = 0, mult = 1;
        for (int j = 0; j < d; ++j) { r += ((coords[x][j] + coords[y][j]) % mods[j]) * mult; mult *= mods[j]; }
        addt[x][y] = r;
    }
    a[0] = 0;
    rec(1);
    printf("group");
    for (int m : mods) printf(" %d", m);
    printf(" order %d sols_with_0=%lld nodes=%lld\n", N, sols, nodes);
    return 0;
}
