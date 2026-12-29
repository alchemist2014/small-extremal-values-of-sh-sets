// Backtracking search for S_4-sets of size 9 in Z_N (all C(9,4)=126 four-sums distinct).
// 0 fixed by translation. Bitsets 256-bit (N <= 200).
#include <bits/stdc++.h>
using namespace std;
int N; int LO=0, HI=0; int A1=0, A2=0; unsigned long long u2[4], u3[4], u4[4];
long long sols=0, nodes=0; int a[9]; long long cnt[10]={0};
static inline bool bit(unsigned long long *m,int s){return (m[s>>6]>>(s&63))&1ULL;}
static inline void setb(unsigned long long *m,int s){m[s>>6]|=1ULL<<(s&63);}
void rec(int k){
    if(k==9){++sols; if(sols==1){for(int i=0;i<9;i++) fprintf(stderr,"%d ",a[i]); fprintf(stderr,"\n");} return;}
    int start=(k==0)?1:a[k-1]+1;
    for(int x=start;x<((k==1)?HI:(N-(8-k)));++x){
        unsigned long long t2[4]={0},t3[4]={0},t4[4]={0}; bool ok=true;
        for(int i=0;i<k&&ok;++i){int s=(a[i]+x)%N; if(bit(u2,s)||bit(t2,s))ok=false; setb(t2,s);}
        for(int i=0;i<k&&ok;++i)for(int j=i+1;j<k&&ok;++j){int s=(a[i]+a[j]+x)%N; if(bit(u3,s)||bit(t3,s))ok=false; setb(t3,s);}
        for(int i=0;i<k&&ok;++i)for(int j=i+1;j<k&&ok;++j)for(int l=j+1;l<k&&ok;++l){int s=(a[i]+a[j]+a[l]+x)%N; if(bit(u4,s)||bit(t4,s))ok=false; setb(t4,s);}
        if(!ok)continue;
        for(int w=0;w<4;++w){u2[w]|=t2[w];u3[w]|=t3[w];u4[w]|=t4[w];}
        a[k]=x; ++nodes; cnt[k]++; if(nodes%20000000==0){fprintf(stderr,"nodes=%lld depths:",nodes); for(int i=0;i<9;i++) fprintf(stderr," %lld",cnt[i]); fprintf(stderr,"\n");} rec(k+1);
        for(int w=0;w<4;++w){u2[w]&=~t2[w];u3[w]&=~t3[w];u4[w]&=~t4[w];}
    }
}
int main(int argc,char**argv){ N=atoi(argv[1]); A1=atoi(argv[2]); A2=atoi(argv[3]); LO=A1; HI=A1+1; memset(u2,0,sizeof u2);memset(u3,0,sizeof u3);memset(u4,0,sizeof u4); a[0]=0; a[1]=A1; a[2]=A2;
  // seed the bitsets for the partial set {0,A1,A2}
  { int p1=A1%N, p2=A2%N, p3=(A1+A2)%N; setb(u2,p1); setb(u2,p2); setb(u2,p3);
    setb(u3,(A1+A2)%N); }
  rec(3);
  printf("%d %d %d %lld %lld\n",N,A1,A2,sols,nodes); }
