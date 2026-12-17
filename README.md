# Algorithms and Data Structures

C++ implementations and timing programs for radix sort and hash table search. University group project for Algorithm Design and Analysis at Multimedia University, with four members.

The hash table search was written by a groupmate.

## Contents

| Folder | Content |
| :--- | :--- |
| `radix_algo/` | LSD radix sort for 10-digit keys, and a version that prints the rows after each pass |
| `hash_table/` | Hash table with separate chaining, and best, average and worst case search times |
| `data/` | Two sample datasets with 1,000 and 3,000 records |

## Complexity

`n` is the number of records, `d` the number of digits (10) and `k` the number of buckets (10).

| Algorithm | Best | Average | Worst | Extra space |
| :--- | :--- | :--- | :--- | :--- |
| LSD radix sort | O(d(n + k)) | O(d(n + k)) | O(d(n + k)) | O(n + k) |
| Hash table search | O(1) | O(1) | O(n) | O(n) |

The hash table has about 1.3 buckets per record, rounded up to a prime number.

## Build and run

You need `g++` with C++17, and `make`.

```bash
make

# Sort a dataset and show the running time
./radix_sort data/dataset_1000.csv

# Show rows 1 to 7 after each pass
./radix_step data/dataset_1000.csv 1 7

# Measure search times
./hash_search data/dataset_1000.csv

# Run the radix programs on every dataset in data/
./radix_algo/run_radix.sh
```

Each program also writes its result to a file in the current folder. `make clean` removes these files.

Your own dataset needs one `key,text` record per line. Radix sort needs keys of up to 10 digits.

## Test

```bash
make test
```

This compares the radix sort output with the system `sort` command, and checks that the hash table finds every key.
