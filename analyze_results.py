# ============================================================
# Annabelle Marie Lozano
# Full Investigation for Emerging Caching Policies
# Experimental Data Analysis and Visualization
# ============================================================

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from pathlib import Path

# ============================================================
# Part 1: Configuration
# ============================================================

# Define project directory
PROJECT_DIR = Path(__file__).resolve().parent

# Define official experimental results directory
RESULTS_DIR = PROJECT_DIR / "results" / "20261209_133242"

# Define input dataset
DATA_FILE = RESULTS_DIR / "CombinedCacheResults.csv"

# Define output directory for generated figures
FIGURES_DIR = RESULTS_DIR / "figures"

# Create figures directory if it does not exist
FIGURES_DIR.mkdir(parents=True, exist_ok=True)

# Define caching policies
POLICIES = ["LRU", "LFU", "LIRS", "ARC", "CACHEUS"]

# Define experimental workloads
WORKLOADS = ["hm_1", "mds_0", "proj_0", "prxy_0"]

# Assign consistent colors to each caching policy
COLORS = {
    "LRU": "#64748b",
    "LFU": "#d97706",
    "LIRS": "#16a34a",
    "ARC": "#2563eb",
    "CACHEUS": "#9333ea"
}

# Assign distinct markers to each caching policy
MARKERS = {
    "LRU": "o",
    "LFU": "s",
    "LIRS": "^",
    "ARC": "D",
    "CACHEUS": "P"
}

# Configure figure appearance
plt.rcParams.update({
    "figure.figsize": (10, 6),
    "figure.dpi": 100,
    "savefig.dpi": 300,
    "font.size": 11,
    "axes.titlesize": 14,
    "axes.labelsize": 12,
    "legend.fontsize": 10,
    "lines.linewidth": 2,
    "lines.markersize": 6
})

print("Cache Policy Analysis Initialized")
print(f"Results directory: {RESULTS_DIR}")
print(f"Figures directory: {FIGURES_DIR}")

# ============================================================
# Part 2: Load and Validate Experimental Data
# ============================================================

# Verify that the combined dataset exists
if not DATA_FILE.exists():
    raise FileNotFoundError(f"Dataset not found: {DATA_FILE}")

# Load experimental results into a Pandas DataFrame
df = pd.read_csv(DATA_FILE)

# Display basic dataset information
print("\nLoading Experimental Data...")
print(f"Total records: {len(df)}")
print(f"Total columns: {len(df.columns)}")

# Define expected column names
required_columns = [
    "Workload",
    "Policy",
    "CacheSize",
    "calls",
    "hits",
    "hitRatio",
    "readHits",
    "readHitRatio",
    "writeHits",
    "writeHitRatio",
    "evictedDirtyPage",
    "RuntimeSeconds"
]

# Verify that all required columns exist
missing_columns = set(required_columns) - set(df.columns)

if missing_columns:
    raise ValueError(f"Missing columns: {missing_columns}")

# Verify the expected number of experiments
expected_experiments = len(POLICIES) * len(WORKLOADS) * 9

if len(df) != expected_experiments:
    raise ValueError(
        f"Expected {expected_experiments} records, "
        f"but found {len(df)}"
    )

# Check for missing values
if df[required_columns].isnull().any().any():
    raise ValueError("Dataset contains missing values.")

# Check for duplicate experimental configurations
if df.duplicated(
    subset=["Workload", "Policy", "CacheSize"]
).any():
    raise ValueError("Duplicate configurations detected.")

# Verify that all expected policies and workloads exist
if set(df["Policy"]) != set(POLICIES):
    raise ValueError("Unexpected caching policies detected.")

if set(df["Workload"]) != set(WORKLOADS):
    raise ValueError("Unexpected workloads detected.")

# Verify that each policy-workload pair has nine capacities
configuration_counts = df.groupby(
    ["Workload", "Policy"]
).size()

if not (configuration_counts == 9).all():
    raise ValueError("Incorrect number of cache capacities.")

# Verify that read hits and write hits equal total hits
if not (df["readHits"] + df["writeHits"] == df["hits"]).all():
    raise ValueError("Inconsistent cache hit counts.")

# Verify that hit counts do not exceed total accesses
if (df["hits"] > df["calls"]).any():
    raise ValueError("Cache hits exceed total accesses.")

# Verify positive cache capacities and request counts
if (df["CacheSize"] <= 0).any() or (df["calls"] <= 0).any():
    raise ValueError("Invalid cache capacity or request count.")

# Verify that hit ratios are between zero and one
if not df["hitRatio"].between(0, 1).all():
    raise ValueError("Invalid cache hit ratios.")

# Verify reported hit ratios against calculated hit ratios
calculated_ratios = df["hits"] / df["calls"]

if not np.allclose(
    df["hitRatio"],
    calculated_ratios,
    rtol=0,
    atol=1e-6
):
    raise ValueError("Reported hit ratios are inconsistent.")

