# Algorithms and Data Structures

C++ implementations and timing programs for heap sort, radix sort and hash table search. University group project for Algorithm Design and Analysis at Multimedia University, with four members.

I wrote the heap sort (`heap_sort.cpp` and `heap_sort_step.cpp`). My groupmates wrote the dataset generator, the radix sort and the hash table search.

## Contents

| Folder | Content |
| :--- | :--- |
| `heap_algo/` | Heap sort with a max-heap, a version that prints each step, and the dataset generator |
| `radix_algo/` | LSD radix sort for 10-digit keys, and a version that prints the rows after each pass |
| `hash_table/` | Hash table with separate chaining, and best, average and worst case search times |
| `data/` | Two sample datasets with 1,000 and 3,000 records |

## Complexity

`n` is the number of records, `d` the number of digits (10) and `k` the number of buckets (10).

| Algorithm | Best | Average | Worst | Extra space |
| :--- | :--- | :--- | :--- | :--- |
| Heap sort | O(n log n) | O(n log n) | O(n log n) | O(log n) |
| LSD radix sort | O(d(n + k)) | O(d(n + k)) | O(d(n + k)) | O(n + k) |
| Hash table search | O(1) | O(1) | O(n) | O(n) |

Heap sort needs O(log n) extra space because `heapify` is recursive.

The hash table has about 1.3 buckets per record, rounded up to a prime number.

## Build and run

You need `g++` with C++17, and `make`.

```bash
make

# Sort a dataset and show the running time
./heap_sort data/dataset_1000.csv
./radix_sort data/dataset_1000.csv

# Show each step for rows 1 to 7
./heap_step data/dataset_1000.csv 1 7
./radix_step data/dataset_1000.csv 1 7

# Measure search times
./hash_search data/dataset_1000.csv

# Make a new dataset with 50,000 records
./dataset_gen 50000

# Run the radix programs on every dataset in data/
./radix_algo/run_radix.sh
```

Each program also writes its result to a file in the current folder. `make clean` removes these files.

Your own dataset needs one `key,text` record per line. Radix sort needs keys of up to 10 digits.

## Test

```bash
make test
```

This compares the output of both sorts with the system `sort` command, and checks that the hash table finds every key.
