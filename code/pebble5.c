/* Erdős #1072 — модель без свободных параметров.
   чётные индексы: ~Pois(1/2).  нечётные зеркальные пары: пары ~Pois(1/4), попаданий 2 на пару.
   середина при p=3 mod 4: m! = +-1 всегда, попадание с вероятностью 1/2 (Bernoulli). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define KMAX 20
static double pois(double mu,int k){ double t=exp(-mu); for(int i=1;i<=k;i++) t*=mu/i; return t; }

int main(int argc,char**argv){
  unsigned long N = argc>1?strtoul(argv[1],0,10):1000000UL;
  unsigned char *comp = calloc(N+1,1);
  for(unsigned long i=2;i*i<=N;i++) if(!comp[i]) for(unsigned long j=i*i;j<=N;j+=i) comp[j]=1;
  static long long o1[KMAX+1], o3[KMAX+1];
  long long c1=0,c3=0, z1=0, z3=0, hsum=0;
  for(unsigned long p=3;p<=N;p+=2){
    if(comp[p]) continue;
    unsigned long long prod=1; long hits=0;
    for(unsigned long long k=1;k<=p-1;k++){
      prod = prod*k % p;
      if(prod==(unsigned long long)(p-1) && k<=p-2) hits++;
    }
    int b = hits>KMAX?KMAX:(int)hits; hsum+=hits;
    if((p&3)==1){ c1++; o1[b]++; if(!hits) z1++; } else { c3++; o3[b]++; if(!hits) z3++; }
  }
  long long C=c1+c3;
  printf("N = %lu | простых нечётных: %lld  (1 mod 4: %lld, 3 mod 4: %lld)\n\n", N, C, c1, c3);
  printf("P(f(p)=p-1):\n");
  printf("  все      %.4f   модель (3/4)e^{-3/4} = %.5f\n", (double)(z1+z3)/C, 0.75*exp(-0.75));
  printf("  p=1 mod4 %.4f   модель     e^{-3/4} = %.5f\n", (double)z1/c1, exp(-0.75));
  printf("  p=3 mod4 %.4f   модель (1/2)e^{-3/4} = %.5f\n", (double)z3/c3, 0.5*exp(-0.75));
  printf("  наивная эвристика 1/e = %.5f  -> отклонение %.1f сигма от данных\n",
    exp(-1.0), (exp(-1.0)-(double)(z1+z3)/C)/sqrt(exp(-1.0)*(1.0-exp(-1.0))/C));
  printf("\nсреднее попаданий: %.4f (модель 1.25)\n", (double)hsum/C);
  printf("\nполное распределение h:\n h    p=1mod4 набл%% / модел%%     p=3mod4 набл%% / модел%%\n");
  double chi=0; int df=0;
  for(int h=0;h<=8;h++){
    double m1=0,m3=0;
    for(int e=0;e<=h;e++) for(int q=0;q*2+e<=h;q++){
      double t=pois(0.5,e)*pois(0.25,q);
      if(e+2*q==h){ m1+=t; m3+=0.5*t; }
      if(e+2*q+1==h){ m3+=0.5*t; }
    }
    double a=100.0*o1[h]/c1, b=100*m1, c=100.0*o3[h]/c3, d=100*m3;
    printf("%2d   %6.2f / %6.2f            %6.2f / %6.2f\n", h,a,b,c,d);
    if(h<=6){
      double E1=m1*c1, E3=m3*c3;
      if(E1>10){ chi+=(o1[h]-E1)*(o1[h]-E1)/E1; df++; }
      if(E3>10){ chi+=(o3[h]-E3)*(o3[h]-E3)/E3; df++; }
    }
  }
  /* биннинг: 8 младших бинов в каждом классе отдельно, E>10, df = бинов-2.
     Объединённая оценка редактора OEIS (pooled, 13 бинов 0..11, >=12): 7.23 @ 12df.
     См. ERRATA_27.12.md. */
  printf("\nхи-квадрат %.2f, степеней свободы %d\n", chi, df-2);
  return 0;
}
