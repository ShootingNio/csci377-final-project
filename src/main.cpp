// CSCI 377 Final Project — Student 1 starter (Insertion Sort + Merge Sort)
// ---------------------------------------------------------------------------
// What this is: a working starter for Daniel's proposed share (Student 1:
// Insertion Sort, Merge Sort, theoretical analysis). It implements the two
// sorts with operation counters, generates the PDF-required datasets, times
// ONLY the sort with std::chrono::steady_clock, verifies correctness against
// std::sort (validation only — std::sort is never the algorithm evaluated),
// and writes raw_results.csv + summary_results.csv in the PDF's columns.
//
// AI acknowledgement (PDF §12): this starter was drafted with AI assistance
// for learning/debugging. Every group member must understand this code and
// be able to explain it; AI interpretation must not replace the group's own
// analysis. Results below come from actual executions of this code — never
// invent or extrapolate measurements.
//
// Counting rules (documented, PDF §5B):
//   - Comparisons: every key comparison between two data values.
//   - Data movements: every element write. Insertion Sort: each shift of an
//     element one position right = 1 movement; writing the key into its
//     final slot = 1 movement. Merge Sort: each write into the temporary
//     buffer during merge = 1 movement; each copy back to the array = 1.
//     A shift and a swap are NOT the same operation; these rules are fixed
//     before comparing counts across algorithms.
// Dataset rules (PDF §4): integers via std::mt19937, range 0..99999,
// documented seed per trial; nearly sorted = ascending array + ~5% random
// swaps (n/20 swaps). Each algorithm gets its own copy of the same dataset.
//
// Build (same compiler/settings for all algorithms, PDF §5A):
//   g++ -O2 -std=c++17 -o benchmark src/main.cpp
// Run:
//   ./benchmark --quick       // small sizes only, smoke test
//   ./benchmark --full        // all 6 sizes x 4 arrangements x 5 trials
//   ./benchmark --crossover   // crossover sizes only (Insertion vs Merge)
// Output: results/raw_results.csv, results/summary_results.csv
// (created next to the executable; move them into results/ for the ZIP.)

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

using Clock = std::chrono::steady_clock;

struct Counters {
    long long comparisons = 0;  // key comparisons between data values
    long long movements = 0;    // element writes (see counting rules above)
};

// --- Insertion Sort -------------------------------------------------------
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

// --- Merge Sort -----------------------------------------------------------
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

// --- Dataset generation (PDF §4) -----------------------------------------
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
    const int kTrials = 5;  // PDF §5A: at least five trials per condition

    if (mode == "--quick") {
        sizes = {100, 500};
    } else if (mode == "--crossover") {
        // PDF §6C suggested smaller sizes for the Insertion vs Merge crossover.
        sizes = {10, 20, 50, 75, 150, 250, 350};
        types = {"random"};  // crossover is investigated on random data; add
                              // "sorted" here too if the group wants that angle
    } else if (mode == "--full") {
        sizes = {100, 500, 1000, 5000, 10000, 25000};
    } else {
        std::cerr << "Usage: " << argv[0]
                  << " [--quick | --full | --crossover]\n";
        return 1;
    }

    std::vector<Row> rows;
    for (const std::string& algo : {"Insertion Sort", "Merge Sort"}) {
        for (size_t n : sizes) {
            for (const std::string& type : types) {
                for (int t = 0; t < kTrials; ++t) {
                    uint32_t seed = kBaseSeed + static_cast<uint32_t>(t);
                    std::vector<int> base = makeDataset(type, n, seed);
                    std::vector<int> data = base;  // own copy (PDF §4)
                    std::vector<int> reference = base;
                    std::sort(reference.begin(), reference.end());  // validation only
                    Counters c;
                    auto start = Clock::now();
                    if (algo == "Insertion Sort") insertionSort(data, c);
                    else mergeSort(data, c);
                    auto end = Clock::now();
                    double us = std::chrono::duration<double, std::micro>(end - start).count();
                    bool ok = isSortedAsc(data) && (data == reference);
                    rows.push_back({algo, type, n, t + 1, seed, us,
                                    c.comparisons, c.movements, ok});
                    if (!ok) {
                        std::cerr << "CORRECTNESS FAIL: " << algo << " n=" << n
                                  << " " << type << " trial " << t + 1 << "\n";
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

    // Summary: median time / comparisons / movements per condition (PDF §8).
    std::ofstream sum("summary_results.csv");
    sum << "Algorithm,Input Size,Input Type,Median Time (us),"
           "Median Comparisons,Median Data Movements,Trials,All Correct\n";
    for (const std::string& algo : {"Insertion Sort", "Merge Sort"}) {
        for (size_t n : sizes) {
            for (const std::string& type : types) {
                std::vector<double> times;
                std::vector<long long> comps, moves;
                bool allOk = true;
                for (const auto& r : rows) {
                    if (r.algo == algo && r.size == n && r.type == type) {
                        times.push_back(r.timeUs);
                        comps.push_back(r.comparisons);
                        moves.push_back(r.movements);
                        allOk = allOk && r.correct;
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
