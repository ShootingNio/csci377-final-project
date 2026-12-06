// CSCI 377 Final Project - Sorting Algorithms Benchmark
// Student 1 (Daniel Solano): Insertion Sort + Merge Sort
// Student 2 (Zarif Ahsan): Quick Sort + Heap Sort
// Student 3 (Crystal): Dataset generation, benchmarking framework,
// CSV export, and visualizations (graphs)
// ---------------------------------------------------------------------------
// Implements all four sorting algorithms with operation counters. 
// Generates the required datasets, times ONLY the sort with
// std::chrono::steady_clock, verifies correctness against std::sort
// (validation only — never the algorithm evaluated), and writes
// raw_results.csv + summary_results.csv in the PDF's columns.

// AI acknowledgement (PDF page 12): built with AI assistance for
// learning concepts and theory and debugging code. We understand this code
// and can explain it.

// Counting rules (PDF §5B):
//   Comparisons: every key comparison between two data values.
//   Data movements: every element write. Insertion: each shift right = 1,
//   writing the key into its slot = 1. Merge: each write to the temp
//   buffer = 1, each copy back = 1. Quick/Heap: each swap = 2
//   writes. A shift is not a swap; these rules
//   are fixed before comparing counts across algorithms.

// Dataset rules (PDF §4): std::mt19937, integers 0..99999, seed recorded
// per trial; nearly sorted = ascending + ~5% random swaps (n/20). Each
// algorithm gets its own copy of the same dataset.

// Build: g++ -O2 -std=c++17 -o benchmark src/main.cpp
// Run:   ./benchmark --quick | --full | --crossover
// Output: raw_results.csv + summary_results.csv (move into results/)

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>
#include <functional>
#include <limits>
#include <utility>


using Clock = std::chrono::steady_clock;

struct Counters {
    long long comparisons = 0;  // key comparisons between data values
    long long movements = 0;    // element writes (see counting rules above)
};

// `Insertion Sort`
// Best Theta(n) on sorted input, worst/average Theta(n^2). Stable, in-place,
// O(1) auxiliary space. Counts: each comparison a[j] > key; each shift and
// the final key write are movements.
void insertionSort(std::vector<int>& a, Counters& c) {
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        long j = static_cast<long>(i) - 1;
        while (j >= 0) {
            ++c.comparisons;  // compare a[j] with key
            if (a[j] > key) {
                a[j + 1] = a[j];  // shift right: 1 movement
                ++c.movements;
                --j;
            } else {
                break;
            }
        }
        a[j + 1] = key;  // final insert: 1 movement
        ++c.movements;
    }
}

// `Merge Sort`
// Theta(n log n) in all cases. Stable, NOT in-place: Theta(n) auxiliary
// space for the temporary buffer. Counts: each comparison during merge;
// each write to temp and each copy-back are movements.
void mergeSortRec(std::vector<int>& a, std::vector<int>& tmp,
                  size_t lo, size_t hi, Counters& c) {
    if (hi - lo <= 1) return;
    size_t mid = lo + (hi - lo) / 2;
    mergeSortRec(a, tmp, lo, mid, c);
    mergeSortRec(a, tmp, mid, hi, c);
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        ++c.comparisons;
        if (a[i] <= a[j]) { tmp[k++] = a[i++]; } else { tmp[k++] = a[j++]; }
        ++c.movements;  // write into temp buffer
    }
    while (i < mid) { tmp[k++] = a[i++]; ++c.movements; }
    while (j < hi)  { tmp[k++] = a[j++]; ++c.movements; }
    for (size_t t = lo; t < hi; ++t) { a[t] = tmp[t]; ++c.movements; }
}

void mergeSort(std::vector<int>& a, Counters& c) {
    std::vector<int> tmp(a.size());
    mergeSortRec(a, tmp, 0, a.size(), c);
}

inline void countedSwap(int& x, int& y, Counters& c) {
    int tmp = x;
    x = y;
    y = tmp;
    c.movements += 2;  // 2 array writes (matches Student 1's element-write rule)
}

