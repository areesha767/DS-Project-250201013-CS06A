# Blood Donor Availability and Retrieval System

A beginner-friendly C++11 console project for managing donor records.

## Menu
- Dataset: 1 load, 2 generate
- Records: 3 add, 4 search by ID, 5 update, 6 delete
- Queries: 7 blood group, 8 city, 9 compatible donors, 10 all, 11 available
- Performance: 12 select structure, 13 compare searches, 14 benchmark and CSV export
- File: 15 save, 0 exit

## Data structures
- Dynamic Array
- Singly Linked List
- Binary Search Tree (BST)

The same donor records are kept in all three structures. Option 12 selects which structure is used for searching and displaying.

## Run in Dev-C++
1. Extract the complete ZIP.
2. Open `src/main.cpp` in Dev-C++.
3. Compile and run (F11).
4. Keep the `data_scripts` and `benchmarks` folders beside the `src` folder.
5. If Dev-C++ runs the program with `src` as its working folder, the code also checks the parent folder for these folders.


## Source files (src)
- `main.cpp`: menu, user input, loading and saving
- `Donor.h`: donor record, filters and blood compatibility
- `Data.h`: CSV reading and sample data generation
- `DynamicArray.h`, `LinkedList.h`, `BST.h`: the three data structures
- `Benchmark.h`: timing and memory measurements

## Command-line modes
- `--generate` creates the sample CSV datasets.
- `--benchmark` runs the benchmark tests.

The CSV records are generated sample data, not real donor information. The program is an academic demonstration; donor eligibility and compatibility must be confirmed by qualified medical staff and hospital testing.

## Donor management
The menu supports adding, searching, updating, deleting, filtering, and displaying donors.

## Structure selection
Choose option 12 to switch between the Dynamic Array, Singly Linked List and BST.

## Comparison
Option 13 compares repeated searches across the three structures and displays the BST height.

## Benchmarking
Option 14 writes timing and memory results to the benchmarks folder for 10k, 25k, 50k and 100k records.

## Sample data note
All generated names, contact IDs and donor records are fictional examples for coursework only.

## Problem statement
Store and manage a register of donor records keyed by ID, and compare how a Dynamic Array, Singly Linked List and BST perform on the same data and operations.

## Build from the command line
    g++ -std=c++11 -O2 src/main.cpp -o donor
    ./donor            # menu
    ./donor --benchmark

## Benchmark summary (N = 100,000, milliseconds)
| Structure | Load | 1,000 hits | 10,000 mixed | Memory (MB) |
|---|---|---|---|---|
| Dynamic Array | 33.8 | 150 | 2402 | 27.50 |
| Linked List | 10.8 | 350 | 5744 | 17.55 |
| BST | 51.6 | 0.579 | 6.718 | 18.31 |