# Verify consistent request counts within each workload
if not (df.groupby("Workload")["calls"].nunique() == 1).all():
    raise ValueError("Inconsistent workload request counts.")

# Verify nonnegative execution times
if (df["RuntimeSeconds"] < 0).any():
    raise ValueError("Invalid execution times.")

# Convert hit ratios into percentages for plotting
df["HitRatioPercent"] = df["hitRatio"] * 100
df["ReadHitRatioPercent"] = df["readHitRatio"] * 100
df["WriteHitRatioPercent"] = df["writeHitRatio"] * 100

# Sort experimental data by workload, policy, and cache size
df = df.sort_values(
    by=["Workload", "Policy", "CacheSize"]
).reset_index(drop=True)

# Display validation results
print("\nData Validation Successful!")
print(f"Validated experiments: {len(df)}")
print(f"Caching policies: {len(POLICIES)}")
print(f"Workloads: {len(WORKLOADS)}")

print("\nExperiments per Workload and Policy:")
print(pd.crosstab(df["Workload"], df["Policy"]))

print("\nCache References per Workload:")
print(df.groupby("Workload")["calls"].first())

print("\nAverage Hit Ratio by Policy (%):")
print(
    df.groupby("Policy")["HitRatioPercent"]
    .mean()
    .sort_values(ascending=False)
    .round(4)
) 

# ============================================================
# Part 3: Hit Ratio Comparison Graphs
# ============================================================

print("\nGenerating Hit Ratio Comparison Graphs...")

# Generate one graph for each workload
for workload in WORKLOADS:

    # Filter experimental data for the current workload
    workload_data = df[df["Workload"] == workload]

    # Create a new figure
    fig, ax = plt.subplots()

    # Plot each caching policy
    for policy in POLICIES:

        # Filter and sort data for the current policy
        policy_data = workload_data[
            workload_data["Policy"] == policy
        ].sort_values("CacheSize")

        # Plot hit ratio against cache capacity
        ax.plot(
            policy_data["CacheSize"],
            policy_data["HitRatioPercent"],
            label=policy,
            color=COLORS[policy],
            marker=MARKERS[policy]
        )

    # Configure graph title and axis labels
    ax.set_title(f"Cache Hit Ratio Comparison - {workload}")
    ax.set_xlabel("Cache Capacity (Entries)")
    ax.set_ylabel("Cache Hit Ratio (%)")

    # Use logarithmic scaling for cache capacity
    ax.set_xscale("log")

    # Set hit ratio limits
    ax.set_ylim(0, 105)

    # Add grid lines
    ax.grid(
        True,
        which="both",
        linestyle="--",
        alpha=0.3
    )

    # Add caching policy legend
    ax.legend(loc="lower right")

    # Adjust figure layout
    fig.tight_layout()

    # Define output filename
    output_file = FIGURES_DIR / f"{workload}_hit_ratio.png"

    # Save high-resolution figure
    fig.savefig(
        output_file,
        dpi=300,
        bbox_inches="tight"
    )

    # Close figure to release memory
    plt.close(fig)

    print(f"Saved: {output_file.name}")

print("Hit Ratio Comparison Graphs Completed!") 

# ============================================================
# Part 4: Dirty-Page Eviction Comparison Graphs
# ============================================================

print("\nGenerating Dirty-Page Eviction Graphs...")

# Generate one graph for each workload
for workload in WORKLOADS:

    # Filter data for the current workload
    workload_data = df[df["Workload"] == workload]

    # Create a new figure
    fig, ax = plt.subplots()

    # Plot each caching policy
    for policy in POLICIES:

        # Filter and sort data for the current policy
        policy_data = workload_data[
            workload_data["Policy"] == policy
        ].sort_values("CacheSize")

        # Plot dirty-page evictions against cache capacity
        ax.plot(
            policy_data["CacheSize"],
            policy_data["evictedDirtyPage"],
            label=policy,
            color=COLORS[policy],
            marker=MARKERS[policy]
        )

    # Configure graph title and axis labels
    ax.set_title(f"Dirty-Page Eviction Comparison - {workload}")
    ax.set_xlabel("Cache Capacity (Entries)")
    ax.set_ylabel("Number of Dirty-Page Evictions")

    # Use logarithmic scaling for cache capacity
    ax.set_xscale("log")

    # Start the vertical axis at zero
    ax.set_ylim(bottom=0)

    # Display eviction counts with comma separators
    ax.yaxis.set_major_formatter(
        plt.FuncFormatter(lambda x, pos: f"{x:,.0f}")
    )

    # Add grid lines
    ax.grid(
        True,
        which="both",
        linestyle="--",
        alpha=0.3
    )

    # Add caching policy legend
    ax.legend(loc="best")

    # Adjust figure layout
    fig.tight_layout()

    # Define output filename
    output_file = FIGURES_DIR / f"{workload}_dirty_evictions.png"

    # Save high-resolution figure
    fig.savefig(
        output_file,
        dpi=300,
        bbox_inches="tight"
    )

    # Close figure to release memory
    plt.close(fig)

    print(f"Saved: {output_file.name}")

