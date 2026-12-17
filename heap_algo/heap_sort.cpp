// *********************************************************
// Program: heap_sort.cpp
// Sorts a "id,text" CSV dataset with a max-heap and reports the running time.
// University group project, CCP6214 Algorithm Design and Analysis.
// *********************************************************

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

// ─── Data Structure ───────────────────────────────────────────────────────────
struct Element {
    long long integer;
    string str;
};

// ─── Heapify Down (Max-Heap) ───────────────────────────────────────────────────
void heapify(vector<Element>& arr, int n, int i) {
    int largest = i;
    int left    = 2 * i + 1;
    int right   = 2 * i + 2;

    if (left  < n && arr[left].integer  > arr[largest].integer) largest = left;
    if (right < n && arr[right].integer > arr[largest].integer) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// ─── Heap Sort (no printing of steps, full dataset) ───────────────────────────
void heapSort(vector<Element>& arr) {
    int n = arr.size();

    // Phase 1: Build max-heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // Phase 2: Extract max one by one
    for (int i = n - 1; i >= 1; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// ─── Read entire CSV file ──────────────────────────────────────────────────────
vector<Element> readCSV(const string& filename) {
    vector<Element> data;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return data;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string int_part, str_part;
        if (getline(ss, int_part, ',') && getline(ss, str_part)) {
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

// ─── Extract dataset size n from filename, e.g. dataset_1000.csv -> 1000 ──────
string extractSizeToken(const string& csv_filename) {
    string base = csv_filename;
    size_t slash = base.find_last_of("/\\");
    if (slash != string::npos) base = base.substr(slash + 1);
    size_t dot = base.find_last_of(".");
    if (dot != string::npos) base = base.substr(0, dot);
    // base is e.g. "dataset_1000" -> strip "dataset_" prefix if present
    string prefix = "dataset_";
    if (base.rfind(prefix, 0) == 0)
        return base.substr(prefix.size());
    return base;
}

// ─── Main ─────────────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    // ── Input ──
    // Usage: heap_sort <dataset.csv>
    //
    // *dataset filenames in csv
    string csv_filename = "data/dataset_1000.csv";

    if (argc == 2) {
        csv_filename = argv[1];
    } else if (argc != 1) {
        cerr << "Usage: heap_sort <dataset.csv>" << endl;
        return 1;
    }

    // ── Read data (NOT timed — I/O excluded) ──
    vector<Element> arr = readCSV(csv_filename);
    if (arr.empty()) {
        cerr << "Error: No data read from file." << endl;
        return 1;
    }

    int n = arr.size();

    // ── Start timer (sorting only) ──
    auto start = high_resolution_clock::now();

    heapSort(arr);

    // ── Stop timer ──
    auto stop = high_resolution_clock::now();
    duration<double> elapsed = stop - start;

    // ── Build output filename: heap_sort_dataset_n.csv ──
    string sizeToken = extractSizeToken(csv_filename);
    string out_filename = "heap_sort_dataset_" + sizeToken + ".csv";

    // ── Write sorted output (NOT timed) ──
    ofstream outfile(out_filename);
    if (!outfile.is_open()) {
        cerr << "Error: Cannot create output file " << out_filename << endl;
        return 1;
    }

    for (const auto& e : arr) {
        outfile << e.integer << "/" << e.str << "\n";
    }
    outfile.close();

    // ── Print running time to file and command prompt ──
    string time_filename = "heap_sort_runningtime_" + sizeToken + ".txt";
    ofstream timefile(time_filename);

    cout << "Dataset size: " << n << " elements\n";
    cout << "Heap Sort running time: " << elapsed.count() << " seconds\n";
    cout << "Sorted output written to: " << out_filename << endl;

    if (timefile.is_open()) {
        timefile << "Dataset size: " << n << " elements\n";
        timefile << "Heap Sort running time: " << elapsed.count() << " seconds\n";
        timefile.close();
        cout << "Running time written to: " << time_filename << endl;
    }

    return 0;
}
