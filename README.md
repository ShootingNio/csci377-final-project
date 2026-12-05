# CSCI 377 Final Project — Sorting Algorithms

Group final project: implementation and experimental analysis of four sorting
algorithms in **C++** — Insertion Sort, Merge Sort, Quick Sort, Heap Sort.

**Deadline: Sunday, December 6, 2026 at midnight.**
Final submission is a ZIP on Brightspace (`CSCI377_FinalProject_GroupXX.zip`)
with this same folder structure. GitHub is only for collaborating.

## Structure

- `src/` — all C++ source code
- `results/` — `raw_results.csv` + `summary_results.csv` from the benchmark runs
- `graphs/` — the 3 required graphs (from the CSVs, Excel or Python)
- `report/` — the 5–7 page report
- `presentation/` — the 7–10 minute presentation
- `contributions/` — the contribution statement

## Division of work (to confirm as a group)

- **Student 1:** Insertion Sort + Merge Sort, theoretical analysis
- **Student 2:** Quick Sort + Heap Sort, correctness verification
- **Student 3:** dataset generation, benchmarking framework, CSV export, visualizations

## Build and run

The starter in `src/main.cpp` already implements Insertion Sort + Merge Sort
with the full benchmark harness (dataset generation, timing, CSV export), so
Quick Sort and Heap Sort can plug into the same loop and all four algorithms
get measured identically.

```bash
g++ -O2 -std=c++17 -o benchmark src/main.cpp
./benchmark --quick       # smoke test: sizes 100/500, all 4 arrangements
./benchmark --full        # 6 sizes x 4 arrangements x 5 trials, medians in summary
./benchmark --crossover   # crossover sizes 10/20/50/75/150/250/350
```

Works in any IDE or compiler with C++17 support (VS Code, Code::Blocks,
CLion, Visual Studio, plain g++/clang) — no VS Code required.

## Rules from the project spec

- Sorting algorithms implemented in C++; `std::sort` only to validate correctness
- Sizes 100 / 500 / 1,000 / 5,000 / 10,000 / 25,000; arrangements random /
  sorted / reverse / nearly sorted (~5% swaps); at least 5 trials per
  condition, median reported; timing with `std::chrono::steady_clock`,
  sort only
- **All results must come from real runs on the same machine** — re-run the
  benchmark on one computer and use those numbers in the report
