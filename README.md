# AstroSignal

### Satellite Alert Management and Performance Comparison

A Data Structures semester project developed in C++.

**Name:** Hania Zafar  
**Registration Number:** 250901028  
**Section:** AI02  

## Problem Statement

A satellite reporting a battery failure while hundreds of
routine status updates are already waiting to be processed.
Should the battery failure have to wait for all those updates?

A satellite monitoring system needs to process urgent alerts first,
even when a large number of alerts are received.

AstroSignal explores this problem by comparing three different
data structures to determine which one handles priority based
satellite alerts most efficiently.

## Project Objectives

- Implement three data structures from scratch.
- Process satellite alerts according to their priority.
- Compare theoretical and experimental performance.
- Measure execution time and estimated memory usage.
- Identify the most suitable structure for largescale alert processing.

## Data Structures Compared

| Data Structure | Category | Working Principle |
|---|---|---|
| Unsorted Array Priority Queue | Baseline | Stores alerts in arrival order and searches for the highest priority when required |
| Sorted Singly Linked List | Intermediate | Maintains alerts in priority order with the highest priority at the head |
| AVL Tree | Optimized | Maintains a balanced search tree using rotations |

## Dataset

The project uses a synthetic dataset containing 100,000 satellite
alerts generated through a C++ program.

Each alert contains the following information.

| Field | Description |
|---|---|
| Alert ID | Unique identification number |
| Satellite ID | Satellite associated with the alert |
| Alert Type | Description of the reported event |
| Priority | Urgency level ranging from 1 to 1000 |
| Arrival Time | Simulated order of arrival |

A smaller sample dataset is also included for quick testing.

## Priority Rules

Alerts are processed according to three rules.

1. Higher priority is processed first.
2. If priorities are equal, the earlier arrival is processed first.
3. If both are equal, the smaller alert ID is processed first.

All three implementations follow the same comparison rules.

## Features

- Select a data structure
- Load a sample or full dataset
- Start with an empty structure
- Insert new satellite alerts
- View the highest-priority alert
- Process the highest-priority alert
- Check the number of pending alerts
- Run automated performance benchmarks
- Export experimental results to CSV

## Time Complexity

The following table shows the worstcase time complexity of
the main operations.

| Operation | Unsorted Array | Sorted Linked List | AVL Tree |
|---|---|---|---|
| Insert | O(1) | O(n) | O(log n) |
| Peek | O(n) | O(1) | O(log n) |
| Remove Highest | O(n) | O(1) | O(log n) |
| Get Size | O(1) | O(1) | O(1) |
| Load n Alerts | O(n) | O(n²) | O(n log n) |

The array reserves space for 100,000 alerts, while the linked
list and AVL tree allocate nodes as alerts are inserted.

## Project Structure

```text
src/            Data structure implementations and main program
data/           Sample and generated datasets
data_scripts/   Dataset generation program
tests/          Individual data structure tests
benchmarks/     Benchmark implementation and experimental results
report/         Technical report and performance graphs
```

## Tools and Technologies

- C++17
- Visual Studio Code
- GNU G++ Compiler
- Git and GitHub
- CSV files
- C++ Chrono Library

## How to Run

Open the project folder in VS Code and use the PowerShell terminal.
Run all commands from the root directory of the project.

### 1. Generate the dataset

```powershell
g++ -std=c++17 data_scripts/generateDataset.cpp -o generateDataset.exe
.\generateDataset.exe
```

This creates the full dataset inside the data folder.

### 2. Compile the project

```powershell
g++ -std=c++17 -O2 src/main.cpp src/Dataset.cpp src/ArrayPriorityQueue.cpp src/LinkedList.cpp src/AVLTree.cpp benchmarks/Benchmark.cpp -o AstroSignal.exe
```

### 3. Run the program

```powershell
.\AstroSignal.exe
```

### 4. Select an option

```text
================================
          ASTROSIGNAL
   Satellite Alert Management
================================

1. Array Priority Queue
2. Sorted Linked List
3. AVL Tree
4. Run Performance Benchmark
```

Choose options 1 to 3 for interactive alert processing or
option 4 to run the automated benchmarks.

## Benchmarking Methodology

Each data structure was tested using the same dataset and
four different starting sizes.

- 10,000 alerts
- 25,000 alerts
- 50,000 alerts
- 100,000 alerts

Each experiment performs 10 rounds of mixed operations.

| Operation | Per Round | Total |
|---|---:|---:|
| Removal | 400 | 4,000 |
| Insertion | 400 | 4,000 |
| Peek | 200 | 2,000 |
| Total | 1,000 | 10,000 |

Execution time is measured in milliseconds using the C++
chrono library. Initial loading time is measured separately.

Memory usage is estimated using the sizeof operator and the
number of allocated nodes. Additional string allocations and
memory allocation overhead are excluded.

## Experimental Results

### Execution Time

Total time for 10,000 mixed operations in milliseconds.

| Dataset Size | Array | Linked List | AVL Tree |
|---|---:|---:|---:|
| 10,000 | 80.41 | 186.38 | 6.48 |
| 25,000 | 194.64 | 733.36 | 4.29 |
| 50,000 | 424.95 | 1377.20 | 6.07 |
| 100,000 | 1514.33 | 10676.00 | 5.04 |

### Estimated Memory Usage

Memory values are given in KiB.

| Dataset Size | Array | Linked List | AVL Tree |
|---|---:|---:|---:|
| 10,000 | 4687.51 | 546.89 | 703.14 |
| 25,000 | 4687.51 | 1367.20 | 1757.83 |
| 50,000 | 4687.51 | 2734.39 | 3515.64 |
| 100,000 | 4687.51 | 5468.77 | 7031.27 |

These results represent one experimental run for each
dataset size and structure. Execution times may vary depending
on system specifications and background processes.

[View Complete Benchmark Results](benchmarks/results.csv)

## Performance Graphs

### Execution Time and Memory Usage

![Performance Comparison](report/graphs/overview.png)

### Individual Operation Comparison

![Operation Comparison](report/graphs/operations.png)

## Findings

The unsorted array provided the fastest insertion because
new alerts could be added directly at the end. However,
finding and removing the highest-priority alert became
expensive as the dataset increased.

The sorted linked list performed well during removal because
the highest-priority alert was already available at the head.
Maintaining this sorted order made insertion considerably slower.

The AVL tree maintained a balance between insertion, retrieval
and removal through automatic balancing. It achieved the lowest
total execution time across all four dataset sizes.

## Conclusion

Based on the experimental results, the AVL tree was the most
suitable structure for the mixed workload tested in AstroSignal.

Although it required additional memory for pointers and height
information, its consistent performance made it a suitable
choice for managing large volumes of priority based satellite
alerts.