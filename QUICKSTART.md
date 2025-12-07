# 快速開始指南

## 重要說明

本專案使用 **C++ Array-based** 實作 BST 和 Hash Table，完全符合作業要求：
- ✅ 使用 array 來建立樹和 hash table（`std::vector`）
- ✅ 儲存 id, score 的 Entry 是兩種資料結構共享的
- ✅ 兩種資料結構是各自的 class（BST 和 HashTable）
- ✅ 相關的 function 定義在 class 內（insert 和 searchAVG）
- ✅ 測試的 n 值為 2^10, 2^11, ..., 2^20
- ✅ 參考 HW2 的風格：C++ 實作資料結構，Python 畫圖

---

## 第一步：編譯程式

### 確認環境

需要：
- **C++ 編譯器**（支援 C++11 或更新版本）
- **Python 3**（用於畫圖）
- **Python 套件**：pandas, matplotlib, seaborn, numpy

### 安裝 Python 套件

```bash
pip install -r requirements.txt
```

或手動安裝：
```bash
pip install pandas matplotlib seaborn numpy
```

### 編譯

```bash
# 方法 1：使用 Makefile（推薦）
make

# 方法 2：手動編譯
g++ -std=c++11 -Wall -Wextra -O2 main.cpp -o main
```

---

## 第二步：執行測試

```bash
# 方法 1：使用 Makefile
make run

# 方法 2：直接執行
./main
```

**執行時間預估**：
- 小規模測試（n ≤ 2^15）：約 1-2 分鐘
- 完整測試（n = 2^10 到 2^20）：約 5-15 分鐘（取決於電腦效能）

---

## 第三步：生成圖表

```bash
# 方法 1：使用 Makefile
make plot

# 方法 2：直接執行 Python
python3 plot_results.py
```

圖表會生成在 `plots/` 目錄：
- `chart1_insert_performance.png` - 插入效能比較
- `chart2_search_performance.png` - 搜尋效能比較

---

## 一鍵執行（測試+畫圖）

```bash
make test
```

等同於：
```bash
make run && make plot
```

---

## 預期輸出

### 1. 終端輸出

```
======================================================================
Data Structure Comparison: BST vs Hash Table
Array-based C++ Implementation
======================================================================

Functional Test
======================================================================

BST Test:
  ID 100 average: 87.67 (expected: 87.67)
  ID 200 average: 75.00 (expected: 75.00)
  ID 50 average: 95.00 (expected: 95.00)
  ID 999 average: -1.00 (expected: -1.00)
  Total nodes: 3

Hash Table Test:
  ID 100 average: 87.67 (expected: 87.67)
  ID 200 average: 75.00 (expected: 75.00)
  ID 50 average: 95.00 (expected: 95.00)
  ID 999 average: -1.00 (expected: -1.00)
  Total nodes: 3
  Load factor: 0.000003

Performance Test Parameters:
  n values: 2^10, 2^11, ..., 2^20
  Number of experiments per n: 10
  Number of searches per test: 1000

======================================================================
Running Performance Tests...
======================================================================

Testing n = 1024 (2^10)...
Testing n = 2048 (2^11)...
Testing n = 4096 (2^12)...
...
Testing n = 1048576 (2^20)...

======================================================================
Testing completed!
Results saved to 'results.csv'
Run 'python3 plot_results.py' to generate charts.
======================================================================
```

### 2. CSV 檔案（results.csv）

```csv
DataStructure,N,Run,InsertTime_us,SearchTime_ns
BST,1024,0,856.000000,234.567000
HashTable,1024,0,512.000000,123.456000
BST,1024,1,845.000000,235.678000
...
```

### 3. Python 畫圖輸出

```
Generating Chart 1: Insertion Time...
  Saved: plots/chart1_insert_performance.png
Generating Chart 2: Search Time...
  Saved: plots/chart2_search_performance.png

======================================================================
Summary Statistics
======================================================================

Insert Performance (microseconds):
...

Search Performance (nanoseconds):
...

Speedup Ratio (BST time / Hash Table time):
...

======================================================================
All plots have been saved to the 'plots' directory.
======================================================================
```

---

## 資料結構實作說明

### BST (Binary Search Tree)

```cpp
class BST {
private:
    std::vector<TreeNode> nodes;  // Array 儲存所有節點
    int rootIndex;                 // Root 的 index

public:
    void insert(int id, int score);
    double searchAVG(int id) const;
};
```

**關鍵特點**：
- 使用 `std::vector<TreeNode>` 作為 array
- 透過 `leftIndex` 和 `rightIndex` 連接節點（而非指標）
- 符合「用 array 來建立樹」的要求

### Hash Table

```cpp
class HashTable {
private:
    std::vector<int> table;       // Array of bucket heads
    std::vector<HashNode> nodes;  // Array 儲存 chaining 節點

public:
    void insert(int id, int score);
    double searchAVG(int id) const;
};
```

**關鍵特點**：
- 使用 `std::vector<int>` 作為 bucket array（固定大小 2^20）
- 使用 `std::vector<HashNode>` 儲存節點
- 透過 `nextIndex` 建立 chain（而非指標）
- Hash function: `h(id) = id % table_size`
- 符合「用 array 來建立 hash」的要求

### 共享的 Entry

```cpp
struct Entry {
    int id;
    std::vector<int> scores;

    Entry(int _id, int _score);
    void addScore(int score);
    double getAverage() const;
};
```

**關鍵特點**：
- BST 的 `TreeNode` 包含 `Entry`
- HashTable 的 `HashNode` 包含 `Entry`
- 符合「儲存 id, score 的 struct 是兩種資料結構共享的」要求

