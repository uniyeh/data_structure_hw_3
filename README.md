# 資料結構作業3：BST vs Hash Table 效能比較
## Array-based C++ Implementation

## 專案概述

本專案比較兩種資料結構的效能：
- **Binary Search Tree (BST)** - 使用 array-based 實作
- **Hash Table** - 使用 array-based 實作 with chaining

參考 HW2 的風格，使用 C++ 實作資料結構，Python 繪製圖表。

## 專案結構

```
HW3/
├── BST.h            # Binary Search Tree 標頭檔
├── HashTable.h      # Hash Table 標頭檔
├── main.cpp         # 測試程式
├── Makefile         # 編譯設定
├── plot_results.py  # Python 繪圖腳本
├── README.md        # 本文件
├── QUICKSTART.md    # 快速開始指南
└── results.csv      # 測試結果（執行後生成）
```

## 特色

### 1. Array-based 實作

**BST (Binary Search Tree)**：
```cpp
class BST {
private:
    std::vector<TreeNode> nodes;  // Array 儲存所有節點
    int rootIndex;                 // Root 的 index

    // 使用 leftIndex, rightIndex 連接節點
};
```

**Hash Table**：
```cpp
class HashTable {
private:
    std::vector<int> table;       // Array of bucket heads
    std::vector<HashNode> nodes;  // Array 儲存 chaining 節點

    // 使用 nextIndex 建立 chain
};
```

### 2. 共享的資料結構

```cpp
struct Entry {
    int id;
    std::vector<int> scores;  // 存儲所有 scores

    void addScore(int score);
    double getAverage() const;
};
```

- BST 的 `TreeNode` 包含 `Entry`
- HashTable 的 `HashNode` 包含 `Entry`
- 符合作業要求：共享的 struct

### 3. 實作的函數

每個資料結構都實作以下方法：

#### BST
- `insert(int id, int score)` - InsertBST
- `searchAVG(int id)` - SearchAVGBST
- `size()` - 取得節點數量
- `clear()` - 清空樹

#### Hash Table
- `insert(int id, int score)` - InsertHT
- `searchAVG(int id)` - SearchAVGHT
- `size()` - 取得節點數量
- `getLoadFactor()` - 取得 load factor
- `clear()` - 清空 hash table

## 編譯與執行

### 方法 1：使用 Makefile（推薦）

```bash
# 編譯
make

# 執行測試程式
make run

# 生成圖表
make plot

# 一鍵測試+畫圖
make test

# 清理
make clean
```

### 方法 2：手動編譯

```bash
# 編譯
g++ -std=c++11 -Wall -Wextra -O2 main.cpp -o main

# 執行
./main

# 畫圖
python3 plot_results.py
```

## 測試參數

- **n 值**：2^10, 2^11, 2^12, ..., 2^20（共 11 個測試點）
- **重複實驗次數**：每個 n 重複 10 次，取平均
- **搜尋次數**：每次測試執行 1000 次搜尋
- **資料分布**：
  - id ~ Uniform(1, 2^20)
  - score ~ Uniform(0, 100)

## 輸出結果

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
  ...

Performance Test Parameters:
  n values: 2^10, 2^11, ..., 2^20
  Number of experiments per n: 10
  Number of searches per test: 1000

======================================================================
Running Performance Tests...
======================================================================

Testing n = 1024 (2^10)...
Testing n = 2048 (2^11)...
...

======================================================================
Testing completed!
Results saved to 'results.csv'
Run 'python3 plot_results.py' to generate charts.
======================================================================
```

### 2. CSV 檔案（results.csv）

```csv
DataStructure,N,Run,InsertTime_us,SearchTime_ns
BST,1024,0,1234.5,567.8
HashTable,1024,0,890.1,234.5
...
```

### 3. 圖表（自動生成）

執行 `python3 plot_results.py` 後，會在 `plots/` 目錄生成：

- `chart1_insert_performance.png` - 插入效能比較
- `chart2_search_performance.png` - 搜尋效能比較

## 實作說明

### (10%) Array-based 實作證明

#### BST 結構

```
nodes array (動態成長):
Index: [0]         [1]         [2]         [3]
       TreeNode    TreeNode    TreeNode    TreeNode
       id=50       id=30       id=70       id=20
       left=1      left=3      left=-1     left=-1
       right=2     right=-1    right=-1    right=-1

