# 文件參考與截圖指南

本文件提供完成作業 10% 部分（函式庫文件截圖）的詳細指引。

---

## Hash Table (Python dict) 文件參考

### 官方文件連結

1. **Python 官方教學 - Dictionaries**
   - URL: https://docs.python.org/3/tutorial/datastructures.html#dictionaries
   - 關鍵段落：說明 dictionaries 的基本特性

2. **Python 設計 FAQ - Dictionary Implementation**
   - URL: https://docs.python.org/3/faq/design.html#how-are-dictionaries-implemented-in-cpython
   - 關鍵段落：明確說明 "Dictionaries are implemented as hash tables"

3. **Python Wiki - Time Complexity**
   - URL: https://wiki.python.org/moin/TimeComplexity
   - 關鍵段落：dict operations 的時間複雜度表格

### 應該截圖的內容

#### 截圖 1: Dictionary 定義
**來源**: https://docs.python.org/3/tutorial/datastructures.html#dictionaries

**要截取的段落**:
```
5.5. Dictionaries

Another useful data type built into Python is the dictionary.
Dictionaries are sometimes found in other languages as "associative
memories" or "associative arrays". Unlike sequences, which are indexed
by a range of numbers, dictionaries are indexed by keys, which can be
any immutable type.
```

**說明文字**（寫在報告中）:
> Python 官方文件說明，dictionary 是一種 associative array，使用 keys
> 進行索引而非數字序列。這是 hash table 的典型特徵。

#### 截圖 2: Hash Table Implementation 明確說明
**來源**: https://docs.python.org/3/faq/design.html#how-are-dictionaries-implemented-in-cpython

**要截取的段落**:
```
How are dictionaries implemented in CPython?

CPython's dictionaries are implemented as resizable hash tables.
Compared to B-trees, this gives better performance for lookup
(the most common operation by far) under most circumstances,
and the implementation is simpler.
```

**說明文字**（寫在報告中）:
> Python 官方 FAQ 明確指出，CPython 的 dictionaries 實作為可調整大小的
> hash tables (resizable hash tables)。這證實了 Python dict 確實使用
> hash table 作為底層資料結構。

#### 截圖 3: 時間複雜度證明
**來源**: https://wiki.python.org/moin/TimeComplexity

**要截取的段落**:
```
dict
Operation     | Average Case | Amortized Worst Case
--------------------------------------------------------
Get Item      | O(1)         | O(n)
Set Item      | O(1)         | O(n)
Delete Item   | O(1)         | O(n)
```

**說明文字**（寫在報告中）:
> Python Wiki 的時間複雜度表格顯示，dict 的 get/set/delete 操作平均
> 時間複雜度為 O(1)，這正是 hash table 的典型特徵。

---

## Binary Search Tree (SortedDict) 文件參考

### 官方文件連結

1. **SortedContainers 官方文件**
   - URL: http://www.grantjenks.com/docs/sortedcontainers/
   - 關鍵段落：SortedDict 介紹

2. **SortedDict Introduction**
   - URL: http://www.grantjenks.com/docs/sortedcontainers/sorteddict.html
   - 關鍵段落：Implementation details

3. **Performance Comparison**
   - URL: http://www.grantjenks.com/docs/sortedcontainers/performance.html
   - 關鍵段落：Performance benchmarks

### 應該截圖的內容

#### 截圖 1: SortedDict 定義
**來源**: http://www.grantjenks.com/docs/sortedcontainers/sorteddict.html

**要截取的段落**:
```
SortedDict

A SortedDict provides the same methods as a dict. Additionally,
a SortedDict efficiently maintains its keys in sorted order.
Consequently, the keys method will return the keys in sorted order,
the popitem method will remove the item with the highest key, etc.
```

**說明文字**（寫在報告中）:
> SortedDict 維護 keys 的排序順序，這是 Binary Search Tree 的核心特性。
> 透過維持排序，可以進行高效的二元搜尋。

#### 截圖 2: Implementation 說明
**來源**: http://www.grantjenks.com/docs/sortedcontainers/implementation.html

**要截取的段落**:
```
SortedDict uses a SortedList to maintain the sorted keys and
a regular dict for the key-value mapping. Operations benefit
from the fast lookup of dict values and the sorted nature of
the keys maintained by SortedList.

SortedList uses binary search for many operations...
```

