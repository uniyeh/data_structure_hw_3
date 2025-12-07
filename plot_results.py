import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

# --- Configuration ---
CSV_FILE = 'results.csv'
OUTPUT_DIR = 'plots'
PLOT_FORMAT = 'png'

# --- Main plotting logic ---
def main():
    # Check if CSV file exists
    if not os.path.exists(CSV_FILE):
        print(f"Error: '{CSV_FILE}' not found. Please run the C++ program first.")
        print("Run: make run")
        return

    # Create output directory
    if not os.path.exists(OUTPUT_DIR):
        os.makedirs(OUTPUT_DIR)
        print(f"Created directory: '{OUTPUT_DIR}'")

    # Load and process data
    df = pd.read_csv(CSV_FILE)

    # Calculate the mean of the runs for each (DataStructure, N) group
    avg_df = df.groupby(['DataStructure', 'N']).mean().reset_index()

    # 準備 x 軸標籤 (2^10, 2^11, ...)
    n_values = sorted(avg_df['N'].unique())
    n_labels = [f"2^{int(np.log2(n))}" for n in n_values]

    # --- Plot 1: Insertion Time vs. N ---
    print("Generating Chart 1: Insertion Time...")
    plt.figure(figsize=(12, 8))

    for ds in avg_df['DataStructure'].unique():
        data = avg_df[avg_df['DataStructure'] == ds]
        plt.plot(data['N'], data['InsertTime_us'], marker='o', markersize=10,
                linewidth=2.5, label=ds)

    plt.title('Insert Performance: BST vs Hash Table', fontsize=18, fontweight='bold', pad=20)
    plt.xlabel('Number of Insertions (n)', fontsize=14, fontweight='bold')
    plt.ylabel('Average Insert Time (microseconds)', fontsize=14, fontweight='bold')

    # 設定 x 軸為 log scale
    plt.xscale('log', base=2)
    plt.xticks(n_values, n_labels, rotation=45)

    # 圖例
    plt.legend(title='Data Structure', fontsize=12, title_fontsize=13, loc='upper left')

    plt.grid(True, alpha=0.3, linestyle='--')
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, f'chart1_insert_performance.{PLOT_FORMAT}'), dpi=300, bbox_inches='tight')
    print(f"  Saved: {OUTPUT_DIR}/chart1_insert_performance.{PLOT_FORMAT}")
    plt.close()

    # --- Plot 2: Search Time vs. N ---
    print("Generating Chart 2: Search Time...")
    plt.figure(figsize=(12, 8))

    for ds in avg_df['DataStructure'].unique():
        data = avg_df[avg_df['DataStructure'] == ds]
        plt.plot(data['N'], data['SearchTime_ns'], marker='o', markersize=10,
                linewidth=2.5, label=ds)

    plt.title('Search Performance: BST vs Hash Table', fontsize=18, fontweight='bold', pad=20)
    plt.xlabel('Dataset Size (n)', fontsize=14, fontweight='bold')
    plt.ylabel('Average Search Time (nanoseconds)', fontsize=14, fontweight='bold')

    # 設定 x 軸為 log scale
    plt.xscale('log', base=2)
    plt.xticks(n_values, n_labels, rotation=45)

    # 圖例
    plt.legend(title='Data Structure', fontsize=12, title_fontsize=13, loc='upper left')

    plt.grid(True, alpha=0.3, linestyle='--')
    plt.tight_layout()
    plt.savefig(os.path.join(OUTPUT_DIR, f'chart2_search_performance.{PLOT_FORMAT}'), dpi=300, bbox_inches='tight')
    print(f"  Saved: {OUTPUT_DIR}/chart2_search_performance.{PLOT_FORMAT}")
    plt.close()

    # --- Print Summary Statistics ---
    print("\n" + "="*70)
    print("Summary Statistics")
    print("="*70)

    print("\nInsert Performance (microseconds):")
    insert_summary = avg_df.pivot(index='N', columns='DataStructure', values='InsertTime_us')
    print(insert_summary.to_string())

    print("\nSearch Performance (nanoseconds):")
    search_summary = avg_df.pivot(index='N', columns='DataStructure', values='SearchTime_ns')
    print(search_summary.to_string())

    # Calculate speedup ratios
    print("\nSpeedup Ratio (BST time / Hash Table time):")
    bst_data = avg_df[avg_df['DataStructure'] == 'BST'].set_index('N')
    ht_data = avg_df[avg_df['DataStructure'] == 'HashTable'].set_index('N')

    if not bst_data.empty and not ht_data.empty:
        print("\nInsert Speedup:")
        insert_ratio = bst_data['InsertTime_us'] / ht_data['InsertTime_us']
        for n, ratio in insert_ratio.items():
            print(f"  n=2^{int(np.log2(n))}: {ratio:.2f}x")

        print("\nSearch Speedup:")
        search_ratio = bst_data['SearchTime_ns'] / ht_data['SearchTime_ns']
        for n, ratio in search_ratio.items():
            print(f"  n=2^{int(np.log2(n))}: {ratio:.2f}x")

    print("\n" + "="*70)
    print("All plots have been saved to the '{}' directory.".format(OUTPUT_DIR))
    print("="*70)

if __name__ == '__main__':
    main()
