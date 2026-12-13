// ============================================================
// 第 057 集【必备】并查集-下  ·  Code01_MostStonesRemovedWithSameRowOrColumn
// 题目：移除最多的同行或同列石头（LeetCode 947）
//   n 块石头放在整数坐标点上，同一行/列的石头上可以互相移除，
//   求最多能移除多少块。
// 题目链接：https://leetcode.cn/problems/most-stones-removed-with-same-row-or-column/
// 原文件  ：src/class057/Code01_MostStonesRemovedWithSameRowOrColumn.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MostStonesRemovedWithSameRowOrColumn.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           union 是 C++ 关键字，方法名改为 union_。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 移除最多的同行或同列石头
// n 块石头放置在二维平面中的一些整数坐标点上。每个坐标点上最多只能有一块石头
// 如果一块石头的 同行或者同列 上有其他石头存在，那么就可以移除这块石头
// 给你一个长度为 n 的数组 stones ，其中 stones[i] = [xi, yi] 表示第 i 块石头的位置
// 返回 可以移除的石子 的最大数量。
// 测试链接 : https://leetcode.cn/problems/most-stones-removed-with-same-row-or-column/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_MostStonesRemovedWithSameRowOrColumn {

    // key : 某行
    // value : 第一次遇到的石头编号
    inline static unordered_map<int, int> rowFirst;

    inline static unordered_map<int, int> colFirst;

    static const int MAXN = 1001;

    inline static int father[MAXN];

    inline static int sets;

    static void build(int n) {
        rowFirst.clear();
        colFirst.clear();
        for (int i = 0; i < n; i++) {
            father[i] = i;
        }
        sets = n;
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static void union_(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            sets--;
        }
    }

    static int removeStones(vector<vector<int>>& stones) {
        int n = (int)stones.size();
        build(n);
        for (int i = 0; i < n; i++) {
            int row = stones[i][0];
            int col = stones[i][1];
            if (!rowFirst.count(row)) {
                rowFirst[row] = i;
            } else {
                union_(i, rowFirst[row]);
            }
            if (!colFirst.count(col)) {
                colFirst[col] = i;
            } else {
                union_(i, colFirst[col]);
            }
        }
        return n - sets;
    }

};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式：本文件没有输入输出，测试见 tests.cpp
    return 0;
}
#endif