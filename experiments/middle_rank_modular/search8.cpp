// Backtracking search for S_4-sets of size 8 in Z_N (all C(8,4)=70 four-sums distinct).
// Fix 0 in A by translation. Maintain bitsets of used 2-,3-,4-sums.
#include <bits/stdc++.h>
using namespace std;

int N; unsigned long long used2[2], used3[2], used4[2]; FILE* dumpf = nullptr;
long long nodes = 0, sols = 0;
int a[8];

static inline bool bit(unsigned long long *m, int s){ return (m[s>>6]>>(s&63))&1ULL; }
static inline void setb(unsigned long long *m, int s){ m[s>>6] |= 1ULL<<(s&63); }

void rec(int k) {            // a[0..k-1] chosen
    if (k == 8) { ++sols; if (dumpf) { for (int i=0;i<8;i++) fprintf(dumpf, "%d ", a[i]); fprintf(dumpf, "\n"); } return; }
    int start = (k==0) ? 1 : a[k-1]+1;
    for (int x = start; x < N - (7 - k); ++x) {
        // new pairs
        unsigned long long t2[2] = {0,0}, t3[2] = {0,0}, t4[2] = {0,0};
        bool ok = true;
        for (int i = 0; i < k && ok; ++i) { int s = (a[i]+x)%N; if (bit(used2,s) || bit(t2,s)) ok=false; setb(t2,s); }
        for (int i = 0; i < k && ok; ++i)
          for (int j = i+1; j < k && ok; ++j) {
            int s = (a[i]+a[j]+x)%N;
            if (bit(used3,s) || bit(t3,s)) ok=false;
            setb(t3,s);
          }
        for (int i = 0; i < k && ok; ++i)
          for (int j = i+1; j < k && ok; ++j)
            for (int l = j+1; l < k && ok; ++l) {
              int s = (a[i]+a[j]+a[l]+x)%N;
              if (bit(used4,s) || bit(t4,s)) ok=false;
              setb(t4,s);
            }
        if (!ok) continue;
        // commit
        for (int w=0; w<2; ++w){ used2[w]|=t2[w]; used3[w]|=t3[w]; used4[w]|=t4[w]; }
        a[k] = x; ++nodes;
        rec(k+1);
        for (int w=0; w<2; ++w){ used2[w]&=~t2[w]; used3[w]&=~t3[w]; used4[w]&=~t4[w]; }
    }
}

int main(int argc, char** argv) {
    N = atoi(argv[1]);
    memset(used2,0,sizeof used2); memset(used3,0,sizeof used3); memset(used4,0,sizeof used4);
    a[0] = 0; if (getenv("DUMP")) dumpf = fopen(getenv("DUMP"), "w");
    rec(1);
    printf("N=%d sols=%lld nodes=%lld\n", N, sols, nodes);
    return 0;
}
