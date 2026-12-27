# Готовый вопрос для MathOverflow

Публиковать по адресу <https://mathoverflow.net/questions/ask>.
Тег: `nt.number-theory`. Строка заголовка — первая строка ниже. Тело — всё остальное.
Формат: Markdown/LaTeX, как есть.

**Важно:** это вопрос-запрос ссылки (reference request), а не заявка на результат.
Такая постановка уместна и не выглядит как самореклама.

---

TITLE:

Density of the primes p with f(p)=p-1, where f(p) is the least k with k! ≡ -1 (mod p)

BODY:

For a prime $p$ let $f(p)$ be the least $k$ with $k! \equiv -1 \pmod p$; this exists by
Wilson's theorem, with $k=p-1$ at the latest. The primes with $f(p)=p-1$ are OEIS
[A154554](https://oeis.org/A154554): $2,3,5,13,17,31,37,41,53,73,\dots$ The two questions
(infinitely many such $p$; is $f(p)/p \to 0$ for almost all $p$) go back to Erdős, Hardy
and Subbarao, *Amer. Math. Monthly* 109 (2002), Problem G, and are recorded in Guy's
*Unsolved Problems in Number Theory*, A2, and as problem #1072 on erdosproblems.com.

Write $H(p) = \{m : 1 \le m \le p-2,\ m! \equiv -1 \pmod p\}$, so that $f(p)=p-1$ exactly
when $H(p)$ is empty. Two elementary facts constrain $H(p)$:

1. $m!\,(p-1-m)! \equiv (-1)^{m+1} \pmod p$ (Wilson's theorem). Hence, for odd $m$,
   $m! \equiv -1$ iff $(p-1-m)! \equiv -1$: hits at odd positions come in mirror pairs.
   Equivalently $(p-1-k)! \equiv -1 \iff k! \equiv (-1)^k$; this reflection identity is
   elementary and I do not claim it as new — it appears, for instance, in the working
   report at <https://erdosproblemaday.com/report/1072>, where it is used to show that
   either $f(p)=p-1$ or $p-f(p) \ge (1+o(1))\log p/\log\log p$.
2. $\big(\tfrac{p-1}{2}!\big)^2 \equiv (-1)^{(p+1)/2} \pmod p$. Hence for $p \equiv 3 \pmod 4$
   the midpoint is always $\pm 1$, i.e. a hit with probability $1/2$ rather than $1/p$;
   for $p \equiv 1 \pmod 4$ it is even and unconstrained.

Counting the free positions (about $p/2$ even ones, about $p/4$ odd pairs, plus the fixed
midpoint) gives a parameter-free prediction for the density of A154554 among the primes:

$$ \Pr[f(p)=p-1] = \begin{cases} e^{-3/4} = 0.47237\ldots, & p \equiv 1 \pmod 4,\\ \tfrac12 e^{-3/4} = 0.23618\ldots, & p \equiv 3 \pmod 4,\end{cases}
\qquad \text{total } \tfrac34 e^{-3/4} = 0.35427\ldots $$

whereas the naive count (each of the $p-2$ positions independently hitting with
probability $1/p$) gives $1/e = 0.36788\ldots$ A check over all $78\,497$ odd primes below
$10^6$ gives $0.3538$ overall and $0.4707$, $0.2373$ on the two classes, mean $|H(p)| =
1.2497$, and a fit of the full distribution of $|H(p)|$ with $\chi^2 = 7.23$ on 12 degrees
of freedom (both classes pooled over 13 bins); $1/e$ is excluded at $\approx 8.2$ standard deviations.

**My question:** is this density, or the split by $p \bmod 4$, in the literature? I have
not found it in OEIS A154554 (which records no asymptotics), in Hardy–Subbarao, in Guy's
A2, in Lai's paper on $P(n!+1)$ (*Bull. Austral. Math. Soc.* 113 (2026), 390–403), in
Klurman–Munsch (*Distribution of factorials modulo p*, JTNB 29 (2017), 169–177), or in the
working report cited above. Pointers to any source stating the constant
$\tfrac34 e^{-3/4}$ — or explaining why it is wrong — would be very welcome. The note with
the proofs, the figures and the C code is at https://github.com/nikitastaf1996/erdos1071note.

<sub>Everything above is a heuristic supported by a computation; the problem itself stays
open, and I am not claiming otherwise.</sub>
