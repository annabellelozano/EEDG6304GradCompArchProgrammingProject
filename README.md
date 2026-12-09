# EEDG 6304 – Graduate Computer Architecture

## Full Investigation for Emerging Caching Policies

**Author:** Annabelle Marie Lozano  
**University:** The University of Texas at Dallas  
**Semester:** Fall 2026  
**Languages:** C++11, Python, Bash  

---

## Table of Contents

- [Project Overview](#project-overview)
- [Project Objectives](#project-objectives)
- [Caching Policies](#caching-policies)
- [Repository Structure](#repository-structure)
- [Development Environment](#development-environment)
- [Dataset Setup](#dataset-setup)
- [Compilation](#compilation)
- [Running the Simulator](#running-the-simulator)
- [Automated Experiments](#automated-experiments)
- [Experimental Configuration](#experimental-configuration)
- [Performance Metrics](#performance-metrics)
- [Validation and Testing](#validation-and-testing)
- [Data Analysis](#data-analysis)
- [Experimental Results](#experimental-results)
- [Implementation Limitations](#implementation-limitations)
- [Conclusion](#conclusion)
- [References](#references)

---

## Project Overview

This semester-long programming project was completed for 
EEDG 6304 – Graduate Computer Architecture at the University 
of Texas at Dallas.

The project investigates the performance of emerging cache 
replacement policies across different storage I/O workloads 
and cache capacities.

The provided C++ simulation framework includes an existing 
Least Recently Used (LRU) implementation. The framework was 
extended to support four additional caching policies:

- Least Frequently Used (LFU)
- Low Inter-reference Recency Set (LIRS)
- Adaptive Replacement Cache (ARC)
- CACHEUS

All five policies were evaluated using four full Microsoft 
Research (MSR) Cambridge storage I/O workloads and nine 
cache capacities per workload.

### Project Summary

| Component | Result |
| :--- | ---: |
| Provided baseline policies | 1 |
| Implemented caching policies | 4 |
| Total evaluated policies | 5 |
| Full storage I/O workloads | 4 |
| Cache capacities per workload | 9 |
| Pilot experiments | 5 |
| Official experiments | 180 |
| Total simulated cache references | 3,042,309,060 |
| Generated experimental figures | 11 |
| Official experiment batch runtime | 44 min 41 sec |

---

## Project Objectives

- Understand the core principles of caching and memory hierarchy.
- Implement emerging cache replacement algorithms in C++.
- Investigate recency-based, frequency-based, and adaptive 
  cache replacement strategies.
- Evaluate caching policies using real storage I/O workloads.
- Analyze the relationship between cache capacity and performance.
- Compare cache hit ratios, dirty-page evictions, and simulator 
  execution times.
- Investigate performance anomalies and implementation trade-offs.
- Develop a reproducible experimental and data analysis workflow.

---

## Caching Policies

| Policy | Full Name | Replacement Strategy | Status |
| :--- | :--- | :--- | :--- |
| LRU | Least Recently Used | Recency-based | Provided baseline |
| LFU | Least Frequently Used | Frequency-based | Implemented |
| LIRS | Low Inter-reference Recency Set | Inter-reference recency | Implemented |
| ARC | Adaptive Replacement Cache | Adaptive recency and reuse | Implemented |
| CACHEUS | Learning Cache Replacement with CACHEUS | Adaptive multi-expert learning | Implemented |

### LRU

LRU evicts the resident page that has not been accessed for 
the longest period of time. The original framework 
implementation serves as the experimental baseline.

### LFU

LFU evicts the resident page with the lowest access frequency.

The implementation uses frequency buckets, hash maps, and 
linked lists. When multiple pages have the same minimum 
frequency, the least recently used page within that frequency 
bucket is selected for eviction.

### LIRS

LIRS distinguishes between Low Inter-reference Recency (LIR) 
and High Inter-reference Recency (HIR) pages.

The implementation maintains a recency stack, a resident HIR 
queue, and non-resident page history. Page promotion, demotion, 
and stack pruning are used to manage replacement decisions.

### ARC

ARC dynamically balances recently accessed pages and pages 
that have demonstrated repeated reuse.

The implementation maintains four lists:

- T1: Recently accessed resident pages
- T2: Resident pages with repeated accesses
- B1: Non-resident history associated with T1
- B2: Non-resident history associated with T2

An adaptive target parameter is adjusted in response to 
accesses to the non-resident history lists.

### CACHEUS

CACHEUS uses multiple replacement experts and an adaptive 
learning mechanism to make cache replacement decisions.

The implemented experts are:

- **SR-LRU:** Scan-Resistant Least Recently Used
- **CR-LFU:** Churn-Resistant Least Frequently Used

The implementation maintains expert weights, eviction 
histories, adaptive cache partitions, and a dynamic learning 
rate.

A fixed random seed of 42 is used to support repeatable 
experiments within the same computing environment.

The implementation follows the main architectural concepts 
of CACHEUS, with implementation-specific differences 
documented in the limitations section.

---

## Repository Structure

The following directory tree highlights the primary source 
files, experimental scripts, validation workloads, and results.

```text
EEDG6304GradCompArchProgrammingProject/
|
|-- main.cpp
|-- makefile
|
|-- lru.cpp
|-- lru.h
|-- lfu.cpp
|-- lfu.h
|-- lirs.cpp
|-- lirs.h
|-- arc.cpp
|-- arc.h
|-- cacheus.cpp
|-- cacheus.h
|
|-- hm_1.csv.gz
|-- hm_1_short.csv
|
|-- lfu_anomaly_test.csv
|-- lirs_validation_test.csv
|-- arc_validation_test.csv
|-- cacheus_validation_test.csv
|
|-- runExp_original.sh
|-- runExp_pilot.sh
|-- runExp.sh
|
|-- analyze_results.py
|-- requirements.txt
|
|-- workloads/
|   |-- hm_1.csv
|   |-- mds_0.csv
|   |-- proj_0.csv
|   |-- prxy_0.csv
|
|-- results/
|   |-- 20261209_122447/
|   |   |-- ExperimentalResult.txt
|   |   |-- Runtime.csv
|   |   |-- Individual experiment logs
|   |
|   |-- 20261209_133242/
|       |-- ExperimentalResult.txt
|       |-- Runtime.csv
|       |-- CombinedCacheResults.csv
|       |-- Individual experiment logs
|       |-- figures/
|
|-- .gitignore
|-- README.md
```

The `workloads/` directory is maintained locally and is not 
included in the GitHub repository because of dataset size.

Temporary testing files, Python environments, and newly 
generated compiled files are excluded through `.gitignore`.

---

## Development Environment

### Software Requirements

- C++ compiler supporting C++11
- GNU Make
- Bash
- Python 3.9 or a compatible Python environment
- Git
- Visual Studio Code (optional)

### Experimental Environment

The project was developed and evaluated on an Apple Silicon 
Mac using Visual Studio Code and a terminal-based workflow.

The Python analysis environment used:

| Software | Version |
| :--- | :--- |
| Python | 3.9.6 |
| pandas | 2.3.3 |
| NumPy | 2.0.2 |
| Matplotlib | 3.9.4 |

Additional Python dependencies are listed in 
`requirements.txt`.

### Clone the Repository

```bash
git clone https://github.com/annabellelozano/EEDG6304GradCompArchProgrammingProject.git

cd EEDG6304GradCompArchProgrammingProject
```

### Python Environment Setup

Create and activate a virtual environment:

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Install the recorded Python dependencies:

```bash
python -m pip install -r requirements.txt
```

Verify the primary analysis packages:

```bash
python -c "import pandas; import numpy; import matplotlib; print('Python dependencies installed')"
```

### macOS SDK Compatibility

During development, a linker compatibility issue was 
encountered with the macOS 27.0 SDK.

On systems experiencing the same issue, where the macOS 
26.5 SDK is installed, the following workaround can be used:

```bash
export SDKROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
```

This environment variable applies only to the current 
terminal session.

This workaround is not required on systems that compile 
successfully with their default SDK.

---

## Dataset Setup

### Dataset Source

The experimental workloads were obtained from the Microsoft 
Research Cambridge storage I/O trace collection available 
through the SNIA I/O Trace Repository.

[SNIA I/O Trace Repository](https://iotta.snia.org/traces/block-io/388)

### Selected Experimental Workloads

| Workload | Trace Records | Simulated Cache References |
| :--- | ---: | ---: |
| hm_1 | 609,311 | 2,310,293 |
| mds_0 | 1,211,034 | 2,905,405 |
| proj_0 | 4,224,524 | 40,254,477 |
| prxy_0 | 12,518,968 | 22,136,693 |
| **Total** | **18,563,337** | **67,606,868** |

The number of simulated cache references exceeds the number 
of trace records because individual storage requests can 
span multiple 4096-byte reference units.

All official experiments use the full workloads rather than 
the shortened testing dataset.

### Included Testing Dataset

The repository includes:

| File | Description |
| :--- | :--- |
| hm_1.csv.gz | Compressed full hm_1 workload |
| hm_1_short.csv | Shortened workload for testing |

### Prepare the Full Workloads

Create the local workload directory:

```bash
mkdir -p workloads
```

Copy and extract the included compressed workload:

```bash
cp hm_1.csv.gz workloads/
gunzip -k workloads/hm_1.csv.gz
```

Download the remaining MSR workloads from the SNIA I/O Trace 
Repository.

After obtaining the compressed workload files, place them 
inside `workloads/` and extract them:

```bash
gunzip -k workloads/mds_0.csv.gz
gunzip -k workloads/proj_0.csv.gz
gunzip -k workloads/prxy_0.csv.gz
```

The required uncompressed files are:

```text
workloads/hm_1.csv
workloads/mds_0.csv
workloads/proj_0.csv
workloads/prxy_0.csv
```

The `-k` option preserves the compressed files.

The additional `prn_1` workload was downloaded during 
development but was not included in the official 
experimental configuration.

### Trace Format

The MSR workloads contain seven comma-separated fields:

| Field | Description |
| ---: | :--- |
| 1 | Timestamp |
| 2 | Hostname |
| 3 | Disk number |
| 4 | Read or write operation |
| 5 | Byte offset |
| 6 | Request size in bytes |
| 7 | Response time |

The original framework's MSR trace parsing and reference 
generation methodology were retained to ensure consistent 
input processing across all five caching policies.

---

## Compilation

Compile the complete simulator from the project directory:

```bash
make clean
make
```

Alternatively, force recompilation:

```bash
make -B
```

The makefile compiles the following source files:

```text
main.cpp
lru.cpp
lfu.cpp
lirs.cpp
arc.cpp
cacheus.cpp
```

Successful compilation generates the executable:

```text
cache
```

A clean rebuild is recommended after modifying source or 
header files.

---

## Running the Simulator

### Command Syntax

```bash
./cache -m <policy> -f <trace_type> -i <filename> -s <cache_size>
```

### Command-Line Arguments

| Argument | Description |
| :--- | :--- |
| -m | Replacement policy: LRU, LFU, LIRS, ARC, or CACHEUS |
| -f | Trace format: 1 = TPC-H, 2 = MSR |
| -i | Input workload filename |
| -s | Cache capacity in entries |

All official experiments use MSR trace format (`-f 2`).

The cache capacity argument (`-s`) should appear last 
to remain compatible with the provided argument parser.

### Example: Shortened Workload

```bash
./cache -m LRU -f 2 -i hm_1_short.csv -s 54
```

### Example: LFU

```bash
./cache -m LFU -f 2 -i hm_1_short.csv -s 54
```

### Example: LIRS

```bash
./cache -m LIRS -f 2 -i hm_1_short.csv -s 54
```

### Example: ARC

```bash
./cache -m ARC -f 2 -i hm_1_short.csv -s 54
```

### Example: CACHEUS

```bash
./cache -m CACHEUS -f 2 -i hm_1_short.csv -s 54
```

### Example: Full Workload

```bash
./cache -m CACHEUS -f 2 -i workloads/hm_1.csv -s 54
```

When the simulator is executed directly, its results are 
appended to `ExperimentalResult.txt` in the current 
working directory.

---

## Automated Experiments

Three experimental scripts are maintained in the repository.

| Script | Purpose |
| :--- | :--- |
| runExp_original.sh | Preserved original framework script |
| runExp_pilot.sh | Five preliminary experiments |
| runExp.sh | Complete 180-experiment evaluation |

### Pilot Experiments

The pilot experiment evaluates all five caching policies 
using the full `hm_1` workload with a cache capacity of 
54 entries.

Compile the simulator and execute:

```bash
make clean
make
bash runExp_pilot.sh
```

Total pilot experiments:

```text
5 policies x 1 workload x 1 cache capacity = 5
```

### Official Experiments

Execute the complete experimental configuration:

```bash
bash runExp.sh
```

Total official experiments:

```text
5 policies x 4 workloads x 9 cache capacities = 180
```

Both scripts verify that the simulator executable and 
required workloads are available before beginning.

The scripts do not automatically compile the simulator.

### Experimental Output

Each experimental batch creates a timestamped directory:

```text
results/YYYYMMDD_HHMMSS/
```

Each directory contains:

- `ExperimentalResult.txt`
- `Runtime.csv`
- Individual experiment logs

Individual logs follow the naming convention:

```text
<workload>_<policy>_<cache_size>.log
```

For example:

```text
hm_1_CACHEUS_54.log
```

The scripts use `/usr/bin/time -p` to measure elapsed 
simulator execution time.

The official experimental batch completed all 180 
configurations in 2,681 seconds, approximately 
44 minutes and 41 seconds.

Execution time will vary depending on the computing 
environment.

---

## Experimental Configuration

The cache capacities were selected from the original 
simulation framework's experimental configuration.

Cache capacities are measured in entries.

| Workload | Cache Capacities |
| :--- | :--- |
| hm_1 | 54, 272, 544, 2720, 5440, 10881, 21762, 43523, 48964 |
| mds_0 | 703, 3514, 7028, 35142, 70284, 140568, 281137, 562274, 632558 |
| proj_0 | 826, 4129, 8257, 41286, 82572, 165143, 330286, 660573, 743144 |
| prxy_0 | 243, 1215, 2430, 12148, 24295, 48590, 97180, 194360, 218655 |

Each policy is evaluated using the same workload and 
cache capacity combinations.

Each experimental configuration begins with a newly 
initialized cache.

---

## Performance Metrics

| Metric | Description |
| :--- | :--- |
| calls | Total simulated cache references |
| hits | Total cache hits |
| hitRatio | Cache hits divided by total references |
| readHits | Successful read references |
| readHitRatio | Read hits divided by total references |
| writeHits | Successful write references |
| writeHitRatio | Write hits divided by total references |
| evictedDirtyPage | Number of modified resident pages evicted |
| RuntimeSeconds | Elapsed simulator execution time |

### Cache Hit Ratio

```text
Hit Ratio (%) = (Cache Hits / Total References) x 100
```

### Hit Ratio Improvement

```text
Improvement = Policy Hit Ratio (%) - LRU Hit Ratio (%)
```

Improvement is reported in percentage points.

### Dirty-Page Evictions

Dirty-page evictions represent modified pages removed 
from the simulated cache.

This metric provides an indication of potential writeback 
traffic but does not directly measure physical storage 
writes.

### Read and Write Hit Ratios

The original framework calculates both read and write hit 
ratios using total cache references as the denominator.

Therefore, these metrics represent contributions to the 
overall hit ratio rather than conditional hit rates for 
read-only or write-only references.

### Simulator Runtime

Runtime represents elapsed execution time of the software 
simulator, including trace processing and replacement 
policy operations.

It does not represent physical cache access latency.

---

## Validation and Testing

The implementations were evaluated using shortened 
workloads, controlled synthetic reference sequences, 
source-code inspection, and regression testing.

### Baseline Verification

The provided LRU implementation was evaluated using 
`hm_1_short.csv` with a cache capacity of one entry.

```bash
./cache -m LRU -f 2 -i hm_1_short.csv -s 1
```

| Metric | Result |
| :--- | ---: |
| Total references | 57,619 |
| Cache hits | 1 |
| Read hits | 0 |
| Write hits | 1 |
| Dirty-page evictions | 13,205 |

The four implemented policies also reproduced these 
baseline results at a cache capacity of one entry.

### LFU Validation

A controlled workload was created to investigate 
non-monotonic LFU performance.

```bash
./cache -m LFU -f 2 -i lfu_anomaly_test.csv -s 2
./cache -m LFU -f 2 -i lfu_anomaly_test.csv -s 3
```

The same workload was evaluated using LRU:

```bash
./cache -m LRU -f 2 -i lfu_anomaly_test.csv -s 2
./cache -m LRU -f 2 -i lfu_anomaly_test.csv -s 3
```

| Policy | Cache Capacity | References | Hits | Hit Ratio |
| :--- | ---: | ---: | ---: | ---: |
| LFU | 2 | 10 | 4 | 40% |
| LFU | 3 | 10 | 3 | 30% |
| LRU | 2 | 10 | 5 | 50% |
| LRU | 3 | 10 | 5 | 50% |

The controlled workload demonstrates that the implemented 
LFU policy can exhibit a lower hit ratio when cache 
capacity increases.

### LIRS Validation

```bash
./cache -m LIRS -f 2 -i lirs_validation_test.csv -s 3
```

| Metric | Expected | Observed |
| :--- | ---: | ---: |
| References | 8 | 8 |
| Hits | 2 | 2 |
| Read hits | 2 | 2 |
| Write hits | 0 | 0 |
| Dirty-page evictions | 1 | 1 |

The workload exercises page promotion, demotion, 
non-resident history, and dirty-page eviction behavior.

### ARC Validation

```bash
./cache -m ARC -f 2 -i arc_validation_test.csv -s 2
```

| Metric | Expected | Observed |
| :--- | ---: | ---: |
| References | 8 | 8 |
| Hits | 3 | 3 |
| Read hits | 3 | 3 |
| Write hits | 0 | 0 |
| Dirty-page evictions | 1 | 1 |

The workload exercises resident reuse, ghost history 
accesses, adaptive replacement, and dirty-page eviction.

### CACHEUS Validation

```bash
./cache -m CACHEUS -f 2 -i cacheus_validation_test.csv -s 4
```

The same command was executed twice to evaluate 
reproducibility.

| Metric | Run 1 | Run 2 |
| :--- | ---: | ---: |
| References | 16 | 16 |
| Hits | 4 | 4 |
| Read hits | 4 | 4 |
| Write hits | 0 | 0 |
| Dirty-page evictions | 0 | 0 |
| SR-LRU evictions | 3 | 3 |
| CR-LFU evictions | 2 | 2 |
| Agreed evictions | 3 | 3 |
| SR-LRU history hits | 3 | 3 |
| CR-LFU history hits | 1 | 1 |
| Final SR-LRU weight | 0.235518 | 0.235518 |
| Final CR-LFU weight | 0.764482 | 0.764482 |
| Final learning rate | 0.735881 | 0.735881 |
| Learning rate evaluations | 4 | 4 |

Both runs produced identical results and matched the 
previous regression test.

The final expert weights also satisfy the normalization 
condition:

```text
0.235518 + 0.764482 = 1.000000
```

These tests provide evidence of functional correctness 
and repeatability for the selected reference sequences. 
They do not constitute exhaustive verification of every 
possible cache state or exact research-paper conformance.

---

## Data Analysis

The official experimental results are stored in:

```text
results/20261209_133242/
```

### Experimental Data Files

| File | Description |
| :--- | :--- |
| ExperimentalResult.txt | Raw simulator performance results |
| Runtime.csv | Execution times for all configurations |
| CombinedCacheResults.csv | Combined performance and runtime dataset |
| *.log | Individual experiment output |
| figures/ | Generated experimental figures |

The combined dataset contains 180 experimental records 
and 12 columns.

### Python Analysis

The `analyze_results.py` script uses pandas, NumPy, and 
Matplotlib to validate, process, summarize, and visualize 
the experimental results.

Activate the Python environment:

```bash
source .venv/bin/activate
```

Execute the analysis:

```bash
python analyze_results.py
```

The script is configured to analyze the completed official 
experimental dataset.

To analyze a new experimental batch, prepare a combined 
CSV using the same column structure and update 
`RESULTS_DIR` in `analyze_results.py` to reference the 
new timestamped results directory.

### Data Validation

The analysis workflow verifies:

- Expected experimental record count
- Missing values
- Duplicate experimental configurations
- Expected number of configurations per workload and policy
- Consistent reference counts across each workload
- Positive cache capacities and reference counts
- Cache hits not exceeding total references
- Consistency between total, read, and write hits
- Valid overall hit ratios
- Consistency between reported and calculated hit ratios
- Non-negative simulator execution times

### Generated Figures

The analysis script generates 11 figures:

| Figure | Description |
| :--- | :--- |
| hm_1_hit_ratio.png | hm_1 hit ratio comparison |
| mds_0_hit_ratio.png | mds_0 hit ratio comparison |
| proj_0_hit_ratio.png | proj_0 hit ratio comparison |
| prxy_0_hit_ratio.png | prxy_0 hit ratio comparison |
| hm_1_dirty_evictions.png | hm_1 dirty-page evictions |
| mds_0_dirty_evictions.png | mds_0 dirty-page evictions |
| proj_0_dirty_evictions.png | proj_0 dirty-page evictions |
| prxy_0_dirty_evictions.png | prxy_0 dirty-page evictions |
| average_hit_ratio_by_workload.png | Average workload performance |
| average_runtime_by_policy.png | Average simulator execution time |
| hit_ratio_improvement_vs_lru.png | Improvement relative to LRU |

All figures are saved as PNG images at 300 DPI.

---

## Experimental Results

### Overall Performance Summary

| Policy | Average Hit Ratio | Improvement vs. LRU | Average Runtime |
| :--- | ---: | ---: | ---: |
| LRU | 65.18% | Baseline | 7.53 s |
| LFU | 58.66% | -6.52 pp | 15.01 s |
| LIRS | 69.40% | +4.21 pp | 16.12 s |
| ARC | 67.61% | +2.42 pp | 13.54 s |
| CACHEUS | **69.57%** | **+4.38 pp** | 22.23 s |

Each average represents an unweighted arithmetic mean 
across the 36 experimental configurations for the 
corresponding policy.

### Average Hit Ratio by Workload

| Workload | LRU | LFU | LIRS | ARC | CACHEUS |
| :--- | ---: | ---: | ---: | ---: | ---: |
| hm_1 | 68.99% | 62.74% | 72.22% | 71.35% | **73.65%** |
| mds_0 | 61.01% | 61.00% | 62.88% | 62.63% | **62.98%** |
| proj_0 | 61.82% | 46.87% | **66.94%** | 65.14% | 66.39% |
| prxy_0 | 68.92% | 64.03% | **75.55%** | 71.30% | 75.25% |

![Average Hit Ratio by Workload](results/20261209_133242/figures/average_hit_ratio_by_workload.png)

CACHEUS achieved the highest overall average hit ratio, 
while LIRS achieved comparable performance with a lower 
average simulator execution time.

### Hit Ratio Comparisons

<details>
<summary>hm_1</summary>

![hm_1 Hit Ratio](results/20261209_133242/figures/hm_1_hit_ratio.png)

</details>

<details>
<summary>mds_0</summary>

![mds_0 Hit Ratio](results/20261209_133242/figures/mds_0_hit_ratio.png)

</details>

<details>
<summary>proj_0</summary>

![proj_0 Hit Ratio](results/20261209_133242/figures/proj_0_hit_ratio.png)

</details>

<details>
<summary>prxy_0</summary>

![prxy_0 Hit Ratio](results/20261209_133242/figures/prxy_0_hit_ratio.png)

</details>

### Dirty-Page Eviction Comparisons

<details>
<summary>hm_1</summary>

![hm_1 Dirty Evictions](results/20261209_133242/figures/hm_1_dirty_evictions.png)

</details>

<details>
<summary>mds_0</summary>

![mds_0 Dirty Evictions](results/20261209_133242/figures/mds_0_dirty_evictions.png)

</details>

<details>
<summary>proj_0</summary>

![proj_0 Dirty Evictions](results/20261209_133242/figures/proj_0_dirty_evictions.png)

</details>

<details>
<summary>prxy_0</summary>

![prxy_0 Dirty Evictions](results/20261209_133242/figures/prxy_0_dirty_evictions.png)

</details>

### Simulator Runtime Comparison

![Average Runtime by Policy](results/20261209_133242/figures/average_runtime_by_policy.png)

LRU achieved the lowest average simulator execution time.

CACHEUS achieved the highest average hit ratio but also 
required the highest average execution time.

LIRS achieved an average hit ratio approximately 0.17 
percentage points below CACHEUS while requiring 
approximately 27.5% less average execution time.

### Hit Ratio Improvement Relative to LRU

![Hit Ratio Improvement](results/20261209_133242/figures/hit_ratio_improvement_vs_lru.png)

LIRS, ARC, and CACHEUS achieved higher overall average 
hit ratios than the provided LRU baseline.

LFU achieved a lower overall average hit ratio than LRU 
for the selected experimental configurations.

### LFU Performance Anomaly

During evaluation of the `proj_0` workload, LFU exhibited 
a non-monotonic change in performance.

| Cache Capacity | Hit Ratio | Cache Hits | Dirty-Page Evictions |
| ---: | ---: | ---: | ---: |
| 165,143 | 81.11820% | 32,653,718 | 6,095,892 |
| 330,286 | 80.33240% | 32,337,399 | 7,159,440 |

Increasing the cache capacity resulted in:

- A decrease of approximately 0.786 percentage points 
  in hit ratio.
- 316,319 fewer cache hits.
- 1,063,548 additional dirty-page evictions.

A controlled synthetic workload reproduced the general 
phenomenon of non-monotonic LFU performance.

The implemented LFU policy does not guarantee the stack 
inclusion property. Resident frequency retention and 
changes in eviction history can therefore produce 
different cache contents at different capacities.

The controlled test demonstrates that such behavior is 
possible, but does not independently establish the exact 
cause of the anomaly within the full `proj_0` workload.

---

## Implementation Limitations

### Algorithm Implementations

The implemented policies were integrated into the provided 
C++ framework and evaluated through functional tests.

Exact equivalence to every detail of the original research 
implementations has not been established.

### LFU

The LFU implementation maintains frequencies for resident 
pages and resets the frequency when an evicted page is 
subsequently reinserted.

No frequency aging or decay mechanism is implemented. 
Consequently, historically popular pages may remain 
resident after their access frequency decreases.

### LIRS

The LIRS implementation maintains non-resident page 
history within its recency stack.

No independent explicit upper bound is imposed on this 
history. Metadata memory consumption may therefore vary 
with workload behavior.

### ARC

The ARC implementation uses integer-valued cache 
partition targets and integer arithmetic for adaptive 
target adjustments.

This may introduce rounding differences compared with 
implementations using fractional adaptive targets.

### CACHEUS

The CACHEUS implementation incorporates SR-LRU, CR-LFU, 
expert weights, eviction histories, and adaptive 
learning-rate updates.

Implementation-specific limitations include:

- Use of a fixed random seed.
- Ordered-set frequency tracking with logarithmic 
  insertion and removal overhead.
- Implementation-specific adaptive partition management.
- Learning-rate updates performed before processing the 
  current reference, which affects the first learning 
  interval boundary.
- Differences in learning-rate bounds, reset behavior, 
  and expert selection handling relative to the 
  published algorithm.

The CACHEUS implementation passed controlled regression 
and reproducibility tests, but exact reference 
implementation equivalence has not been established.

### Trace Processing

The original simulation framework's reference generation 
method was preserved.

The framework generates references using the request's 
byte offset and increments of 4096 bytes, with the number 
of references determined by the rounded-up request size.

This approach does not explicitly normalize all offsets 
to aligned physical page boundaries.

The same processing methodology is applied consistently 
across all evaluated policies.

### Experimental Scope

- Four storage I/O workloads were evaluated.
- Nine cache capacities were evaluated per workload.
- Each official configuration was executed once.
- CACHEUS was evaluated using one fixed random seed.
- Runtime measurements depend on the host environment.
- Policy metadata memory consumption was not measured.
- Dirty-page evictions do not include a final flush of 
  all remaining resident dirty pages.
- Overall averages weight experimental configurations 
  equally rather than weighting them by reference count.

These limitations should be considered when interpreting 
the experimental comparisons.

---

## Conclusion

This project implemented and evaluated four emerging 
cache replacement policies alongside the provided LRU 
baseline.

A total of 180 official experiments were completed across 
four full storage I/O workloads and nine cache capacities 
per workload.

CACHEUS achieved the highest overall average hit ratio 
of 69.57%, followed closely by LIRS at 69.40%.

LIRS demonstrated a favorable balance between cache hit 
ratio and simulator execution time, while ARC improved 
average hit ratio relative to LRU with lower execution 
time than LIRS and CACHEUS.

The provided LRU baseline achieved the lowest average 
simulator execution time.

LFU demonstrated workload-dependent performance and 
exhibited non-monotonic behavior in the `proj_0` workload, 
highlighting the limitations of replacement decisions 
based exclusively on resident access frequency.

The results demonstrate that cache replacement 
effectiveness depends on workload behavior, cache 
capacity, replacement strategy, and implementation 
overhead.

No single policy should be assumed to provide optimal 
performance under every workload condition.

---

## References

1. Jiang, S., and Zhang, X. (2002).  
   [LIRS: An Efficient Low Inter-reference Recency Set Replacement Policy to Improve Buffer Cache Performance](https://ranger.uta.edu/~sjiang/pubs/papers/jiang02_LIRS.pdf).  
   ACM SIGMETRICS.

2. Megiddo, N., and Modha, D. S. (2003).  
   [ARC: A Self-Tuning, Low Overhead Replacement Cache](https://www.usenix.org/conference/fast-03/arc-self-tuning-low-overhead-replacement-cache).  
   USENIX Conference on File and Storage Technologies (FAST).

3. Rodriguez, L. V., Yusuf, F., Lyons, S., Paz, E., 
   Rangaswami, R., Liu, J., Zhao, M., and Narasimhan, G. 
   (2021).  
   [Learning Cache Replacement with CACHEUS](https://www.usenix.org/conference/fast21/presentation/rodriguez).  
   19th USENIX Conference on File and Storage Technologies 
   (FAST 21), pp. 341–354.

4. [CACHEUS Research Code Repository](https://github.com/sylab/cacheus).

5. [SNIA I/O Trace Repository](https://iotta.snia.org/traces/block-io/388).

6. [Visual Studio Code – C++ Documentation](https://code.visualstudio.com/docs/languages/cpp).

---

**Annabelle Marie Lozano**  
EEDG 6304 – Graduate Computer Architecture  
The University of Texas at Dallas  
Fall 2026