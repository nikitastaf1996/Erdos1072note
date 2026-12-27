/* Erdős #1072 — проверка χ² при объединении классов (pooled), бины |H(p)| = 0..11 и >= 12.
   Написан 27.12.2026 по правкам редактора OEIS (Stefano Spezia): исходный прибор
   print'ил «хи-квадрат 8.75, степеней свободы 12» (8 младших бинов в каждом классе
   отдельно, сумма с фильтром E>10, df = бинов − 2). Редактор, объединив классы
   (13 бинов: 0..11 и >=12), получил 7.23 на 12 степенях свободы.
   Этот прибор пере-проверяет его число независимо. Модель и код подсчёта хитов
   те же, что в pebble5.c; изменены только: формула σ (была sqrt(p^2/N), правильно
   sqrt(p(1-p)/N)) и добавлен блок pooled-χ².
   Печатает также и per-class значение для сравнения. */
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
  printf("  наивная эвристика 1/e = %.5f  -> отклонение %.2f сигма от данных (биномиальная формула)\n",
    exp(-1.0), (exp(-1.0)-(double)(z1+z3)/C)/sqrt(exp(-1.0)*(1.0-exp(-1.0))/C));
  printf("\nсреднее попаданий: %.4f (модель 1.25)\n\n", (double)hsum/C);

  /* модель m1, m3 для каждого h, суммы для хвостов */
  double m1[KMAX+1], m3[KMAX+1];
  double s1=0, s3=0;
  for(int h=0;h<=KMAX;h++){
    double a=0,b=0;
    for(int e=0;e<=h;e++) for(int q=0;q*2+e<=h;q++){
      double t=pois(0.5,e)*pois(0.25,q);
      if(e+2*q==h){ a+=t; b+=0.5*t; }
      if(e+2*q+1==h){ b+=0.5*t; }
    }
    m1[h]=a; m3[h]=b; s1+=a; s3+=b;
  }

  /* per-class, как в исходном приборе (h<=6, E>10) */
  double chi=0; int df=0;
  for(int h=0;h<=6;h++){
    double E1=m1[h]*c1, E3=m3[h]*c3;
    if(E1>10){ chi+=(o1[h]-E1)*(o1[h]-E1)/E1; df++; }
    if(E3>10){ chi+=(o3[h]-E3)*(o3[h]-E3)/E3; df++; }
  }
  printf("per-class (8 младших бинов, E>10): хи-квадрат %.2f, степеней свободы %d\n", chi, df-2);

  /* pooled: бины 0..11 и >=12, классы объединены, закон без параметров -> df = 13-1 = 12 */
  double chiP=0;
  double s1_11=0, s3_11=0;
  for(int h=0;h<=11;h++){
    double E=m1[h]*c1 + m3[h]*c3;
    double O=(double)(o1[h]+o3[h]);
    chiP += (O-E)*(O-E)/E;
    s1_11+=m1[h]; s3_11+=m3[h];
  }
  double Etail=(1.0-s1_11)*c1 + (1.0-s3_11)*c3;
  double Otail=(double)(C - 0); /* посчитаем сумму наблюденных 0..11 */
  { long long acc=0; for(int h=0;h<=11;h++) acc+=o1[h]+o3[h]; Otail=(double)(C-acc); }
  chiP += (Otail-Etail)*(Otail-Etail)/Etail;
  printf("pooled  (13 бинов: 0..11, >=12; классы объединены): хи-квадрат %.2f, степеней свободы 12\n", chiP);
  printf("  (суммы модели по h<=11: s1=%.6f s3=%.6f; ожид. хвост Etail=%.1f, набл. Otail=%.0f)\n",
    s1_11, s3_11, Etail, Otail);
  return 0;
}
