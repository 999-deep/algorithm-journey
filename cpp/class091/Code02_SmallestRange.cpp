// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code02_SmallestRange
// 题目：最小区间（Smallest Range Covering Elements from K Lists）
//   你有 k 个非递减排列的整数列表，找到一个最小区间，
//   使得 k 个列表中的每个列表至少有一个数包含在其中。
// 题目链接：https://leetcode.cn/problems/smallest-range-covering-elements-from-k-lists/
// 原文件  ：src/class091/Code02_SmallestRange.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SmallestRange.cpp -o Code02
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code02_SmallestRange 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SmallestRange {

    // 原 Java 的 static class Node，C++ 里就是嵌套 struct
    struct Node {
        int v; // 值
        int i; // 当前值来自哪个数组
        int j; // 当前值来自i号数组的什么位置

        Node(int a = 0, int b = 0, int c = 0) : v(a), i(b), j(c) {}
    };

    // TreeSet 的比较器：先按值，值相同再按来自哪个数组
    struct NodeCmp {
        bool operator()(const Node& a, const Node& b) const {
            return a.v != b.v ? (a.v < b.v) : (a.i < b.i);
        }
    };

    // 时间复杂度O(n*logk)
    // n是数字总数，k是数组数量
    static vector<int> smallestRange(vector<vector<int>>& nums) {
        int k = (int)nums.size();
        // 根据值排序
        // 为什么排序的时候i要参与
        // 因为有序表中比较相等的样本只会保留一个
        // 为了值一样的元素都保留，于是i要参与排序
        // 在有序表中的所有元素i必然都不同
        set<Node, NodeCmp> s;
        for (int i = 0; i < k; i++) {
            s.insert(Node(nums[i][0], i, 0));
        }
        int r = INT_MAX; // 记录最窄区间的宽度
        int a = 0;       // 记录最窄区间的开头
        int b = 0;       // 记录最窄区间的结尾
        // 有序表里始终保留每个数组的「当前考察值」，一共 k 个
        // 最大值 - 最小值 就是一个合法区间的宽度，取最小
        while ((int)s.size() == k) {
            Node mx = *s.rbegin();   // 在有序表中，值最大的记录
            Node mn = *s.begin();    // 在有序表中，值最小的记录
            s.erase(s.begin());      // pollFirst：弹出最小值那条记录
            if (mx.v - mn.v < r) {
                r = mx.v - mn.v;
                a = mn.v;
                b = mx.v;
            }
            // 被弹出的最小值来自 i 号数组的 j 位置，把它后面那个数补进来
            if (mn.j + 1 < (int)nums[mn.i].size()) {
                s.insert(Node(nums[mn.i][mn.j + 1], mn.i, mn.j + 1));
            }
        }
        return {a, b};
    }
};

#ifndef NO_MAIN
int main() {
    // 输入：k，然后 k 行，每行先给长度 len，再给 len 个整数
    // 输出：最小区间的左右端点
    int k;
    while (cin >> k) {
        vector<vector<int>> nums(k);
        for (int i = 0; i < k; i++) {
            int len;
            cin >> len;
            nums[i].resize(len);
            for (int j = 0; j < len; j++) {
                cin >> nums[i][j];
            }
        }
        vector<int> ans = Code02_SmallestRange::smallestRange(nums);
        cout << ans[0] << " " << ans[1] << "\n";
    }
    return 0;
}
#endif