// Independent enumeration for the middle-rank modular subset-sum problem.
// n=7, m=3: count 7-subsets S of Z_N whose 35 triple sums are all distinct mod N.
#include <bits/stdc++.h>
using namespace std;

int N;
long long total = 0, valid = 0;
vector<array<int,7>> validSets;

static inline void test(const int *a) {
    ++total;
    unsigned long long mask = 0;
    for (int i = 0; i < 5; ++i)
      for (int j = i+1; j < 6; ++j)
        for (int k = j+1; k < 7; ++k) {
            int s = (a[i] + a[j] + a[k]) % N;
            unsigned long long b = 1ULL << s;
            if (mask & b) return;
            mask |= b;
        }
    ++valid;
    array<int,7> arr; for (int i=0;i<7;i++) arr[i]=a[i];
    validSets.push_back(arr);
}

int main(int argc, char** argv) {
    N = atoi(argv[1]);
    const char* out = argc > 2 ? argv[2] : nullptr;
    int a[7];
    for (a[0]=0; a[0]<N-6; ++a[0])
     for (a[1]=a[0]+1; a[1]<N-5; ++a[1])
      for (a[2]=a[1]+1; a[2]<N-4; ++a[2])
       for (a[3]=a[2]+1; a[3]<N-3; ++a[3])
        for (a[4]=a[3]+1; a[4]<N-2; ++a[4])
         for (a[5]=a[4]+1; a[5]<N-1; ++a[5])
          for (a[6]=a[5]+1; a[6]<N; ++a[6])
              test(a);
    int bestMax = N+1; array<int,7> best{};
    for (auto &s : validSets) {
        int mx = 0; for (int x : s) mx = max(mx, x==0 ? N : x);
        if (mx < bestMax) { bestMax = mx; best = s; }
    }
    printf("N=%d total=%lld valid=%lld minLargestCoin=%d witness:", N, total, valid, bestMax);
    for (int x : best) printf(" %d", x);
    printf("\n");
    if (out) {
        FILE* f = fopen(out, "w");
        for (auto &s : validSets) fprintf(f, "%d %d %d %d %d %d %d\n", s[0],s[1],s[2],s[3],s[4],s[5],s[6]);
        fclose(f);
    }
    return 0;
}
