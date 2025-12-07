#ifndef ENTRY_H
#define ENTRY_H

#include <vector>

// ============================================================================
// 共享的資料結構：Entry
// 兩種資料結構（BST 和 HashTable）都使用此結構來儲存 (id, score) pairs
// ============================================================================

struct Entry {
    int id;
    std::vector<int> scores;

    Entry(int _id, int _score) : id(_id) {
        scores.push_back(_score);
    }

    void addScore(int score) {
        scores.push_back(score);
    }

    double getAverage() const {
        if (scores.empty()) return -1.0;
        long long sum = 0;
        for (int score : scores) {
            sum += score;
        }
        return static_cast<double>(sum) / scores.size();
    }
};

#endif // ENTRY_H
