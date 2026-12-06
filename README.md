# 🛰️ AstroSignal
### Satellite Alert Prioritization Engine

> Not every signal can wait.

## The Idea Behind AstroSignal

Imagine a satellite sending thousands of notifications to its ground station. Some are routine updates, while others indicate serious issues such as battery failure, overheating or communication loss.

What if an important alert gets delayed simply because hundreds of less important notifications arrived before it?

This is the problem AstroSignal aims to explore.

## Project Objective

The main objective of this project is to compare three data structures on the basis of time complexity, memory usage and overall performance to determine which one is more suitable for a satellite monitoring system that needs to process high priority alerts before others.

Instead of assuming that a more advanced data structure is always better, the project will test all three structures under the same conditions and compare their actual performance.

## Data Structures

| Approach | Data Structure |
|----------|---------------|
| Baseline | Unsorted Array Based Priority Queue |
| Intermediate | Sorted Singly Linked List |
| Optimized | AVL Tree |

All three data structures will be implemented from scratch using C++.

## Dataset

The project will use 100,000+ synthetically generated satellite alert records.

These alerts will include:

- Battery failures
- Communication problems
- Temperature warnings
- Sensor malfunctions
- Power fluctuations
- Routine status updates

Each record will contain:

- Alert ID
- Satellite ID
- Alert type
- Priority score
- Arrival time

Alerts with higher priority will be processed first. If two alerts have the same priority, the one that arrived earlier will be given preference.

## Primary Operations

- Insert new satellite alerts
- Retrieve the highest-priority alert
- Process and remove alerts
- Handle alerts with equal priorities
- Display pending alerts

## Performance Comparison

The three data structures will be compared based on:

- Execution time (ms)
- Peak memory usage (MB)
- Time complexity
- Space complexity
- Performance as the dataset size increases

Testing will be performed on 10,000, 25,000, 50,000 and 100,000 records, with over 10,000 mixed operations under identical conditions.

## Project Organization

| Folder | Purpose |
|--------|---------|
| src/ | Main program and data structure implementations |
| data_scripts/ | Dataset generation code |
| data/ | Satellite alert records |
| benchmarks/ | Performance results and graphs |
| report/ | Technical report |

## Development Environment

- Language: C++
- IDE: Visual Studio Code
- Version Control: Git and GitHub
- Interface: Command Line Interface (CLI)

## Beyond the Code

AstroSignal is not just about managing satellite alerts. It is about understanding how different data structures solve the same problem, why some perform better than others and how their efficiency changes when dealing with large amounts of data.

## Project Status

Currently under development. Implementation details, execution instructions and performance results will be added as the project progresses.

---

Developed as an individual semester project for the Data Structures course at the Institute of Space Technology.
