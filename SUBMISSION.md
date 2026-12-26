# Submission — Erdős problem #981

Finite computational partial result for Erdős problem #981: for fixed ε>0,
f_ε(p) is the least m such that Σ_{n≤N}(n/p) < εN for all N ≥ m, and
Σ_{p<x} f_ε(p) ~ c_ε x/log x (proved by Elliott, 1969). This package does
**not** solve the problem (already solved) and claims no prize; it tabulates
exact finite values and empirical constants.

## Result

Exact f_{1/k}(p) for k=2,4,10 and every odd prime p < 100,000
(9,591 primes; results981.csv), with the convention f ≥ 1 (least positive m).

| x | Σ f_{1/2} | Σ f_{1/4} | Σ f_{1/10} | Σf_{1/2}/(x/log x) | Σf_{1/4}/(x/log x) | Σf_{1/10}/(x/log x) |
|---|---|---|---|---|---|---|
| 100 | 153 | 369 | 848 | 7.046 | 16.993 | 39.052 |
| 1,000 | 1,417 | 4,413 | 19,117 | 9.788 | 30.484 | 132.056 |
| 10,000 | 14,117 | 48,338 | 233,024 | 13.002 | 44.521 | 214.623 |
| 100,000 | 131,026 | 503,927 | 2,585,369 | 15.085 | 58.017 | 297.652 |

The ratios are still growing at x=10^5, so c_ε is approached slowly; no
value of c_ε is claimed. Largest values below 10^5: f_{1/2}=249 at
p=88,919; f_{1/4}=1,073 at p=95,471; f_{1/10}=4,259 at p=97,919.

Novelty: no table of f_ε(p) values was located in searches on 2026-12-25
(OEIS searched, no f_ε sequence located; no erdosproblemaday submission and
no December-2026 Zenodo/DataCite claim for #981 located in dated searches
that day — a dated search, not a priority proof). The problem is not
untouched: Elliott proved the asymptotic, Tang–Zhang (2025) treated the
first-passage variant, and a Palomar-registered Lean formalisation of both
variants appeared 23 December 2026 (declared, not used here).

## Method

S_N = Σ_{n≤N}(n/p) has period p in the sense S_{qp+r}=S_r (1≤r≤p), since a
full period sums to 0. For ε=1/k, N=qp+r violates S_N<N/k iff kS_r−r≥0 and
q≤(kS_r−r)/p; hence f_{1/k}(p)=1+max violation, or 1 if none. `solve981.c`
marks quadratic residues mod p, scans one period, and applies this formula
in exact integer arithmetic. Full run: `./solve981 100000`.

## Verification

`python3 verify.py` (stdlib) recomputes every p<5,000 via Euler's criterion
(pow) — a different Legendre implementation from residue marking — compares
with results981.csv, brute-force scans the defining property to N=300p for
p<200, recomputes the decade sums, and negative-controls the first-passage
variant (which differs, as it must). See ADVERSARIAL.md.

## Authorship and disclosure

- Submitted by: David Balsa <davidbp87@gmail.com>
- Consent to publish: yes.
- AI disclosure: this work was carried out with Muse (Meta) Spark 1.3.
  David Balsa authorized the work and did not personally check the mathematics.
- Peer review: none. This is an unrefereed computational partial result;
  it does not claim a complete solution of the problem or any prize.

Repository: https://github.com/davidbp87-droid/erdos-981-legendre-thresholds-1e5
