// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code03_InsertDeleteRandom
// 题目：O(1) 插入、删除、获取随机元素
//   设计 insert(val) / remove(val) / getRandom() 平均 O(1) 的集合；
//   insert 已存在返回 false，remove 不存在返回 false，getRandom 等概率返回一个元素。
// 题目链接：https://leetcode.cn/problems/insert-delete-getrandom-o1/
// 原文件  ：src/class035/Code03_InsertDeleteRandom.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_InsertDeleteRandom.cpp -o Code03
// 说明    ：提交 LeetCode 时把内层 RandomizedSet 提到顶层，类名保留 RandomizedSet（结构题按类名判题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 插入、删除和获取随机元素O(1)时间的结构
struct Code03_InsertDeleteRandom {

    struct RandomizedSet {

        // 值 -> 在 arr 中的下标
        unordered_map<int, int> map;

        // 紧凑数组，删除时用"最后一个元素填坑"保证下标连续
        vector<int> arr;

        RandomizedSet() {}

        bool insert(int val) {
            if (map.find(val) != map.end()) {
                return false;
            }
            map.emplace(val, (int) arr.size());
            arr.push_back(val);
            return true;
        }

        bool remove(int val) {
            auto it = map.find(val);
            if (it == map.end()) {
                return false;
            }
            int valIndex = it->second;
            int endValue = arr.back();
            // 末尾元素填到被删位置，再弹掉末尾
            map[endValue] = valIndex;
            arr[valIndex] = endValue;
            map.erase(it);
            arr.pop_back();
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
    Code03_InsertDeleteRandom::RandomizedSet st;
    cout << boolalpha;
    cout << st.insert(1) << '\n';   // true
    cout << st.remove(2) << '\n';   // false
    cout << st.insert(2) << '\n';   // true
    int r = st.getRandom();
    cout << (r == 1 || r == 2) << '\n';   // true
    cout << st.remove(1) << '\n';   // true
    cout << st.getRandom() << '\n'; // 2
    return 0;
}
#endif