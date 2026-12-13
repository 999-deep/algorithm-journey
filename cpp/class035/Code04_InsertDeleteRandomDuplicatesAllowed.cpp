// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code04_InsertDeleteRandomDuplicatesAllowed
// 题目：O(1) 插入、删除、获取随机元素（允许重复）
//   与上一题相同，但允许重复值：insert 首次插入返回 true，remove 删掉任意一个 val。
// 题目链接：https://leetcode.cn/problems/insert-delete-getrandom-o1-duplicates-allowed/
// 原文件  ：src/class035/Code04_InsertDeleteRandomDuplicatesAllowed.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_InsertDeleteRandomDuplicatesAllowed.cpp -o Code04
// 说明    ：提交 LeetCode 时把内层 RandomizedCollection 提到顶层，类名保留 RandomizedCollection（结构题按类名判题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 插入、删除和获取随机元素O(1)时间且允许有重复数字的结构
struct Code04_InsertDeleteRandomDuplicatesAllowed {

    struct RandomizedCollection {

        // 值 -> 它在 arr 中出现的所有下标（因为允许重复，一个值对应多个位置）
        unordered_map<int, unordered_set<int>> map;

        vector<int> arr;

        RandomizedCollection() {}

        bool insert(int val) {
            arr.push_back(val);
            auto it = map.find(val);
            if (it == map.end()) {
                it = map.emplace(val, unordered_set<int>()).first;
            }
            it->second.insert((int) arr.size() - 1);
            return it->second.size() == 1;
        }

        bool remove(int val) {
            auto it = map.find(val);
            if (it == map.end()) {
                return false;
            }
            unordered_set<int> &valSet = it->second;
            int valAnyIndex = *valSet.begin();
            int endValue = arr.back();
            if (val == endValue) {
                valSet.erase((int) arr.size() - 1);
            } else {
                unordered_set<int> &endValueSet = map[endValue];
                endValueSet.insert(valAnyIndex);
                arr[valAnyIndex] = endValue;
                endValueSet.erase((int) arr.size() - 1);
                valSet.erase(valAnyIndex);
            }
            arr.pop_back();
            if (valSet.empty()) {
                map.erase(val);
            }
            return true;
        }

        int getRandom() {
            // 对应 Java 的 (int) (Math.random() * arr.size())
            return arr[(size_t) (std::rand() % (int) arr.size())];
        }
    };
};
#ifndef NO_MAIN
int main() {
    Code04_InsertDeleteRandomDuplicatesAllowed::RandomizedCollection st;
    cout << boolalpha;
    cout << st.insert(1) << '\n';   // true（首次出现）
    cout << st.insert(1) << '\n';   // false（已有 1）
    cout << st.insert(2) << '\n';   // true
    int r = st.getRandom();
    cout << (r == 1 || r == 2) << '\n';   // true
    cout << st.remove(1) << '\n';   // true
    cout << st.getRandom() << '\n'; // 2
    return 0;
}
#endif