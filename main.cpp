#include <iostream>
#include <fstream>
#include <random>
#include <chrono>
#include <vector>
#include <iomanip>
#include "BST.h"
#include "HashTable.h"

using namespace std;
using namespace std::chrono;

// ============================================================================
// 隨機數據生成
// ============================================================================

struct TestData {
    int id;
    int score;
};

vector<TestData> generateRandomData(int n, unsigned int seed) {
    vector<TestData> data;
    data.reserve(n);

    mt19937 rng(seed);
    uniform_int_distribution<int> idDist(1, 1 << 20);    // id ~ UNI(1, 2^20)
    uniform_int_distribution<int> scoreDist(0, 100);     // score ~ UNI(0, 100)

    for (int i = 0; i < n; i++) {
        data.push_back({idDist(rng), scoreDist(rng)});
    }

    return data;
}

// ============================================================================
// 效能測試函數
// ============================================================================

struct TestResult {
    string dataStructure;
    int n;
    int run;
    double insertTime_us;    // 微秒
    double searchTime_ns;    // 奈秒
};

TestResult testBST(int n, int run, int numSearches = 1000) {
    TestResult result;
    result.dataStructure = "BST";
    result.n = n;
    result.run = run;

    // 生成測試數據
    auto data = generateRandomData(n, 42 + run);

    // 測試插入時間
    BST bst;
    auto startInsert = high_resolution_clock::now();
    for (const auto& d : data) {
        bst.insert(d.id, d.score);
    }
    auto endInsert = high_resolution_clock::now();
    result.insertTime_us = duration_cast<microseconds>(endInsert - startInsert).count();

    // 測試搜尋時間
    mt19937 rng(1000 + run);
    uniform_int_distribution<int> searchDist(1, 1 << 20);

    auto startSearch = high_resolution_clock::now();
    for (int i = 0; i < numSearches; i++) {
        int searchId = searchDist(rng);
        volatile double avg = bst.searchAVG(searchId);  // volatile 防止優化
        (void)avg;  // 避免 unused variable 警告
    }
    auto endSearch = high_resolution_clock::now();
    double totalSearchTime_ns = duration_cast<nanoseconds>(endSearch - startSearch).count();
    result.searchTime_ns = totalSearchTime_ns / numSearches;  // 平均單次搜尋時間

    return result;
}

TestResult testHashTable(int n, int run, int numSearches = 1000) {
    TestResult result;
    result.dataStructure = "HashTable";
    result.n = n;
    result.run = run;

    // 生成測試數據
    auto data = generateRandomData(n, 42 + run);

    // 測試插入時間
    HashTable ht;
    auto startInsert = high_resolution_clock::now();
    for (const auto& d : data) {
        ht.insert(d.id, d.score);
    }
    auto endInsert = high_resolution_clock::now();
    result.insertTime_us = duration_cast<microseconds>(endInsert - startInsert).count();

    // 測試搜尋時間
    mt19937 rng(1000 + run);
    uniform_int_distribution<int> searchDist(1, 1 << 20);

    auto startSearch = high_resolution_clock::now();
    for (int i = 0; i < numSearches; i++) {
        int searchId = searchDist(rng);
        volatile double avg = ht.searchAVG(searchId);
        (void)avg;
    }
    auto endSearch = high_resolution_clock::now();
    double totalSearchTime_ns = duration_cast<nanoseconds>(endSearch - startSearch).count();
    result.searchTime_ns = totalSearchTime_ns / numSearches;

    return result;
}

// ============================================================================
// 功能測試
// ============================================================================

void functionalTest() {
    cout << "======================================================================\n";
    cout << "Functional Test\n";
    cout << "======================================================================\n\n";

    // 測試 BST
    BST bst;
    bst.insert(100, 85);
    bst.insert(100, 90);
    bst.insert(200, 75);
    bst.insert(100, 88);
    bst.insert(50, 95);

    cout << "BST Test:\n";
    cout << "  ID 100 average: " << bst.searchAVG(100) << " (expected: 87.67)\n";
    cout << "  ID 200 average: " << bst.searchAVG(200) << " (expected: 75.00)\n";
    cout << "  ID 50 average: " << bst.searchAVG(50) << " (expected: 95.00)\n";
    cout << "  ID 999 average: " << bst.searchAVG(999) << " (expected: -1.00)\n";
    cout << "  Total nodes: " << bst.size() << "\n\n";

    // 測試 Hash Table
    HashTable ht;
    ht.insert(100, 85);
    ht.insert(100, 90);
    ht.insert(200, 75);
    ht.insert(100, 88);
    ht.insert(50, 95);

    cout << "Hash Table Test:\n";
    cout << "  ID 100 average: " << ht.searchAVG(100) << " (expected: 87.67)\n";
    cout << "  ID 200 average: " << ht.searchAVG(200) << " (expected: 75.00)\n";
    cout << "  ID 50 average: " << ht.searchAVG(50) << " (expected: 95.00)\n";
    cout << "  ID 999 average: " << ht.searchAVG(999) << " (expected: -1.00)\n";
    cout << "  Total nodes: " << ht.size() << "\n";
    cout << "  Load factor: " << fixed << setprecision(6) << ht.getLoadFactor() << "\n\n";
}

// ============================================================================
// 主程式
// ============================================================================

int main() {
    cout << "======================================================================\n";
    cout << "Data Structure Comparison: BST vs Hash Table\n";
    cout << "C++ Standard Library Implementation\n";
    cout << "  BST: std::map (Red-Black Tree)\n";
    cout << "  Hash Table: std::unordered_map\n";
    cout << "======================================================================\n\n";

    // 功能測試
    functionalTest();

    // 效能測試參數
    vector<int> nValues;
    for (int i = 10; i <= 20; i++) {
        nValues.push_back(1 << i);  // 2^10 到 2^20
    }
    int numExperiments = 10;
    int numSearches = 1000;

    cout << "Performance Test Parameters:\n";
    cout << "  n values: 2^10, 2^11, ..., 2^20\n";
    cout << "  Number of experiments per n: " << numExperiments << "\n";
    cout << "  Number of searches per test: " << numSearches << "\n\n";

    // 開啟 CSV 檔案
    ofstream csvFile("results.csv");
    csvFile << "DataStructure,N,Run,InsertTime_us,SearchTime_ns\n";

    // 執行測試
    cout << "======================================================================\n";
    cout << "Running Performance Tests...\n";
    cout << "======================================================================\n\n";

    for (int n : nValues) {
        cout << "Testing n = " << n << " (2^" << __builtin_ctz(n) << ")...\n";

        for (int run = 0; run < numExperiments; run++) {
            // 測試 BST
            auto bstResult = testBST(n, run, numSearches);
            csvFile << bstResult.dataStructure << ","
                   << bstResult.n << ","
                   << bstResult.run << ","
                   << bstResult.insertTime_us << ","
                   << bstResult.searchTime_ns << "\n";

            // 測試 Hash Table
            auto htResult = testHashTable(n, run, numSearches);
            csvFile << htResult.dataStructure << ","
                   << htResult.n << ","
                   << htResult.run << ","
                   << htResult.insertTime_us << ","
                   << htResult.searchTime_ns << "\n";
        }
    }

    csvFile.close();

    cout << "\n======================================================================\n";
    cout << "Testing completed!\n";
    cout << "Results saved to 'results.csv'\n";
    cout << "Run 'python3 plot_results.py' to generate charts.\n";
    cout << "======================================================================\n";

    return 0;
}
