# Agreed structure & what we measure

Shared rules for the whole team, so all four algorithms are measured the
same way and the results can be compared. Based on the project PDF (§4, §5).

## Division of work (decided Dec 5)

- **Student 1 — Daniel:** Insertion Sort + Merge Sort, theoretical analysis
- **Student 2 — Zarif:** Quick Sort + Heap Sort, correctness verification
- **Student 3 — Crystal:** dataset generation, benchmarking, CSV export, graphs

## Structure

- One benchmark program. Each sorting algorithm is a function with the same
  signature: `void nameSort(std::vector<int>& a, Counters& c)` — it sorts the
  vector in place and adds its counts to the shared `Counters` struct
  (`comparisons`, `movements`).
- One shared dataset generator for everyone (see below). Each algorithm
  receives **its own copy of the same dataset** — never sort data that
  another algorithm already sorted.
- One shared timer and one shared CSV writer, so every algorithm is timed
  and recorded identically.
- Same compiler and settings for all algorithms, and all final runs on the
  **same computer**: `g++ -O2 -std=c++17`
- Folders: code in `src/`, CSVs in `results/`, graphs in `graphs/`, report
  in `report/`, slides in `presentation/`, contribution statement in
  `contributions/` (this is also the Brightspace ZIP structure).

## Datasets (PDF §4)

- Integers from `std::mt19937`, range 0–99,999. Base seed 42; trial *t* uses
  seed 42 + *t*. The seed is recorded in the CSV.
- Sizes: 100 / 500 / 1,000 / 5,000 / 10,000 / 25,000.
- Arrangements: random, sorted, reverse sorted, nearly sorted (ascending
  array + ~5% random swaps = n/20 swaps).
- Crossover experiment (Insertion vs Merge): sizes 10 / 20 / 50 / 75 / 150 /
  250 / 350.

## What we measure (PDF §5)

1. **Execution time** — microseconds, `std::chrono::steady_clock`, timing
   **only the sort itself** (not dataset generation, not copying). At least
   5 trials per condition; the reported value is the **median**.
2. **Comparisons** — every key comparison between two data values.
3. **Data movements** — every element write:
   - Insertion Sort: each shift one position right = 1; writing the key into
     its final slot = 1.
   - Merge Sort: each write into the temporary buffer = 1; each copy back
     to the array = 1.
   - Quick / Heap Sort: a swap = 2 (the two writes into the array; the temp
     variable is not counted). If a swap is skipped because both indexes are
     the same, it counts 0.
4. **Correctness** — every run is checked against `std::sort` (validation
   only; `std::sort` is never an evaluated algorithm). Recorded as Yes/No.

## CSV format

`results/raw_results.csv` — one row per run:
Algorithm, Input Size, Input Type, Trial, Seed, Execution Time (us),
Comparisons, Data Movements, Correctness

`results/summary_results.csv` — one row per condition with the median time
(plus median comparisons and movements).
