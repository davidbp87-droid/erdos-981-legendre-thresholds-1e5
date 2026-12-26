#!/usr/bin/env python3
"""Independent verification for #981 (stdlib only).
Recomputes f_{1/k}(p) via Euler's criterion (pow) + period formula for
p<5000 and compares with results981.csv; brute-force scan of the defining
property for p<200; negative controls."""
import csv, math, sys
rows=list(csv.DictReader(open('results981.csv')))
data={int(r['p']):(int(r['f2']),int(r['f4']),int(r['f10'])) for r in rows}
def leg(n,p):
    r=pow(n,(p-1)//2,p); return 0 if r==0 else (1 if r==1 else -1)
def f_form(p,k):
    S=0; last=0
    for r in range(1,p+1):
        S+=leg(r,p)
        v=k*S-r
        if v>=0: last=max(last,(v//p)*p+r)
    return last+1
def f_brute(p,k):
    S=0; last=0
    for N in range(1,300*p+1):
        S+=leg(N,p)
        if k*S>=N: last=N
    return last+1
def primes(X):
    comp=[False]*X
    for i in range(2,int(X**.5)+1):
        if not comp[i]:
            for j in range(i*i,X,i): comp[j]=True
    return [i for i in range(3,X,2) if not comp[i]]
for p in primes(5000):
    assert data[p]==tuple(f_form(p,k) for k in (2,4,10)), p
for p in primes(200):
    for k in (2,4,10):
        assert f_form(p,k)==f_brute(p,k), (p,k)
# decade sums recomputed from CSV
for X in (100,1000,10000,100000):
    s=[sum(v[j] for p,v in data.items() if p<X) for j in range(3)]
    print(X, s, [round(v/(X/math.log(X)),4) for v in s])
# negative controls: first-passage variant must differ somewhere;
# tampering with a value must be detected by the recomputation above.
def f_first(p,k):
    S=0
    for N in range(1,100*p+1):
        S+=leg(N,p)
        if k*S<N: return N
    return None
assert any(f_first(p,2)!=f_form(p,2) for p in primes(200))
assert data[7][0]==5 and f_form(7,2)==5
print("PASS")
