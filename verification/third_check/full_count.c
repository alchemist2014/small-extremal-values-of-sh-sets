/* own complete count of S_4-sets of size 9: for each class of nonzero d under Aut(G), count sets containing {0,d};
   sum over d of count_d = 8 * #(sets containing 0); #sets = that * N/9. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include <time.h>
typedef unsigned char U8;
static int N,d[4],ad[150][150];
typedef struct{U8 u[5][150];U8 L[5][130];int n[5];}S;
static int put(S*s,const S*p,int x,int m){ /* add x to p */
 memcpy(s,p,sizeof *s);
 for(int r=4;r>=1;r--)for(int i=0;i<p->n[r-1];i++){int y=ad[p->L[r-1][i]][x];if(s->u[r][y])return 0;s->u[r][y]=1;s->L[r][s->n[r]++]=y;}
 return 1;}
static inline int can(const S*p,int x){const int*w=ad[x];for(int r=4;r>=1;r--){int b=0;for(int i=0;i<p->n[r-1];i++)b|=p->u[r][w[p->L[r-1][i]]];if(b)return 0;}return 1;}
static long rec(const S*p,int m,const U8*cd,int nc){ /* cd = elements still allowed with p, increasing */
 if(m==8)return nc;long c=0;S s;U8 q[150];
 for(int i=0;i+(9-m)<=nc;i++){put(&s,p,cd[i],m);int k=0;for(int j=i+1;j<nc;j++)if(can(&s,cd[j]))q[k++]=cd[j];if(k>=8-m)c+=rec(&s,m+1,q,k);}
 return c;}
int main(int c,char**v){N=1;for(int i=0;i<4;i++){d[i]=i+1<c?atoi(v[i+1]):1;N*=d[i];}
 for(int a=0;a<N;a++)for(int b=0;b<N;b++){int x=a,y=b,r=0,m=1;for(int i=0;i<4;i++){r+=((x%d[i]+y%d[i])%d[i])*m;m*=d[i];x/=d[i];y/=d[i];}ad[a][b]=r;}
 /* invariants of d under Aut for these groups: element order */
 int ord[150],size[150]={0},rep[150]={0};for(int a=1;a<N;a++){int o=1,z=a;while(z){z=ad[z][a];o++;}ord[a]=o;if(!size[o]++)rep[o]=a;}
 long tot=0;for(int o=2;o<=N&&o<150;o++)if(size[o]){int D=rep[o];S z;memset(&z,0,sizeof z);z.u[0][0]=1;z.L[0][0]=0;z.n[0]=1;S a,b;
  if(!put(&a,&z,0,0)||!put(&b,&a,D,1))continue;long cn=0;
U8 c0[150];int n0=0;for(int x=1;x<N;x++)if(x!=D&&can(&b,x))c0[n0++]=x;
  #pragma omp parallel for schedule(dynamic,1) reduction(+:cn)
  for(int ij=0;ij<n0*n0;ij++){int i=ij/n0,j=ij%n0;if(j<=i)continue;S s,t;U8 q[150];int k=0;put(&s,&b,c0[i],2);if(!can(&s,c0[j]))continue;put(&t,&s,c0[j],3);
   for(int l=j+1;l<n0;l++)if(can(&t,c0[l]))q[k++]=c0[l];cn+=rec(&t,4,q,k);}
  tot+=cn*size[o];printf("order %d: %d elements, sets with {0,%d}: %ld  (%.0fs)\n",o,size[o],D,cn,clock()/1e6);fflush(stdout);}
 printf("N=%d sets containing 0: %ld  ALL SETS: %ld\n",N,tot/8,tot/8*N/9);}
