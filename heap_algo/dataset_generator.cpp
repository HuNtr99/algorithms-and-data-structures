// *********************************************************
// Program: dataset_generator.cpp
// Writes a dataset of the given size, with unique 10-digit keys.
// University group project, CCP6214 Algorithm Design and Analysis.
// *********************************************************

#include <cstdlib>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_set>
#include <random>
#include <string>

using namespace std;

const unsigned long long MIN_RANGE = 1000000000ULL;
const unsigned long long MAX_RANGE = 9999999999ULL;

string random_string(int length = 5) {
   static const char letters[] = "abcdefghijklmnopqrstuvwxyz";
   string str(length, 0);
   for (int i = 0; i < length; ++i) {
       str[i] = letters[rand() % 26];
   }
   return str;
}

void csv_writer(const vector<unsigned long long>& numbers, const string& fileName) {
    ofstream file(fileName);
    for (const auto& num : numbers) {
        file << num << "," << random_string() << endl;
    }
}

vector<unsigned long long> generate_numbers(long size, unsigned long long min_range, unsigned long long max_range, mt19937_64& rng) {

    unordered_set<unsigned long long> unique_numbers;

    unique_numbers.reserve(size*2);
    vector<unsigned long long> result_vector;
    result_vector.reserve(size);

    unsigned long long range = max_range - min_range + 1;
    unsigned long long start = range - (unsigned long long)size;

    for (unsigned long long i = start; i < range; ++i) {
        unsigned long long j = rng()%(i + 1);
        
        if(unique_numbers.find(j) == unique_numbers.end()) {
            unique_numbers.insert(j);
            result_vector.push_back(min_range + j);
        } else {
            unique_numbers.insert(i);
            result_vector.push_back(min_range + i);
        }
    }

    return result_vector;
}

void randomNumberGenerator(long size, const string& fileName, mt19937_64& rng) {
    vector<unsigned long long> numbers(size);

    numbers = generate_numbers(size, MIN_RANGE, MAX_RANGE, rng);
    csv_writer(numbers, fileName);
}


int main(int argc, char* argv[]) {

    if (argc != 2) {
        cout << "Usage: dataset_gen <size>" << endl;
        return 1;
    }

    long size = atol(argv[1]);
    if (size <= 0 || (unsigned long long)size > (MAX_RANGE - MIN_RANGE + 1)) {
        cout << "Size must be a positive integer within the valid range. <1 - 9,000,000,000>" << endl;
        return 1;
    }
    string fileName = "dataset_" + to_string(size) + ".csv";

    mt19937_64 rng(2431324766U);
    randomNumberGenerator(size, fileName, rng);

    return 0;
}
