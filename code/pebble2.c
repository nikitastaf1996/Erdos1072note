/* Проверка структуры множества попаданий H_p = {m <= p-2 : m! = -1 mod p}.
   Гипотеза (из тождества m!(p-1-m)! = (-1)^{m+1}): при нечётном m попадание
   обязано иметь зеркального партнёра p-1-m. Проверяем на всех p до N. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc,char**argv){
  unsigned long N = argc>1?strtoul(argv[1],0,10):200000UL;
  unsigned char *comp = calloc(N+1,1);
  for(unsigned long i=2;i*i<=N;i++) if(!comp[i]) for(unsigned long j=i*i;j<=N;j+=i) comp[j]=1;

  long long cnt=0, mirror_bad=0, mirror_checked=0;
  long long odd_hits=0, even_hits=0;
  long long h_parity[2]={0,0};
  long long ex_printed=0;
  for(unsigned long p=2;p<=N;p++){
    if(comp[p]) continue;
    unsigned long long prod=1;
    static int *hit; if(!hit) hit=malloc(sizeof(int)*(N+2));
    long hits=0;
    for(unsigned long long k=1;k<=p-1;k++){
      prod = prod*k % p;
      if(prod==(unsigned long long)(p-1) && k<=p-2){ hit[hits++]=(int)k; }
    }
    cnt++;
    long ho=0,he=0;
    for(long i=0;i<hits;i++){ if(hit[i]&1) ho++; else he++; }
    odd_hits+=ho; even_hits+=he;
    h_parity[hits&1]++;
    /* зеркальная проверка: для каждого нечётного m в H_p должен быть p-1-m в H_p */
    for(long i=0;i<hits;i++){
      if(hit[i]&1){
        unsigned long long mir = p-1-(unsigned long long)hit[i];
        int found=0;
        for(long j=0;j<hits;j++) if((unsigned long long)hit[j]==mir){found=1;break;}
        mirror_checked++; if(!found) mirror_bad++;
      }
    }
    if(hits>=7 && ex_printed<6 && p>1000){
      printf("p=%lu hits=%ld :", p, hits);
      for(long i=0;i<hits;i++) printf(" %d", hit[i]);
      printf("\n"); ex_printed++;
    }
  }
  printf("\nпростых до %lu: %lld\n", N, cnt);
  printf("проверено нечётных попаданий: %lld, без зеркального партнёра: %lld\n", mirror_checked, mirror_bad);
  printf("всего попаданий: нечётных %lld, чётных %lld (отношение %.3f)\n",
         odd_hits, even_hits, (double)odd_hits/even_hits);
  printf("среднее попаданий на p: %.4f ; нечётных %.4f ; чётных %.4f\n",
         1.0*(odd_hits+even_hits)/cnt, 1.0*odd_hits/cnt, 1.0*even_hits/cnt);
  printf("доля p с чётным числом попаданий: %.4f\n", 1.0*h_parity[0]/cnt);
  return 0;
}