---

## 調整測試參數

### 如果執行時間太長

編輯 `main.cpp` 的 main 函數：

```cpp
// 原始版本：測試 2^10 到 2^20
for (int i = 10; i <= 20; i++) {
    nValues.push_back(1 << i);
}

// 快速版本：只測試 2^10 到 2^15
for (int i = 10; i <= 15; i++) {
    nValues.push_back(1 << i);
}
```

或減少實驗次數：
```cpp
int numExperiments = 10;  // 改成 5
```

---

## 常見問題

### Q1: 編譯錯誤 "error: 'to_string' is not a member of 'std'"
**答**：確保使用 C++11 或更新版本：
```bash
g++ -std=c++11 main.cpp -o main
```

### Q2: 找不到 g++ 編譯器？
**答**：

**macOS**：
```bash
xcode-select --install
```

**Ubuntu/Debian**：
```bash
sudo apt-get install g++
```

**Windows**：
- 安裝 MinGW 或 Visual Studio

### Q3: Python 找不到 pandas/matplotlib？
**答**：
```bash
pip install pandas matplotlib seaborn numpy
```

或使用 pip3：
```bash
pip3 install -r requirements.txt
```

### Q4: 程式跑很久怎麼辦？
**答**：
- n = 2^20 (一百萬筆資料) 需要較長時間
- 可以修改測試範圍（只測到 2^18）
- 或減少實驗次數（改成 5 次）

### Q5: results.csv 不存在？
**答**：
- 先執行 `./main` 或 `make run`
- 確保程式成功執行完畢
- 然後再執行 `python3 plot_results.py`

### Q6: 這真的是用 array 實作的嗎？
**答**：是的！
- C++ 的 `std::vector` 就是動態 array
- BST: `std::vector<TreeNode> nodes` 是 array
- HashTable: `std::vector<int> table` 和 `std::vector<HashNode> nodes` 都是 array
- 我們使用 index 而非指標來連接節點
- 這完全符合作業要求

---

## 檔案結構

```
HW3/
├── BST.h                           # BST 標頭檔
├── HashTable.h                     # Hash Table 標頭檔
├── main.cpp                        # 測試程式
├── Makefile                        # 編譯設定
├── plot_results.py                 # Python 畫圖腳本
├── requirements.txt                # Python 套件需求
├── README.md                       # 完整報告文件
├── QUICKSTART.md                   # 本文件
├── DOCUMENTATION_REFERENCES.md     # 文件參考
├── results.csv                     # 測試結果（執行後生成）
└── plots/                          # 圖表目錄（執行後生成）
    ├── chart1_insert_performance.png
    └── chart2_search_performance.png
```

---

## Makefile 指令總覽

```bash
make          # 編譯程式
make run      # 編譯並執行測試程式
make plot     # 從 results.csv 生成圖表
make test     # 執行測試並生成圖表
make clean    # 清理所有生成檔案
make help     # 顯示幫助訊息
```

---

## 報告撰寫建議

根據作業要求，報告應包含：

### 1. (10%) 函式庫說明
- 展示 BST 的 array-based 結構（nodes array, leftIndex, rightIndex）
- 展示 HashTable 的 array-based 結構（table array, nodes array, nextIndex）
- 說明為何這是 array-based 實作
- 可以直接使用 README.md 中的「實作說明」章節

### 2. (40%) 程式碼解釋
- 直接使用 README.md 的「程式碼解釋」章節
- 包含 4 個函數：
  - BST::insert (InsertBST)
  - BST::searchAVG (SearchAVGBST)
  - HashTable::insert (InsertHT)
  - HashTable::searchAVG (SearchAVGHT)
- 每個函數都有詳細的實作說明和時間複雜度分析

### 3. (40%) 兩張折線圖
- 執行程式後會自動生成在 `plots/` 目錄
- chart1_insert_performance.png: 插入效能比較
- chart2_search_performance.png: 搜尋效能比較
- X 軸：2^10, 2^11, ..., 2^20
- Y 軸：時間
- 兩條折線：BST vs Hash Table

### 4. (10%) 圖表解釋
- 直接使用 README.md 的「圖表解釋」章節
- 包含對兩張圖的詳細分析
- 解釋為何 Hash Table 比 BST 快
- 解釋時間複雜度的理論與實際

---

## 測試建議

### 階段 1：快速功能測試（1 分鐘）
修改 main.cpp，只測試 2^10：
```cpp
vector<int> nValues = {1024};  // 只測試一個 n
int numExperiments = 1;        // 只做一次
```

### 階段 2：小規模測試（2-3 分鐘）
```cpp
for (int i = 10; i <= 14; i++) {  // 2^10 到 2^14
    nValues.push_back(1 << i);
}
int numExperiments = 5;
```

### 階段 3：完整測試（10-15 分鐘）
```cpp
for (int i = 10; i <= 20; i++) {  // 2^10 到 2^20
    nValues.push_back(1 << i);
}
int numExperiments = 10;
```

---

## 與 HW2 的比較

### 相同點
- 使用 C++ 實作資料結構
- 使用 Python 畫圖
- 使用 Makefile 編譯
- 輸出 CSV 格式的結果
- 使用 seaborn/matplotlib 繪圖

### 不同點
- HW2: 比較 BST, AVL, Treap, Skip List
- HW3: 比較 BST vs Hash Table
- HW2: 測試 height
- HW3: 測試 insert/search time

---

祝順利完成作業！如有問題，請參考 README.md 的詳細說明。
