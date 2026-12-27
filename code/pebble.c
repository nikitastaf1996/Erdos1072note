/* Erdős #1072: f(p) = min{k : k! = -1 mod p}. A154554 = {p : f(p) = p-1}.
   Полный проход по всем простым до N: все попадания, а не только первое. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char**argv){
  unsigned long N = argc>1 ? strtoul(argv[1],0,10) : 1000000UL;
  unsigned char *comp = calloc(N+1,1);
  for(unsigned long i=2;i*i<=N;i++) if(!comp[i]) for(unsigned long j=i*i;j<=N;j+=i) comp[j]=1;

  long long cnt=0, inA=0, sumh=0, maxh=0; unsigned long maxhp=0;
  long long hist[24]; for(int i=0;i<24;i++) hist[i]=0;
  double sumfrac[8]; long long dcnt[8], dinA[8];
  for(int i=0;i<8;i++){ sumfrac[i]=0; dcnt[i]=0; dinA[i]=0; }
  double sumf=0, sumfrac_non=0; long long cnt_non=0;
  unsigned long ub[9]={2,10,100,1000,10000,100000,1000000,10000000,100000000UL};

  for(unsigned long p=2;p<=N;p++){
    if(comp[p]) continue;
    unsigned long long prod=1; long hits=0, first=0;
    for(unsigned long long k=1;k<=p-1;k++){
      prod = prod*k % p;
      if(prod == (unsigned long long)(p-1)){ hits++; if(!first) first=(long)k; }
    }
    long h = hits-1;                       /* без вынужденного попадания при k=p-1 */
    cnt++; sumh+=h; sumf+=first;
    int b = h<23?(int)h:23; hist[b]++;
    if(h>maxh){ maxh=h; maxhp=p; }
    int bin=0; while(bin<8 && p>=ub[bin+1]) bin++;
    dcnt[bin]++; sumfrac[bin]+=(double)first/p;
    if(first==(long)p-1) { inA++; dinA[bin]++; }
    else { cnt_non++; sumfrac_non+=(double)first/p; }

    if((cnt % 20000)==0){ fprintf(stderr,"\r%lld primes, last p=%lu", cnt, p); fflush(stderr);}
  }
  fprintf(stderr,"\n");

  printf("N = %lu | простых: %lld\n", N, cnt);
  printf("A154554: %lld  -> %.3f %%  (1/e = %.3f %%)\n", inA, 100.0*inA/cnt, 100.0/M_E);
  double sd = sqrt((1.0/M_E)*(1-1.0/M_E)/cnt);
  printf("стат.ошибка: %.3f %%  -> отклонение %.2f сигма\n", 100*sd, (1.0*inA/cnt - 1/M_E)/sd);
  printf("среднее число попаданий на p (без k=p-1): %.4f  (эвристика: 1)\n", 1.0*sumh/cnt);
  printf("максимум попаданий: %ld при p=%lu\n", maxh, maxhp);
  printf("среднее f(p)/p (все p): %.4f   (эвристика 0.368)\n", sumf/cnt);
  printf("среднее f(p)/p (только p вне A154554): %.4f   (эвристика 0.582)\n", sumfrac_non/cnt_non);
  printf("\nраспределение числа попаданий: наблюдаемое / пуассон(1)\n");
  for(int k=0;k<=6;k++){
    double exp_ = cnt * pow(M_E,-1) / exp(lgamma(k+1));
    printf("  h=%d : %7lld  %6.2f%%   |  %8.1f  %6.2f%%\n", k, hist[k], 100.0*hist[k]/cnt, exp_, 100.0*exp_/cnt);
  }
  printf("\nпо декадам (p в интервале):\n");
  for(int i=0;i<7;i++){
    if(!dcnt[i]) continue;
    printf("  [%9lu,%9lu): %6lld простых, A154554 %6.2f %%, среднее f/p %.3f\n",
           (unsigned long)ub[i],(unsigned long)ub[i+1], dcnt[i], 100.0*dinA[i]/dcnt[i], sumfrac[i]/dcnt[i]);
  }
  return 0;
}
