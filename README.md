# EEDG 6304 – Graduate Computer Architecture

### Programming Project: Full Investigation for Emerging Caching Policies

**University of Texas at Dallas**  
**Semester:** Fall 2026  
**Language:** C++11

---

## Table of Contents

- [Project Overview](#project-overview)
- [Introduction and Objectives](#introduction-and-objectives)
- [Caching Policies](#caching-policies)
- [Project Requirements](#project-requirements)
- [Development Environment](#development-environment)
- [Dataset Setup](#dataset-setup)
- [Compilation](#compilation)
- [Running the Simulation](#running-the-simulation)
- [Experimental Results](#experimental-results)
- [Submission Requirements](#submission-requirements)
- [References](#references)

---

## Project Overview

This is a semester-long programming project assigned in graduate-level Computer Architecture (EEDG 6304).

The project focuses on implementing, simulating, and evaluating different caching policies. A simulation framework is provided with an existing Least Recently Used (LRU) implementation. Students are expected to extend this framework by implementing four additional caching policies and evaluating their performance across different storage I/O workloads.

## Introduction and Objectives

### Purpose

To implement and evaluate emerging caching policies and investigate their performance trade-offs across different workloads and cache sizes.

### Learning Outcomes

- Understand the core principles of caching and memory hierarchy.
- Apply theoretical knowledge to practical caching policy design.
- Evaluate performance metrics using benchmarks and simulation tools.
- Analyze the advantages, disadvantages, and performance trade-offs of different caching policies.

---

## Caching Policies

| Policy | Full Name | Requirement |
| :--- | :--- | :--- |
| LRU | Least Recently Used | Provided baseline |
| LFU | Least Frequently Used | Required implementation |
| LIRS | Low Inter-reference Recency Set | Required implementation |
| ARC | Adaptive Replacement Cache | Required implementation |
| CACHEUS | Cache Replacement with Multiple Experts | Required implementation |

The provided LRU implementation serves as a reference for the structure and integration of the four required caching policies.

## Project Requirements

- Implement LFU, LIRS, ARC, and CACHEUS using the provided C++ simulation framework.
- Evaluate each caching policy using at least four storage I/O workloads.
- Vary the cache size to investigate its impact on performance.
- Collect and compare experimental performance metrics.
- Analyze the results and explain the observed performance differences.
- Identify the workload conditions under which each caching policy performs best.

---

## Development Environment

### Requirements

- Visual Studio Code
- C++ compiler with C++11 support
- GNU Make
- Terminal or command-line interface
- Git (optional, for version control)

### Environment Setup

Follow the official Visual Studio Code documentation to configure the C++ development environment:

[Getting Started with C++ in Visual Studio Code](https://code.visualstudio.com/docs/languages/cpp)

### macOS SDK Compatibility

If compilation fails due to linker incompatibility with the macOS 27.0 SDK, and the macOS 26.5 SDK is installed, run:

```bash
export SDKROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
```

This configuration was used successfully on an Apple Silicon Mac.

The environment variable applies only to the current terminal session.

---

## Dataset Setup

The project uses Microsoft Research (MSR) storage I/O traces to evaluate caching policy performance.

### Provided Workloads

| File | Description |
| :--- | :--- |
| `hm_1.csv.gz` | Compressed full workload |
| `hm_1.csv` | Extracted full workload |
| `hm_1_short.csv` | Shortened workload for testing and debugging |

### Extracting the Dataset

The full `hm_1.csv` workload is stored in a compressed format (`hm_1.csv.gz`) due to GitHub's file size limitations.

Open a terminal in the project directory and run:

```bash
gunzip -k hm_1.csv.gz
```

The `-k` option preserves the original compressed file while extracting `hm_1.csv` into the same directory.

The `hm_1_short.csv` dataset is already uncompressed and does not require additional setup.

### Additional Workloads

Additional MSR storage I/O workloads can be downloaded from the following repository:

[SNIA I/O Trace Repository](https://iotta.snia.org/traces/block-io/388)

At least four workloads must be evaluated for each required caching policy.

Full, uncompressed workload datasets should be stored locally rather than committed to the GitHub repository.

---

## Compilation

Navigate to the project directory and compile the source code using the provided makefile:

```bash
make
```

To force a complete rebuild of the project, run:

```bash
make -B
```

### Example Compilation Output

The original LRU framework produces the following compilation output:

```text
g++ -c -o main.o main.cpp -std=c++11
g++ -c -o lru.o lru.cpp -std=c++11
rm -f cache
g++ -std=c++11 -o cache main.o lru.o
```

Successful compilation generates the `cache` executable.

---

## Running the Simulation

### Command Syntax

```bash
./cache -m <policy> -f <trace_type> -i <filename> -s <cache_size>
```

### Command-Line Arguments

| Argument | Description |
| :--- | :--- |
| `-m` | Caching policy |
| `-f` | Trace format (1 = TPC-H, 2 = MSR) |
| `-i` | Input workload filename |
| `-s` | Cache capacity in entries |

### Example 1: Short Workload

Run the LRU caching policy using the shortened workload with a cache capacity of one entry:

```bash
./cache -m LRU -f 2 -i hm_1_short.csv -s 1
```

### Example 2: Full Workload

Run the LRU caching policy using the full workload with a cache capacity of 54 entries:

```bash
./cache -m LRU -f 2 -i hm_1.csv -s 54
```

### Automated Experiments

The provided `runExp.sh` Bash script is intended to automate simulations across different workloads, caching policies, and cache sizes.

After configuring the script for the implemented caching policies and available workloads, run:

```bash
bash runExp.sh
```

---

## Experimental Results

Simulation results are automatically appended to:

```text
ExperimentalResult.txt
```

### Performance Metrics

| Metric | Description |
| :--- | :--- |
| Total Calls | Total number of cache accesses |
| Cache Hits | Number of successful cache accesses |
| Hit Ratio | Cache hits divided by total calls |
| Read Hits | Number of successful read accesses |
| Read Hit Ratio | Read hits divided by total calls |
| Write Hits | Number of successful write accesses |
| Write Hit Ratio | Write hits divided by total calls |
| Evicted Dirty Pages | Number of modified pages evicted from the cache |

### Baseline Verification

The original LRU implementation was successfully compiled and tested using `hm_1_short.csv` with a cache capacity of one entry.

| Metric | Result |
| :--- | ---: |
| Total Calls | 57,619 |
| Cache Hits | 1 |
| Read Hits | 0 |
| Write Hits | 1 |
| Evicted Dirty Pages | 13,205 |

These results match the experimental results provided with the original project framework.

---

## Submission Requirements

### 1. Source Code

Complete source code containing the implementations of all four required caching policies:

- LFU
- LIRS
- ARC
- CACHEUS

### 2. Project Report

The final report must include:

- Background and explanation of each caching policy.
- Implementation methodology.
- Description of the selected workloads.
- Experimental results across different cache sizes.
- Performance comparisons between caching policies.
- Analysis and explanation of the observed results.
- Summary of the advantages, disadvantages, and suitable workload conditions for each caching policy.

---

## References

1. Jiang, S., and Zhang, X. (2002).  
   [LIRS: An Efficient Low Inter-reference Recency Set Replacement Policy to Improve Buffer Cache Performance](https://ranger.uta.edu/~sjiang/pubs/papers/jiang02_LIRS.pdf)

2. [Adaptive Replacement Cache (ARC)](https://en.wikipedia.org/wiki/Adaptive_replacement_cache)

3. Megiddo, N., and Modha, D. S. (2003).  
   [ARC: A Self-Tuning, Low Overhead Replacement Cache](https://www.usenix.org/conference/fast-03/arc-self-tuning-low-overhead-replacement-cache)

4. [CACHEUS: Learning Cache Replacement with Multiple Experts](https://www.usenix.org/conference/fast21/presentation/rodriguez)

5. [SNIA I/O Trace Repository](https://iotta.snia.org/traces/block-io/388)

6. [Visual Studio Code – C++ Documentation](https://code.visualstudio.com/docs/languages/cpp)
