CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: hash_search heap_sort heap_step dataset_gen radix_sort radix_step

hash_search: hash_table/hash_table_search.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

heap_sort: heap_algo/heap_sort.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

heap_step: heap_algo/heap_sort_step.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

dataset_gen: heap_algo/dataset_generator.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

radix_sort: radix_algo/radix_sort.cpp radix_algo/radix_core.h radix_algo/record.h
	$(CXX) $(CXXFLAGS) -o $@ $<

radix_step: radix_algo/radix_sort_step.cpp radix_algo/radix_core.h radix_algo/record.h
	$(CXX) $(CXXFLAGS) -o $@ $<

# Compares both sorts with the system sort, and checks every key is found
test: all
	@for n in 1000 3000; do \
		./radix_sort data/dataset_$$n.csv > /dev/null && \
		tr -d '\r' < data/dataset_$$n.csv | sort -s -t, -k1,1n | cmp - radix_sorted_dataset_$$n.csv && \
		./heap_sort data/dataset_$$n.csv > /dev/null && \
		tr '/' ',' < heap_sort_dataset_$$n.csv | cmp - radix_sorted_dataset_$$n.csv && \
		./hash_search data/dataset_$$n.csv > /dev/null && \
		echo "PASS  dataset_$$n.csv" || exit 1; \
	done

clean:
	rm -f hash_search heap_sort heap_step dataset_gen radix_sort radix_step radix_sorted_*.csv heap_sort_dataset_*.csv heap_sort_runningtime_*.txt *_heap_sorted_step_*.txt *_radix_sorted_step_*.txt hash_table_search_dataset*.txt radix_sort_runtime_log.txt

.PHONY: all test clean
