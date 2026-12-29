// Check S_3-sets of size 7 in an arbitrary finite abelian group given by invariant factors.
// Usage: enum_ab g1 g2 ... (group = Z_g1 x Z_g2 x ...)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    vector<int> mods;
    for (int i = 1; i < argc; ++i) mods.push_back(atoi(argv[i]));
    int d = mods.size();
    int N = 1; for (int m : mods) N *= m;
    // index -> coordinates
    vector<array<int,8>> coords(N);
    for (int x = 0; x < N; ++x) {
        int y = x; coords[x].fill(0);
        for (int j = 0; j < d; ++j) { coords[x][j] = y % mods[j]; y /= mods[j]; }
    }
    auto add = [&](int a, int b) {
        int r = 0, mult = 1;
        for (int j = 0; j < d; ++j) { r += ((coords[a][j] + coords[b][j]) % mods[j]) * mult; mult *= mods[j]; }
        return r;
    };
    int a[7]; long long valid = 0, total = 0;
    for (a[0]=0; a[0]<N-6; ++a[0])
     for (a[1]=a[0]+1; a[1]<N-5; ++a[1])
      for (a[2]=a[1]+1; a[2]<N-4; ++a[2])
       for (a[3]=a[2]+1; a[3]<N-3; ++a[3])
        for (a[4]=a[3]+1; a[4]<N-2; ++a[4])
         for (a[5]=a[4]+1; a[5]<N-1; ++a[5])
          for (a[6]=a[5]+1; a[6]<N; ++a[6]) {
            ++total;
            set<int> sums;
            for (int i=0;i<5;i++) for (int j=i+1;j<6;j++) for (int k=j+1;k<7;k++)
                sums.insert(add(add(a[i],a[j]),a[k]));
            if ((int)sums.size()==35) ++valid;
          }
    printf("group order %d [", N);
    for (int m : mods) printf(" %d", m);
    printf(" ] total=%lld valid=%lld\n", total, valid);
    return 0;
}