對應的樹狀結構：
        50 (index 0)
       /  \
     30    70
    /
   20
```

**證明**：
- 使用 `std::vector<TreeNode> nodes` 作為 array
- 透過 `leftIndex` 和 `rightIndex` 連接節點（而非指標）
- 所有節點儲存在連續的 array 中

#### Hash Table 結構

```
table array (固定大小 2^20):
Index: [0]  [1]  [2]  ...  [100]  ...
       -1   3    -1   ...   0     ...

nodes array (動態成長):
Index: [0]         [1]         [2]         [3]
       HashNode    HashNode    HashNode    HashNode
       id=100      id=200      id=300      id=101
       next=2      next=-1     next=-1     next=1

Bucket 100 的 chain: 100 → 300 → end
Bucket 1 的 chain: 101 → 200 → end
```

**證明**：
- 使用 `std::vector<int> table` 作為 bucket array
- 使用 `std::vector<HashNode> nodes` 儲存節點
- 透過 `nextIndex` 建立 chain（而非指標）
- Hash function: `h(id) = id % table_size`

### (40%) 程式碼解釋

#### 1. BST::insert (InsertBST)

```cpp
void insert(int id, int score) {
    if (rootIndex == -1) {
        // 樹為空，創建 root
        nodes.push_back(TreeNode(id, score));
        rootIndex = 0;
    } else {
        insertRecursive(rootIndex, id, score);
    }
}

void insertRecursive(int currentIndex, int id, int score) {
    TreeNode& currentNode = nodes[currentIndex];

    if (id == currentNode.entry.id) {
        // ID 已存在，加入 score
        currentNode.entry.addScore(score);
    } else if (id < currentNode.entry.id) {
        // 往左子樹
        if (currentNode.leftIndex == -1) {
            nodes.push_back(TreeNode(id, score));
            currentNode.leftIndex = nodes.size() - 1;
        } else {
            insertRecursive(currentNode.leftIndex, id, score);
        }
    } else {
        // 往右子樹（對稱處理）
    }
}
```

**時間複雜度**：O(h)，h 為樹高
- 平衡時：O(log n)
- 最壞情況：O(n)（退化成鏈）

**關鍵操作**：
- `nodes.push_back()` - 將新節點加入 array
- `leftIndex = nodes.size() - 1` - 設定子節點 index
- 使用遞迴維護 BST 性質

#### 2. BST::searchAVG (SearchAVGBST)

```cpp
double searchAVG(int id) const {
    if (rootIndex == -1) return -1.0;
    return searchRecursive(rootIndex, id);
}