// `Quick Sort`
// Expected/best Theta(n log n), worst Theta(n^2) on adversarial inputs.
// NOT stable, in-place, O(log n) worst-case auxiliary stack space via
// tail-recursion elimination. Uses median-of-three pivot + Hoare partitioning
// to prevent O(n^2) degradation on sorted and reverse-sorted inputs.
size_t hoarePartition(std::vector<int>& a, size_t lo, size_t hi, Counters& c) {
    size_t mid = lo + (hi - lo) / 2;

    ++c.comparisons;
    if (a[mid] < a[lo]) countedSwap(a[lo], a[mid], c);
    ++c.comparisons;
    if (a[hi] < a[lo]) countedSwap(a[lo], a[hi], c);
    ++c.comparisons;
    if (a[hi] < a[mid]) countedSwap(a[mid], a[hi], c);

    int pivot = a[mid];
    size_t i = lo;
    size_t j = hi;

    while (true) {
        while (true) {
            ++c.comparisons;
            if (!(a[i] < pivot)) break;
            ++i;
        }
        while (true) {
            ++c.comparisons;
            if (!(a[j] > pivot)) break;
            --j;
        }
        if (i >= j) return j;
        countedSwap(a[i], a[j], c);
        ++i;
        --j;
    }
}

void quickSortRec(std::vector<int>& a, size_t lo, size_t hi, Counters& c) {
    while (lo < hi) {
        if (hi - lo == 1) {
            ++c.comparisons;
            if (a[hi] < a[lo]) countedSwap(a[lo], a[hi], c);
            return;
        }
        size_t p = hoarePartition(a, lo, hi, c);
        size_t leftSize = p - lo + 1;
        size_t rightSize = hi - p;
        if (leftSize < rightSize) {
            quickSortRec(a, lo, p, c);
            lo = p + 1;
        } else {
            quickSortRec(a, p + 1, hi, c);
            hi = p;
        }
    }
}

void quickSort(std::vector<int>& a, Counters& c) {
    if (a.size() < 2) return;
    quickSortRec(a, 0, a.size() - 1, c);
}

// `Heap Sort`
// Theta(n log n) in best, average, and worst cases. NOT stable, strictly
// in-place, O(1) auxiliary space via iterative siftDown.
void siftDown(std::vector<int>& a, size_t heapSize, size_t root, Counters& c) {
    while (true) {
        size_t largest = root;
        size_t left = 2 * root + 1;
        size_t right = 2 * root + 2;

        if (left < heapSize) {
            ++c.comparisons;
            if (a[left] > a[largest]) largest = left;
        }
        if (right < heapSize) {
            ++c.comparisons;
            if (a[right] > a[largest]) largest = right;
        }
        if (largest == root) break;

        countedSwap(a[root], a[largest], c);
        root = largest;
    }
}

void heapSort(std::vector<int>& a, Counters& c) {
    size_t n = a.size();
    if (n < 2) return;
    for (size_t i = n / 2; i-- > 0;) {
        siftDown(a, n, i, c);
    }
    for (size_t end = n - 1; end > 0; --end) {
        countedSwap(a[0], a[end], c);
        siftDown(a, end, 0, c);
    }
}


// `Dataset generation` (PDF page 4) 
// Range: integers 0..99999 (documented). Base seed 42; trial t uses seed
// 42 + t so every condition is reproducible and the seed is recorded in CSV.
constexpr int kValueMin = 0;
constexpr int kValueMax = 99999;
constexpr uint32_t kBaseSeed = 42;

std::vector<int> makeDataset(const std::string& type, size_t n, uint32_t seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(kValueMin, kValueMax);
    std::vector<int> v(n);
    for (auto& x : v) x = dist(rng);
    if (type == "sorted") {
        std::sort(v.begin(), v.end());
    } else if (type == "reverse") {
        std::sort(v.begin(), v.end(), std::greater<int>());
    } else if (type == "nearly_sorted") {
        std::sort(v.begin(), v.end());
        // ~5% of the array size in random swaps (documented method).
        size_t swaps = std::max<size_t>(1, n / 20);
        std::uniform_int_distribution<size_t> idx(0, n - 1);
        for (size_t s = 0; s < swaps; ++s) {
            std::swap(v[idx(rng)], v[idx(rng)]);
        }
    }
    // "random": as generated.
    return v;
}

