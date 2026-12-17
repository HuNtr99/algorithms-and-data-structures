#!/usr/bin/env bash
# Runs the step trace and the timed sort on each dataset.
# Usage: radix_algo/run_radix.sh [dataset.csv ...]   (default: data/*.csv)
set -euo pipefail
cd "$(dirname "$0")/.."
make radix_sort radix_step

if [ $# -eq 0 ]; then
    set -- data/*.csv
fi

for f in "$@"; do
    echo "=============================="
    echo "Processing $f"
    ./radix_step "$f" 1 7
    ./radix_sort "$f"
done
