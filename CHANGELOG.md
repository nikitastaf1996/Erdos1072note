# Changelog

## v2 — 27 December 2026

Differences from v1, the version first uploaded to GitHub. **Please replace the v1 files
with these.**

### 1. Added: relation to the literature (Section 1 of the note, and README)

The problem is due to Erdős, Hardy and Subbarao, *Amer. Math. Monthly* 109 (2002),
Problem G, p. 557, and is recorded as problem A2 in Guy's *Unsolved Problems in Number
Theory*.

### 2. Corrected: the mirror identity is NOT new

v1 said "I have not found the identity or the constant anywhere". That was wrong for the
identity, and the wording has been fixed everywhere (note, README, OEIS text).

The reflection identity, in the equivalent form

  `(p-1-k)! ≡ -1 (mod p) ⟺ k! ≡ (-1)^k (mod p),  0 ≤ k ≤ p-2`

is stated **with proof** in the public working report on this problem at
<https://erdosproblemaday.com/report/1072>, where it is used to derive the endpoint gap
`f(p) = p-1` or `p - f(p) ≥ (1+o(1)) log p / log log p`, and the criterion
`f(p) = p-1 ⟺ k! ≢ (-1)^k for 1 ≤ k ≤ p-2`. It should be treated as known.

Related literature now cited: L. Lai, *On the largest prime divisor of n!+1*,
Bull. Austral. Math. Soc. 113 (2026), 390–403 (arXiv:2103.14894);
O. Klurman and M. Munsch, *Distribution of factorials modulo p*, JTNB 29 (2017), 169–177.

### 3. Unchanged: what is actually new here

As far as the search goes, none of the following appears in those sources:

- the parity split of the free positions (p/2 even, p/4 odd pairs, one fixed midpoint);
- the resulting constant `(3/4)e^(-3/4) = 0.35427…`;
- the split by `p mod 4` (`e^(-3/4)` vs half of it);
- the full distribution of `|H(p)|` and its χ² = 8.75 / 12 df fit at 10^6;
- the refutation of the naive constant `1/e = 0.36788` at 10.7σ.

### 4. Added: both questions of the problem get the same count

The statement asks two things: infnitely many `p` with `f(p) = p-1`, and whether
`f(p)/p → 0` for almost all `p`. Under the model the first is *yes* (density 0.354) and the
second is *no* (for ~35% of primes `f(p)/p = 1 - O(1/p)`). Neither is proved.

### 5. Housekeeping

- `outreach/` added: a MathOverflow reference-request question, an e-mail to the OEIS
  editors, an e-mail to erdosproblems.
- The erdosproblems forum is closed to new comments ("The ability to post new comments has
  been suspended", shown on every thread), so the e-mail route is the one that exists.
- OEIS paste lines now carry the `%C` prefix and note that the identity is not new.
