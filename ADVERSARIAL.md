# Adversarial self-audit (no independent reviewer available; same agent)

- Period formula: S_{qp+r}=S_r for 1≤r≤p because each full block of p
  consecutive integers contains each residue mod p once and Σ(n/p)=0 over a
  period. r=p gives S_p=0, included in the scan (r=p term added as 0 in C:
  `if(r<p)` guard; in verify.py leg(p,p)=0). Violation condition is strict:
  S_N ≥ N/k ⇔ kS_r−r ≥ qp, i.e. q ≤ (kS_r−r)/p with integer floor — equality
  counts as violation, correctly, since the requirement is S_N < N/k.
- f convention: least positive m. If no violation, f=1 (not 0). Declared in
  README; changing convention would alter sums by at most π(x).
- Residue marking: squares i² mod p for i=1..(p−1)/2 give all nonzero
  quadratic residues exactly once. Cross-checked against Euler's criterion
  for all p<5,000 (verify.py) and against brute-force scan of the defining
  property to N=300p for p<200 (violations beyond 300p would require
  kS_r−r≥300p, impossible since |S_r|≤p and k≤10, so 300p is exhaustive
  for the brute check at these k).
- Prime list: sieve in C; verify.py's independent sieve agrees on p<5,000
  keys present in the CSV. p=2 excluded (Legendre symbol mod 2 degenerate;
  Elliott's sum is over odd primes in this formulation — declared).
- Negative control: first-passage variant differs from f on p<200, so the
  code is not accidentally computing Tang–Zhang's f'.
- Claim scope: exact table only; empirical ratios still growing, no c_ε
  value claimed. Novelty only as dated searches stated in README.
