# Changelog

## v2.1 — 27 December 2026 (late): same-day OEIS editor review, accepted

Stefano Spezia reviewed the A154554 draft the same day and required three changes;
all are applied. Full list: see ERRATA.md.

- The 10.7-sigma rejection of `1/e` came from a formula bug in `pebble5.c`
  (`sqrt(p^2/N)` instead of `sqrt(p(1-p)/N)`). Correct figure: ≈ 8.2 sigma (binomial).
- `χ² = 8.75` was binning-dependent (eight smallest bins per class, expected > 10,
  two class normalisations, 12 df). With the two classes pooled and 13 bins
  (`|H(p)| = 0..11` and `>= 12`): `χ² = 7.23` on 12 df. The pooled value is quoted
  everywhere; the per-class value is kept only as the instrument's historical output.
- New OEIS comments require a `From _Name_, date: (Start) … (End)` signature block.
- The comment heading `Reason:` is now `Heuristic:` — the argument assumes an
  independence-style behaviour of the free residues; it does not prove it.
- Raw instrument outputs are kept as historical snapshots with a correction banner,
  not rewritten.
- A154554 is in `editing` at the time of writing; nothing is submitted.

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
- the full distribution of `|H(p)|` and its χ² fit at 10^6 (7.23 pooled / 8.75 per-class, 12 df);
- the refutation of the naive constant `1/e = 0.36788` at ≈ 8.2σ.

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

### 27.12.2026, v3 (pushed after the OEIS editor review, same day)
- `code/pebble5.c` now carries the 27.12 sigma fix (`sqrt(p(1-p)/N)`); the public v2 carried the bug that printed the "10.7 sigma" figure.
- `code/pebble5_pooled.c` added — an independent re-implementation that reproduces the editor's pooled chi^2 = 7.23 on 12 df and ~= 8.2 sigma.
- Compiled PDFs are deliberately excluded: the last ones print the pre-fix figures; the .tex sources are the canonical text.
- `data/raw_1e6.txt` is kept as an unedited historical instrument dump (it carries a correction banner at the top).
- Status note: the OEIS draft edit based on this text was reverted to the published version by the editors on 2026-12-27; the density conjecture remains unproven. Everything here states that plainly.
