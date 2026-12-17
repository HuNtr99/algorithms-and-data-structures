CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: hash_search radix_sort radix_step

hash_search: hash_table/hash_table_search.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

radix_sort: radix_algo/radix_sort.cpp radix_algo/radix_core.h radix_algo/record.h
	$(CXX) $(CXXFLAGS) -o $@ $<

radix_step: radix_algo/radix_sort_step.cpp radix_algo/radix_core.h radix_algo/record.h
	$(CXX) $(CXXFLAGS) -o $@ $<

# Compares radix sort output with the system sort, and checks every key is found
test: all
	@for n in 1000 3000; do \
		./radix_sort data/dataset_$$n.csv > /dev/null && \
		tr -d '\r' < data/dataset_$$n.csv | sort -s -t, -k1,1n | cmp - radix_sorted_dataset_$$n.csv && \
		./hash_search data/dataset_$$n.csv > /dev/null && \
		echo "PASS  dataset_$$n.csv" || exit 1; \
	done

clean:
	rm -f hash_search radix_sort radix_step radix_sorted_*.csv *_radix_sorted_step_*.txt hash_table_search_dataset*.txt radix_sort_runtime_log.txt

.PHONY: all test clean
