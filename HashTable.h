#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <unordered_map>  // 引入 unordered_map 標準函式庫
#include <iostream>       // 引入輸入輸出函式庫
#include "Entry.h"        // 引入 Entry 資料結構

// ============================================================================
// Hash Table - 使用 C++ 標準函式庫的 std::unordered_map
// ============================================================================

class HashTable {
public:
    std::unordered_map<int, Entry> data;  // std::unordered_map 內部使用 Hash Table

    HashTable() {}  // 預設建構子

    // InsertHashTable
    void insert(int id, int score) {
        auto it = data.find(id);  // 查找 id 是否已存在，回傳 iterator
        if (it != data.end()) {   // 如果找到了（iterator 不是 end）
            // ID 已存在，加入 score
            it->second.addScore(score);  // it->second 是 Entry 物件，呼叫 addScore
        } else {  // 如果沒找到
            // ID 不存在，創建新 Entry
            data.insert({id, Entry(id, score)});  // 插入新的 key-value pair
        }
    }

    // SearchAVGHashTable
    double searchAVG(int id) const {  // const 函式，不修改物件
        auto it = data.find(id);      // 查找 id，回傳 const_iterator
        if (it != data.end()) {       // 如果找到了
            return it->second.getAverage();  // 回傳 Entry 的平均分數
        }
        return -1.0;  // 沒找到，回傳 -1.0
    }

    // 取得節點數量
    size_t size() const {  // 回傳 Hash Table 中的元素個數
        return data.size();  // unordered_map 的 size() 方法
    }

    // 取得 load factor
    double getLoadFactor() const {  // 回傳負載因子（元素數/桶子數）
        return data.load_factor();  // unordered_map 的 load_factor() 方法
    }

    // 清空
    void clear() {  // 清空所有資料
        data.clear();  // unordered_map 的 clear() 方法
    }
};

#endif // HASHTABLE_H
