/* own check: all S_h-sets of size k containing 0 in Z_a x Z_b x Z_c x Z_d x Z_e; no symmetry beyond translation.
   prune on r-sum collisions, r<=h, for disjoint r-subsets (sound when k>=h+r). prints count of sets containing 0 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,k,h,add[200][200];static long cnt;
static void rec(int m,int last,unsigned char sm[6][200],int*A){
 if(m==k){cnt++;return;}
 for(int x=last+1;x<=N-(k-m);x++){unsigned char t[6][200];memcpy(t,sm,sizeof t);int ok=1;
  for(int r=h;r>=1&&ok;r--)for(int s=0;s<N;s++)if(sm[r-1][s]){int y=add[s][x];if(t[r][y]){ok=0;break;}t[r][y]=1;}
  if(ok){A[m]=x;rec(m+1,x,t,A);}}}
int main(int c,char**v){k=atoi(v[1]);h=atoi(v[2]);int d[5]={1,1,1,1,1};N=1;for(int i=3;i<c;i++){d[i-3]=atoi(v[i]);N*=d[i-3];}
 for(int a=0;a<N;a++)for(int b=0;b<N;b++){int x=a,y=b,r=0,m=1;for(int i=0;i<5;i++){r+=((x%d[i]+y%d[i])%d[i])*m;m*=d[i];x/=d[i];y/=d[i];}add[a][b]=r;}
 unsigned char s[6][200]={0};s[0][0]=1;s[1][0]=1;int A[12]={0};rec(1,0,s,A);
 printf("k=%d h=%d N=%d [",k,h,N);for(int i=3;i<c;i++)printf("%s ",v[i]);printf("] sets containing 0: %ld  all sets: %ld\n",cnt,cnt*N/k);}
