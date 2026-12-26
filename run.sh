#!/bin/sh
set -e
gcc -O2 -o solve981 solve981.c -lm
./solve981 20000 > /tmp/results981_small.csv
python3 verify.py