double searchRecursive(int currentIndex, int id) const {
    if (currentIndex == -1) return -1.0;

    const TreeNode& currentNode = nodes[currentIndex];

    if (id == currentNode.entry.id) {
        return currentNode.entry.getAverage();
    } else if (id < currentNode.entry.id) {
        return searchRecursive(currentNode.leftIndex, id);
    } else {
        return searchRecursive(currentNode.rightIndex, id);
    }
}
```

**時間複雜度**：O(h)
- 利用 BST 性質進行二元搜尋
- 每次比較排除一半搜尋空間

#### 3. HashTable::insert (InsertHT)

```cpp
void insert(int id, int score) {
    int bucketIndex = hashFunction(id);  // h(id) = id % tableSize
    int headIndex = table[bucketIndex];

    // 搜尋 chain 中是否已有此 id
    int currentIndex = headIndex;
    while (currentIndex != -1) {
        HashNode& currentNode = nodes[currentIndex];
        if (currentNode.entry.id == id) {
            currentNode.entry.addScore(score);
            return;
        }
        currentIndex = currentNode.nextIndex;
    }

    // 沒找到，創建新節點並加入 chain 開頭
    nodes.push_back(HashNode(id, score));
    int newNodeIndex = nodes.size() - 1;
    nodes[newNodeIndex].nextIndex = headIndex;
    table[bucketIndex] = newNodeIndex;
}
```

**時間複雜度**：
- 平均：O(1 + α)，α 為 load factor
- 最壞：O(n)（所有元素在同一個 bucket）

**關鍵操作**：
- Hash function 計算 bucket index
- Head insertion 加入 chain
- 線性搜尋 chain 檢查重複

#### 4. HashTable::searchAVG (SearchAVGHT)

```cpp
double searchAVG(int id) const {
    int bucketIndex = hashFunction(id);
    int currentIndex = table[bucketIndex];

    // 在 chain 中搜尋
    while (currentIndex != -1) {
        const HashNode& currentNode = nodes[currentIndex];
        if (currentNode.entry.id == id) {
            return currentNode.entry.getAverage();
        }
        currentIndex = currentNode.nextIndex;
    }

    return -1.0;  // 沒找到
}
```

**時間複雜度**：
- 平均：O(1 + α)
- Hash 計算：O(1)
- 搜尋 chain：O(α)

### (40%) 兩張折線圖

圖表會自動生成在 `plots/` 目錄：

#### 圖1：Insert Performance
- X 軸：n 值（2^10 到 2^20）
- Y 軸：插入時間（微秒）
- 兩條折線：BST vs Hash Table

#### 圖2：Search Performance
- X 軸：資料集大小
- Y 軸：平均搜尋時間（奈秒）
- 兩條折線：BST vs Hash Table

### (10%) 圖表解釋

#### 圖1 解釋：插入效能

**預期結果**：
- **Hash Table**：接近線性成長（斜率接近常數）
- **BST**：略微向上彎曲（因為 log n 增長）

**原因**：
- Hash Table：每次插入 O(1) → 總時間 O(n)
- BST：每次插入 O(log n) → 總時間 O(n log n)

#### 圖2 解釋：搜尋效能

**預期結果**：
- **Hash Table**：幾乎水平（不隨 n 變化）
- **BST**：緩慢增長（對數增長）

**原因**：
- Hash Table：O(1) 平均搜尋，與 n 無關
- BST：O(log n) 搜尋，隨 n 緩慢增長

## 效能比較

| 操作 | BST | Hash Table |
|------|-----|-----------|
| Insert | O(log n) 平均 | O(1) 平均 |
| Search | O(log n) | O(1) 平均 |
| Space | O(n) | O(n + m) |
| 維持順序 | 是 | 否 |

## 相依套件

### C++ 編譯器
```bash
# macOS
xcode-select --install

# Ubuntu/Debian
sudo apt-get install g++
```

### Python 套件（畫圖用）
```bash
pip install pandas matplotlib seaborn numpy
```

或使用 requirements.txt：
```bash
pip install -r requirements.txt
```

## 常見問題

### Q1: 編譯錯誤？
確保使用 C++11 或更新版本：
```bash
g++ -std=c++11 main.cpp -o main
```

### Q2: 執行時間很長？
- 測試 2^20 (一百萬) 筆資料需要時間
- 可修改 main.cpp 中的 nValues 範圍
- 或減少 numExperiments

### Q3: Python 畫圖錯誤？
確保已安裝相依套件：
```bash
pip install pandas matplotlib seaborn numpy
```

### Q4: 如何只測試部分 n 值？
編輯 main.cpp：
```cpp
// 只測試 2^10 到 2^15
for (int i = 10; i <= 15; i++) {
    nValues.push_back(1 << i);
}
```

## 作業要求檢查清單

- ✅ 使用 array 來建立樹和 hash table
- ✅ 儲存 id, score 的 struct (Entry) 是兩種資料結構共享的
- ✅ 兩種資料結構是各自的 class (BST 和 HashTable)
- ✅ 相關的 function 定義在 class 內 (insert, searchAVG)
- ✅ 測試的 n 值為 2^10, 2^11, ..., 2^20
- ✅ id ~ UNI(1, 2^20), score ~ UNI(0, 100)
- ✅ 產生兩張折線圖比較效能
- ✅ 詳細的程式碼解釋和圖表分析

## 參考資料

- Introduction to Algorithms (CLRS) - Chapter 11, 12
- C++ STL: std::vector 作為動態 array
- Hash Table with Chaining
- Binary Search Tree 實作技巧

## 作者

NCCU 資料結構 HW3

## License

Educational use only
