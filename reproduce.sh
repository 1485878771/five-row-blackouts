#!/bin/sh
set -eu
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
sha256sum -c SHA256SUMS
mkdir -p fresh
cd fresh
g++ -std=c++17 -O3 ../grid.cpp -o grid
g++ -std=c++17 -O3 ../brute.cpp -o brute
./brute
./grid
for i in 3 5 9 17 6 10; do cmp "p$i.txt" "../p$i.txt"; done
cp ../root.txt .
python3 ../verify.py
cmp terms.txt ../terms.txt
echo "All exact checks passed."
