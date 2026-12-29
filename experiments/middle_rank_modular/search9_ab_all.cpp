// Backtracking search for S_4-sets of size 9 in Z_N (all C(9,4)=126 four-sums distinct).
// 0 fixed by translation. Bitsets 256-bit (N <= 200).
#include <bits/stdc++.h>
using namespace std;
int N; int LO=0, HI=0; int A1=0, A2=0; unsigned long long u2[4], u3[4], u4[4]; int d; vector<int> mods; vector<array<int,8>> coords; vector<vector<int>> addt;
long long sols=0, nodes=0; int a[9]; long long cnt[10]={0};
static inline bool bit(unsigned long long *m,int s){return (m[s>>6]>>(s&63))&1ULL;}
static inline void setb(unsigned long long *m,int s){m[s>>6]|=1ULL<<(s&63);}
void rec(int k){
    if(k==9){++sols; for(int i=0;i<9;i++) printf("%d ",a[i]); printf("\n"); return;}
    int start=(k==0)?1:a[k-1]+1;
    for(int x=start;x<((k==1)?HI:(N-(8-k)));++x){
        unsigned long long t2[4]={0},t3[4]={0},t4[4]={0}; bool ok=true;
        for(int i=0;i<k&&ok;++i){int s=addt[a[i]][x]; if(bit(u2,s)||bit(t2,s))ok=false; setb(t2,s);}
        for(int i=0;i<k&&ok;++i)for(int j=i+1;j<k&&ok;++j){int s=addt[addt[a[i]][a[j]]][x]; if(bit(u3,s)||bit(t3,s))ok=false; setb(t3,s);}
        for(int i=0;i<k&&ok;++i)for(int j=i+1;j<k&&ok;++j)for(int l=j+1;l<k&&ok;++l){int s=addt[addt[addt[a[i]][a[j]]][a[l]]][x]; if(bit(u4,s)||bit(t4,s))ok=false; setb(t4,s);}
        if(!ok)continue;
        for(int w=0;w<4;++w){u2[w]|=t2[w];u3[w]|=t3[w];u4[w]|=t4[w];}
        a[k]=x; ++nodes; cnt[k]++; if(nodes%20000000==0){fprintf(stderr,"nodes=%lld depths:",nodes); for(int i=0;i<9;i++) fprintf(stderr," %lld",cnt[i]); fprintf(stderr,"\n");} rec(k+1);
        for(int w=0;w<4;++w){u2[w]&=~t2[w];u3[w]&=~t3[w];u4[w]&=~t4[w];}
    }
}
int main(int argc,char**argv){ for(int i=1;i<argc-2;i++) mods.push_back(atoi(argv[i])); A1=atoi(argv[argc-2]); A2=atoi(argv[argc-1]); d=mods.size(); N=1; for(int m:mods) N*=m; coords.resize(N); for(int x=0;x<N;x++){int y=x; coords[x].fill(0); for(int j=0;j<d;j++){coords[x][j]=y%mods[j]; y/=mods[j];}} addt.assign(N, vector<int>(N)); for(int x=0;x<N;x++) for(int y=0;y<N;y++){int r=0,mul=1; for(int j=0;j<d;j++){r+=((coords[x][j]+coords[y][j])%mods[j])*mul; mul*=mods[j];} addt[x][y]=r;} memset(u2,0,sizeof u2);memset(u3,0,sizeof u3);memset(u4,0,sizeof u4); a[0]=0; a[1]=A1; a[2]=A2;
  // seed the bitsets for the partial set {0,A1,A2}
  { int p1=addt[0][A1], p2=addt[0][A2], p3=addt[A1][A2]; setb(u2,p1); setb(u2,p2); setb(u2,p3);
    setb(u3,addt[A1][A2]); }
  rec(3);
  fprintf(stderr,"%d %d %lld %lld\n",A1,A2,sols,nodes); }