bool isSortedAsc(const std::vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

bool verifyResult(const std::vector<int>& data,
                  const std::vector<int>& reference,
                  std::string& errorMsg) {
    if (data.size() != reference.size()) {
        errorMsg = "size mismatch";
        return false;
    }
    if (!isSortedAsc(data)) {
        errorMsg = "not sorted ascending";
        return false;
    }
    if (data != reference) {
        errorMsg = "elements modified or lost";
        return false;
    }
    errorMsg.clear();
    return true;
}

bool runVerificationTests() {
    const std::vector<std::pair<std::string, std::vector<int>>> cases = {
        {"empty", {}},
        {"single", {42}},
        {"two_sorted", {1, 2}},
        {"two_reverse", {2, 1}},
        {"all_equal", std::vector<int>(500, 7)},
        {"duplicates", {5, 5, 1, 5, 9, 5, 5, 0, 5, 5}},
        {"extreme_ints", {std::numeric_limits<int>::max(), 0, -1,
                          std::numeric_limits<int>::min(), 1,
                          std::numeric_limits<int>::min(),
                          std::numeric_limits<int>::max()}},
        {"small_reverse", {10, 9, 8, 7, 6, 5, 4, 3, 2, 1}}
    };

    for (const auto& [name, input] : cases) {
        std::vector<int> ref = input;
        std::sort(ref.begin(), ref.end());

        for (const std::string& algo :
             {"Insertion Sort", "Merge Sort", "Quick Sort", "Heap Sort"}) {
            std::vector<int> data = input;
            Counters c;
            if (algo == "Insertion Sort")      insertionSort(data, c);
            else if (algo == "Merge Sort")     mergeSort(data, c);
            else if (algo == "Quick Sort")     quickSort(data, c);
            else                               heapSort(data, c);

            std::string err;
            if (!verifyResult(data, ref, err)) {
                std::cerr << "EDGE-CASE FAIL [" << algo << " / " << name
                          << "]: " << err << "\n";
                return false;
            }
        }
    }

    // Confirm verifier catches broken outputs.
    std::string err;
    const std::vector<int> ref = {1, 2, 3};
    if (verifyResult({1, 3, 2}, ref, err) ||
        verifyResult({1, 2, 2}, ref, err) ||
        verifyResult({1, 2}, ref, err)) {
        std::cerr << "VERIFIER SELF-TEST FAIL\n";
        return false;
    }
    return true;
}


double medianOf(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    size_t n = v.size();
    return (n % 2 == 1) ? v[n / 2] : (v[n / 2 - 1] + v[n / 2]) / 2.0;
}
long long medianOfLL(std::vector<long long> v) {
    std::sort(v.begin(), v.end());
    size_t n = v.size();
    return (n % 2 == 1) ? v[n / 2] : (v[n / 2 - 1] + v[n / 2]) / 2;
}

struct Row {
    std::string algo, type;
    size_t size;
    int trial;
    uint32_t seed;
    double timeUs;  // microseconds, steady_clock, sort only
    long long comparisons, movements;
    bool correct;
};

int main(int argc, char** argv) {
    std::string mode = (argc > 1) ? argv[1] : "--full";
    std::vector<size_t> sizes;
    std::vector<std::string> types = {"random", "sorted", "reverse", "nearly_sorted"};
    const int kTrials = 5;  // PDF page 5: at least five trials per condition

    if (mode == "--quick") {
        sizes = {100, 500};
    } else if (mode == "--crossover") {
        // PDF page 6: suggested smaller sizes for the Insertion vs Merge crossover.
        sizes = {10, 20, 50, 75, 150, 250, 350};
        types = {"random"};  // crossover is investigated on random data (PDF page 6)
    } else if (mode == "--full") {
        sizes = {100, 500, 1000, 5000, 10000, 25000};
    } else {
        std::cerr << "Usage: " << argv[0]
                  << " [--quick | --full | --crossover]\n";
        return 1;
    }

    if (!runVerificationTests()) {
        std::cerr << "Aborting: pre-benchmark verification failed.\n";
        return 2;
    }

    const std::vector<std::string> algos = {
        "Insertion Sort", "Merge Sort", "Quick Sort", "Heap Sort"
    };

    std::vector<Row> rows;
    for (const std::string& algo : algos) {
        for (size_t n : sizes) {
            for (const std::string& type : types) {
                for (int t = 0; t < kTrials; ++t) {
                    uint32_t seed = kBaseSeed + static_cast<uint32_t>(t);
                    std::vector<int> base = makeDataset(type, n, seed);
                    std::vector<int> data = base;  // own copy (PDF page 4)
                    std::vector<int> reference = base;
                    std::sort(reference.begin(), reference.end());  // validation only
                    Counters c;
                    auto start = Clock::now();
                    if (algo == "Insertion Sort")      insertionSort(data, c);
                    else if (algo == "Merge Sort")     mergeSort(data, c);
                    else if (algo == "Quick Sort")     quickSort(data, c);
                    else                               heapSort(data, c);
                    auto end = Clock::now();
                    double us = std::chrono::duration<double, std::micro>(end - start).count();
                    std::string err;
                    bool ok = verifyResult(data, reference, err);
                    rows.push_back({algo, type, n, t + 1, seed, us,
                                    c.comparisons, c.movements, ok});
                    if (!ok) {
                        std::cerr << "CORRECTNESS FAIL: " << algo << " n=" << n
                                  << " " << type << " trial " << t + 1
                                  << " (" << err << ")\n";
                    }
                }
            }
        }
    }


    std::ofstream raw("raw_results.csv");
    raw << "Algorithm,Input Size,Input Type,Trial,Seed,Execution Time (us),"
           "Comparisons,Data Movements,Correctness\n";
    for (const auto& r : rows) {
        raw << '"' << r.algo << '"' << ',' << r.size << ',' << r.type << ','
            << r.trial << ',' << r.seed << ',' << r.timeUs << ','
            << r.comparisons << ',' << r.movements << ','
            << (r.correct ? "Pass" : "Fail") << '\n';
    }
    raw.close();

    // Summary: median time / comparisons / movements per condition (PDF page8).
    std::ofstream sum("summary_results.csv");
    sum << "Algorithm,Input Size,Input Type,Median Time (us),"
           "Median Comparisons,Median Data Movements,Trials,All Correct\n";
    for (const std::string& algo : algos) {
        for (size_t n : sizes) {
            for (const std::string& type : types) {
                std::vector<double> times;
                std::vector<long long> comps, moves;
                bool allOk = true;
                for (const auto& r : rows) {
                    if (r.algo == algo && r.size == n && r.type == type) {
                        allOk = allOk && r.correct;
                        if (r.correct) {  // Only include passing runs in medians
                            times.push_back(r.timeUs);
                            comps.push_back(r.comparisons);
                            moves.push_back(r.movements);
                        }
                    }
                }
                if (times.empty()) continue;
                sum << '"' << algo << '"' << ',' << n << ',' << type << ','
                    << medianOf(times) << ',' << medianOfLL(comps) << ','
                    << medianOfLL(moves) << ',' << times.size() << ','
                    << (allOk ? "Yes" : "No") << '\n';
            }
        }
    }
    sum.close();


    size_t fails = 0;
    for (const auto& r : rows) if (!r.correct) ++fails;
    std::cout << "Done. " << rows.size() << " runs, " << fails
              << " correctness failures.\n"
              << "Wrote raw_results.csv and summary_results.csv\n";
    return fails == 0 ? 0 : 2;
}