**說明文字**（寫在報告中）:
> SortedDict 內部使用 SortedList 維護排序的 keys，並使用 binary search
> 進行操作。這提供了 O(log n) 的查找效能，符合 BST 的特性。

#### 截圖 3: 時間複雜度
**來源**: http://www.grantjenks.com/docs/sortedcontainers/performance.html

**要截取的段落**（或查看表格）:
```
Performance: SortedDict

Operation          | Complexity
---------------------------------
__setitem__        | O(log n)
__getitem__        | O(log n)
__contains__       | O(log n)
```

**說明文字**（寫在報告中）:
> SortedDict 的主要操作時間複雜度為 O(log n)，這與 Binary Search Tree
> 的理論時間複雜度一致。

---

## 如何製作截圖

### 方法 1: 使用瀏覽器內建功能（推薦）

1. 開啟上述 URL
2. 找到要截圖的段落
3. **Mac**: `Cmd + Shift + 4`，然後拖曳選取區域
4. **Windows**: 使用 Snipping Tool 或 `Win + Shift + S`
5. 儲存為 PNG 或 JPG 格式

### 方法 2: 使用瀏覽器開發者工具

1. 在要截圖的段落上右鍵 → 檢查
2. Chrome: 右鍵該元素 → Capture node screenshot
3. 自動儲存整個元素的截圖

### 截圖整理建議

建議在報告中這樣組織截圖：

```
一、Hash Table 實作證明

1. Python 官方文件定義
   [截圖 1]
   說明：...

2. Hash Table 實作說明
   [截圖 2]
   說明：...

3. 時間複雜度證明
   [截圖 3]
   說明：...

二、Binary Search Tree 實作證明

1. SortedDict 定義
   [截圖 1]
   說明：...

2. Binary Search 實作說明
   [截圖 2]
   說明：...

3. 時間複雜度證明
   [截圖 3]
   說明：...
```

---

## 替代文件來源（如果上述連結失效）

### Hash Table

1. **維基百科 - Hash Table**
   - URL: https://en.wikipedia.org/wiki/Hash_table
   - 通用的 hash table 原理說明

2. **Real Python - Dictionaries**
   - URL: https://realpython.com/python-dicts/
   - Python dict 實作細節

### Binary Search Tree

1. **維基百科 - Binary Search Tree**
   - URL: https://en.wikipedia.org/wiki/Binary_search_tree
   - 通用的 BST 原理說明

2. **SortedContainers GitHub**
   - URL: https://github.com/grantjenks/python-sortedcontainers
   - README 中有詳細說明

---

## 額外建議

### 如果老師要求中文文件

可以引用：

1. **維基百科中文 - 雜湊表**
   - URL: https://zh.wikipedia.org/wiki/雜湊表

2. **維基百科中文 - 二元搜尋樹**
   - URL: https://zh.wikipedia.org/wiki/二元搜尋樹

### 報告撰寫技巧

不要只放截圖，每個截圖都應該：
1. 標註來源 URL
2. 說明為何這個截圖能證明使用該資料結構
3. 指出關鍵字詞（例如用螢光筆標記）
4. 解釋這個特性如何對應到你的實作

### 範例說明段落

```
圖 X：Python 官方文件關於 dict 實作的說明

來源：https://docs.python.org/3/faq/design.html

本截圖明確指出「CPython's dictionaries are implemented as
resizable hash tables」，證實 Python 的 dict 確實使用 hash table
作為底層實作。這保證了我們在程式中使用 Python dict 來實作
Hash Table 是符合作業要求的。

Hash table 的特性包括：
1. 使用 hash function 計算 key 的位置
2. 平均 O(1) 的查找時間
3. 可能發生 collision，需要處理機制

這些特性都反映在我們的 InsertHT 和 SearchAVGHT 實作中。
```

---

## 檢查清單

完成 10% 文件證明部分前，確認：

- [ ] Hash Table 有至少 2 個截圖證明
- [ ] BST 有至少 2 個截圖證明
- [ ] 每個截圖都有標註來源 URL
- [ ] 每個截圖都有文字說明
- [ ] 說明中解釋了為何這證明使用該資料結構
- [ ] 圖片清晰可讀
- [ ] 重點文字有標記（螢光筆或紅框）

完成以上檢查，這 10 分就穩了！
