
## Structure

- `src/` — all C++ source code
- `results/` — `raw_results.csv` + `summary_results.csv` from the full benchmark, plus `crossover_raw_results.csv` + `crossover_summary_results.csv` from the crossover experiment
- `graphs/` — the 3 required graphs (from the CSVs, Excel or Python)
- `report/` — the 5–7 page report
- `presentation/` — the 7–10 minute presentation
- `contributions/` — the contribution statement

## Division of work

- **Student 1 — Daniel Solano:** Insertion Sort + Merge Sort, theoretical analysis
- **Student 2 — Zarif Ahsan:** Quick Sort + Heap Sort, correctness verification
- **Student 3 — Crystal:** dataset generation, benchmarking framework, CSV export, visualizations

**Shared framework note:** The dataset generator (`makeDataset`) and the benchmarking harness are shared team infrastructure. They originated in the project starter provided by Student 1 and were adopted unchanged by all members, so every algorithm is measured on identical datasets under identical counting and timing rules. Student 3's responsibility covers the dataset generation and benchmarking area, the CSV outputs, and the visualizations produced from them.

## Build and run

`src/main.cpp` implements all four sorting algorithms — Insertion Sort, Merge Sort, Quick Sort, and Heap Sort — inside a single benchmark harness (dataset generation, timing, correctness verification, and CSV export), so all four algorithms are measured identically.

```bash
g++ -O2 -std=c++17 -o benchmark src/main.cpp
./benchmark --quick       # smoke test: sizes 100/500, all 4 arrangements
./benchmark --full        # 6 sizes x 4 arrangements x 5 trials, medians in summary
./benchmark --crossover   # crossover sizes 10/20/50/75/150/250/350
```

On Windows with Visual Studio 2022 (Developer Command Prompt):

```bat
cl /EHsc /std:c++17 /O2 src\main.cpp /Fe:benchmark.exe
benchmark.exe --full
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

- Datasets: generated with `std::mt19937`, integers 0..99999; base seed 42,
  trial t uses seed 42 + t, and the seed is recorded in every CSV row;
  nearly sorted = ascending order + ~5% random swaps (n/20)

## Known limitations

- Times for the smallest sizes (n = 10-100) are close to the resolution of
  the timer and vary between runs; medians of 5 trials reduce but do not
  eliminate this noise.
- All results are specific to the machine and compiler used for the official
  runs; absolute times will differ on other hardware.
- Operation counts follow this project's counting rules (see the header of
  `src/main.cpp`), so they are comparable across the four algorithms here,
  not necessarily with counts from other implementations.
