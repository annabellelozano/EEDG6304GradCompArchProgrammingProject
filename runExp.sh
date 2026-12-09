#!/bin/bash

# ========================================
# Annabelle Marie Lozano
# Full Investigation for Emerging Caching Policies
# ========================================

set -e

# Run from the project directory
cd "$(dirname "$0")"

PROJECT_DIR="$PWD"

# ========================================
# Experimental Configuration
# ========================================

policies=(LRU LFU LIRS ARC CACHEUS)

workloads=(hm_1 mds_0 proj_0 prxy_0)

# Original framework cache capacities
hm_1_sizes=(54 272 544 2720 5440 10881 21762 43523 48964)

mds_0_sizes=(703 3514 7028 35142 70284 140568 281137 562274 632558)

proj_0_sizes=(826 4129 8257 41286 82572 165143 330286 660573 743144)

prxy_0_sizes=(243 1215 2430 12148 24295 48590 97180 194360 218655)

# ========================================
# Verify Required Files
# ========================================

if [ ! -x ./cache ]; then
    echo "ERROR: Simulator not found. Run make first."
    exit 1
fi

for workload in "${workloads[@]}"
do
    if [ ! -r "workloads/${workload}.csv" ]; then
        echo "ERROR: Missing workload: ${workload}.csv"
        exit 1
    fi
done

# ========================================
# Results Directory
# ========================================

timestamp=$(date +"%Y%m%d_%H%M%S")
RESULT_DIR="$PROJECT_DIR/results/$timestamp"

mkdir -p "$RESULT_DIR"

# Separate official results from preliminary tests
cd "$RESULT_DIR"

touch ExperimentalResult.txt

echo "Workload,Policy,CacheSize,RuntimeSeconds" > Runtime.csv

# ========================================
# Run Experiments
# ========================================

total_experiments=180
completed=0
start_time=$(date +%s)

echo "========================================"
echo "Starting Cache Policy Experiments"
echo "Total experiments: $total_experiments"
echo "Results directory: $RESULT_DIR"
echo "========================================"

for workload in "${workloads[@]}"
do

    case "$workload" in
        hm_1)
            sizes=("${hm_1_sizes[@]}")
            ;;
        mds_0)
            sizes=("${mds_0_sizes[@]}")
            ;;
        proj_0)
            sizes=("${proj_0_sizes[@]}")
            ;;
        prxy_0)
            sizes=("${prxy_0_sizes[@]}")
            ;;
    esac

    echo ""
    echo "========================================"
    echo "Workload: $workload"
    echo "========================================"

    for policy in "${policies[@]}"
    do

        for csize in "${sizes[@]}"
        do

            echo ""
            echo "Experiment $((completed + 1))/$total_experiments"
            echo "Workload: $workload"
            echo "Policy: $policy"
            echo "Cache size: $csize"

            # Run simulator and save terminal output
            {
                /usr/bin/time -p \
                    "$PROJECT_DIR/cache" \
                    -m "$policy" \
                    -f 2 \
                    -i "../../workloads/${workload}.csv" \
                    -s "$csize"
            } > "${workload}_${policy}_${csize}.log" 2>&1

            # Display the saved output
            cat "${workload}_${policy}_${csize}.log"

            # Extract elapsed runtime
            runtime=$(awk '/^real / {print $2}' \
                "${workload}_${policy}_${csize}.log")

            echo "$workload,$policy,$csize,$runtime" >> Runtime.csv

            completed=$((completed + 1))

            echo "Progress: $completed/$total_experiments"

        done

    done

done

# ========================================
# Final Summary
# ========================================

end_time=$(date +%s)
elapsed=$((end_time - start_time))

echo ""
echo "========================================"
echo "All experiments completed!"
echo "Completed: $completed/$total_experiments"
echo "Total runtime: $elapsed seconds"
echo "Results saved in: $RESULT_DIR"
echo "========================================"
