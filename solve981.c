#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
// f_{1/k}(p): least m>=1 with S_N < N/k for all N>=m, S_N=sum_{n<=N}(n/p)
// Period p: S_{qp+r}=S_r (1<=r<=p). Violation iff k*S_r-r>=0 and q<=(k*S_r-r)/p.
// f = 1+max violation N, or 1 if none.
int main(int argc,char**argv){
 long X=argc>1?atol(argv[1]):200000;
 char *comp=calloc(X,1);
 for(long i=2;i*i<X;i++) if(!comp[i]) for(long j=i*i;j<X;j+=i) comp[j]=1;
 int ks[3]={2,4,10};
 long long sums[3]={0,0,0}; long cnt=0;
 double maxratio[3]={0,0,0}; long maxp[3]={0,0,0}; long maxf[3]={0,0,0};
 printf("p,f2,f4,f10\n");
 char *isres=malloc(X);
 for(long p=3;p<X;p+=2){
  if(comp[p]) continue;
  memset(isres,0,p);
  for(long i=1;i<=(p-1)/2;i++) isres[(i*i)%p]=1;
  long S=0; long last[3]={0,0,0};
  for(long r=1;r<=p;r++){
   if(r<p) S+= isres[r]?1:-1;
   for(int j=0;j<3;j++){
    long v=ks[j]*S-r;
    if(v>=0){ long N=(v/p)*p+r; if(N>last[j]) last[j]=N; }
   }
  }
  cnt++;
  printf("%ld,%ld,%ld,%ld\n",p,last[0]+1,last[1]+1,last[2]+1);
  for(int j=0;j<3;j++){ sums[j]+=last[j]+1; double rat=(last[j]+1)/(double)p;
   if(rat>maxratio[j]){maxratio[j]=rat;maxp[j]=p;maxf[j]=last[j]+1;} }
 }
 fprintf(stderr,"primes=%ld sums=%lld,%lld,%lld\n",cnt,sums[0],sums[1],sums[2]);
 for(int j=0;j<3;j++) fprintf(stderr,"k=%d sum=%lld sum/(X/logX)=%.6f maxf/p=%.6f at p=%ld f=%ld\n",
  ks[j],sums[j],sums[j]/(X/log((double)X)),maxratio[j],maxp[j],maxf[j]);
 return 0;
}
