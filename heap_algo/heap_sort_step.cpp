// *********************************************************
// Program: heap_sort_step.cpp
// Prints the chosen rows after each heap sort step.
// University group project, CCP6214 Algorithm Design and Analysis.
// *********************************************************

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// ─── Data Structure ───────────────────────────────────────────────────────────
struct Element {
    long long integer;
    string str;
};

// ─── Print array in required format ───────────────────────────────────────────
// Format: [int/str, int/str, ...] label
void printArray(const vector<Element>& arr, const string& label, ostream& out) {
    out << "[";
    for (int i = 0; i < (int)arr.size(); i++) {
        out << arr[i].integer << "/" << arr[i].str;
        if (i < (int)arr.size() - 1)
            out << ", ";
    }
    out << "] " << label << "\n";
}

// ─── Heapify Down (Max-Heap) ───────────────────────────────────────────────────
// Maintains max-heap property for subtree rooted at index i
// n = current heap size (elements after n are already sorted)
void heapify(vector<Element>& arr, int n, int i) {
    int largest = i;
    int left    = 2 * i + 1;
    int right   = 2 * i + 2;

    if (left  < n && arr[left].integer  > arr[largest].integer) largest = left;
    if (right < n && arr[right].integer > arr[largest].integer) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);  // recurse down
    }
}

// ─── Heap Sort Step ───────────────────────────────────────────────────────────
// Sorts arr and prints the array state after every step
void heapSortStep(vector<Element>& arr, ostream& out) {
    int n = arr.size();

    // Phase 1: Build max-heap
    // Start from last non-leaf node, heapify downward
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Print after building max-heap → labeled "initial"
    printArray(arr, "initial", out);

    // Phase 2: Extract max one by one
    for (int i = n - 1; i >= 1; i--) {
        // Swap root (max) with last unsorted element
        swap(arr[0], arr[i]);
        // Restore max-heap on reduced heap (size = i)
        heapify(arr, i, 0);
        // Print current state, labeled with current i
        printArray(arr, "i = " + to_string(i), out);
    }
}

// ─── Read CSV rows from start_row to end_row (1-based) ────────────────────────
vector<Element> readCSV(const string& filename, int start_row, int end_row) {
    vector<Element> data;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return data;
    }

    string line;
    int current_row = 0;

    while (getline(file, line)) {
        current_row++;
        if (current_row < start_row) continue;
        if (current_row > end_row)   break;

        // Skip empty lines
        if (line.empty()) continue;

        // Parse "integer,string"
        stringstream ss(line);
        string int_part, str_part;
        if (getline(ss, int_part, ',') && getline(ss, str_part)) {
            // Trim whitespace/carriage return
            while (!str_part.empty() && (str_part.back() == '\r' || str_part.back() == ' '))
                str_part.pop_back();
            while (!int_part.empty() && (int_part.back() == '\r' || int_part.back() == ' '))
                int_part.pop_back();

            Element e;
            e.integer = stoll(int_part);
            e.str     = str_part;
            data.push_back(e);
        }
    }

    file.close();
    return data;
}

// ─── Build output filename ─────────────────────────────────────────────────────
// Format: dataset_<n>_heap_sorted_step_<startrow>_<endrow>.txt
string buildOutputFilename(const string& csv_filename, int start_row, int end_row) {
    // Extract n from filename like "dataset_1000.csv"
    string base = csv_filename;
    // Remove path if any
    size_t slash = base.find_last_of("/\\");
    if (slash != string::npos) base = base.substr(slash + 1);
    // Remove .csv
    size_t dot = base.find_last_of(".");
    if (dot != string::npos) base = base.substr(0, dot);
    // base is now e.g. "dataset_1000"

    return base + "_heap_sorted_step_" + to_string(start_row) + "_" + to_string(end_row) + ".txt";
}

// ─── Main ─────────────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    // ── Input arguments ──
    // Usage: heap_sort_step <dataset_file.csv> <start_row> <end_row>
    //
    // For demo/tutor: change the values below if needed
    // *dataset_n.csv
    string csv_filename = "data/dataset_1000.csv";
    // *start row
    int start_row = 1;
    // *end row
    int end_row   = 7;

    // Override with command line arguments if provided
    if (argc == 4) {
        csv_filename = argv[1];
        start_row    = stoi(argv[2]);
        end_row      = stoi(argv[3]);
    } else if (argc != 1) {
        cerr << "Usage: heap_sort_step <dataset.csv> <start_row> <end_row>" << endl;
        return 1;
    }

    // ── Read data ──
    vector<Element> arr = readCSV(csv_filename, start_row, end_row);
    if (arr.empty()) {
        cerr << "Error: No data read from file." << endl;
        return 1;
    }

    // ── Build output filename ──
    string out_filename = buildOutputFilename(csv_filename, start_row, end_row);

    // ── Open output file ──
    ofstream outfile(out_filename);
    if (!outfile.is_open()) {
        cerr << "Error: Cannot create output file " << out_filename << endl;
        return 1;
    }

    // ── Run and write steps to both file and screen ──
    cout << "Input (" << arr.size() << " elements, rows "
         << start_row << " to " << end_row << "):\n";

    // Mirror output to both file and console
    // We'll run sort twice: once for console, once for file
    // Actually just tee by writing to both simultaneously using a helper

    // Run sort on a copy for console
    vector<Element> arr_copy = arr;

    // Custom streambuf to write to both cout and file simultaneously
    // Simple approach: just run printArray to both streams

    // Re-implement inline so we write to both at once
    int n = arr.size();

    // Lambda to print to both
    auto printBoth = [&](const vector<Element>& a, const string& label) {
        string line = "[";
        for (int i = 0; i < (int)a.size(); i++) {
            line += to_string(a[i].integer) + "/" + a[i].str;
            if (i < (int)a.size() - 1) line += ", ";
        }
        line += "] " + label;
        cout    << line << "\n";
        outfile << line << "\n";
    };

    // Phase 1: Build max-heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    printBoth(arr, "initial");

    // Phase 2: Extract
    for (int i = n - 1; i >= 1; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
        printBoth(arr, "i = " + to_string(i));
    }

    outfile.close();
    cout << "\nOutput written to: " << out_filename << endl;

    return 0;
}