print("Dirty-Page Eviction Graphs Completed!")

# ============================================================
# Part 5: Performance Summary Graphs
# ============================================================

print("\nGenerating Performance Summary Graphs...")


# ============================================================
# Part 5A: Average Hit Ratio by Workload
# ============================================================

# Calculate average hit ratio for each workload and policy
average_hit_ratio = df.pivot_table(
    index="Workload",
    columns="Policy",
    values="HitRatioPercent",
    aggfunc="mean"
)

# Maintain consistent workload and policy ordering
average_hit_ratio = average_hit_ratio.reindex(
    index=WORKLOADS,
    columns=POLICIES
)

# Define grouped bar positions
x = np.arange(len(WORKLOADS))
bar_width = 0.16

# Create figure
fig, ax = plt.subplots(figsize=(12, 6))

# Plot each caching policy
for i, policy in enumerate(POLICIES):

    ax.bar(
        x + (i - 2) * bar_width,
        average_hit_ratio[policy],
        width=bar_width,
        label=policy,
        color=COLORS[policy]
    )

# Configure graph
ax.set_title("Average Cache Hit Ratio by Workload")
ax.set_xlabel("Workload")
ax.set_ylabel("Average Cache Hit Ratio (%)")

ax.set_xticks(x)
ax.set_xticklabels(WORKLOADS)

ax.set_ylim(0, 100)

ax.grid(
    axis="y",
    linestyle="--",
    alpha=0.3
)

ax.set_axisbelow(True)
ax.legend(loc="upper right", ncol=5)

fig.tight_layout()

# Save figure
output_file = FIGURES_DIR / "average_hit_ratio_by_workload.png"

fig.savefig(
    output_file,
    dpi=300,
    bbox_inches="tight"
)

plt.close(fig)

print(f"Saved: {output_file.name}")

# ============================================================
# Part 5B: Average Runtime by Policy
# ============================================================

# Calculate average runtime for each caching policy
average_runtime = (
    df.groupby("Policy")["RuntimeSeconds"]
    .mean()
    .reindex(POLICIES)
)

# Create figure
fig, ax = plt.subplots()

# Generate bar graph
bars = ax.bar(
    POLICIES,
    average_runtime.values,
    color=[COLORS[policy] for policy in POLICIES],
    width=0.6
)

# Add numerical values above each bar
ax.bar_label(
    bars,
    fmt="%.2f s",
    padding=4
)

# Configure graph
ax.set_title("Average Simulator Runtime by Cache Policy")
ax.set_xlabel("Caching Policy")
ax.set_ylabel("Average Runtime (Seconds)")

ax.set_ylim(
    0,
    average_runtime.max() * 1.20
)

ax.grid(
    axis="y",
    linestyle="--",
    alpha=0.3
)

ax.set_axisbelow(True)

fig.tight_layout()

# Save figure
output_file = FIGURES_DIR / "average_runtime_by_policy.png"

fig.savefig(
    output_file,
    dpi=300,
    bbox_inches="tight"
)

plt.close(fig)

print(f"Saved: {output_file.name}")

# ============================================================
# Part 5C: Hit Ratio Improvement Relative to LRU
# ============================================================

# Define implemented policies excluding the baseline
comparison_policies = [
    policy for policy in POLICIES
    if policy != "LRU"
]

# Calculate improvement relative to LRU
improvement = average_hit_ratio[
    comparison_policies
].subtract(
    average_hit_ratio["LRU"],
    axis=0
)

# Define grouped bar positions
x = np.arange(len(WORKLOADS))
bar_width = 0.19

# Create figure
fig, ax = plt.subplots(figsize=(12, 6))

# Plot improvement for each implemented policy
for i, policy in enumerate(comparison_policies):

    ax.bar(
        x + (i - 1.5) * bar_width,
        improvement[policy],
        width=bar_width,
        label=policy,
        color=COLORS[policy]
    )

# Add horizontal baseline representing LRU
ax.axhline(
    y=0,
    color=COLORS["LRU"],
    linewidth=1.5,
    linestyle="--"
)

# Configure graph
ax.set_title("Average Hit Ratio Improvement Relative to LRU")
ax.set_xlabel("Workload")
ax.set_ylabel("Hit Ratio Improvement (Percentage Points)")

ax.set_xticks(x)
ax.set_xticklabels(WORKLOADS)

ax.grid(
    axis="y",
    linestyle="--",
    alpha=0.3
)

ax.set_axisbelow(True)
ax.legend(loc="best")

fig.tight_layout()

# Save figure
output_file = FIGURES_DIR / "hit_ratio_improvement_vs_lru.png"

fig.savefig(
    output_file,
    dpi=300,
    bbox_inches="tight"
)

plt.close(fig)

print(f"Saved: {output_file.name}")

print("Performance Summary Graphs Completed!")
