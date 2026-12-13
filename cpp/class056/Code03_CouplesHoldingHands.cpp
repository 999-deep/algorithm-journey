// ============================================================
// 第 056 集【必备】并查集-上  ·  Code03_CouplesHoldingHands
// 题目：情侣牵手（LeetCode 765）
//   n 对情侣坐在 2n 个连续座位上，每次交换可让任意两人换座，
//   求让每对情侣并肩而坐的最少交换次数。
// 题目链接：https://leetcode.cn/problems/couples-holding-hands/
// 原文件  ：src/class056/Code03_CouplesHoldingHands.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CouplesHoldingHands.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           union 是 C++ 关键字，方法名改为 union_。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 情侣牵手
// n对情侣坐在连续排列的 2n 个座位上，想要牵到对方的手
// 人和座位由一个整数数组 row 表示，其中 row[i] 是坐在第 i 个座位上的人的ID
// 情侣们按顺序编号，第一对是 (0, 1)，第二对是 (2, 3)，以此类推，最后一对是 (2n-2, 2n-1)
// 返回 最少交换座位的次数，以便每对情侣可以并肩坐在一起
// 每次交换可选择任意两人，让他们站起来交换座位
// 测试链接 : https://leetcode.cn/problems/couples-holding-hands/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_CouplesHoldingHands {

    static int minSwapsCouples(vector<int>& row) {
        int n = (int)row.size();
        build(n / 2);
        for (int i = 0; i < n; i += 2) {
            union_(row[i] / 2, row[i + 1] / 2);
        }
        return n / 2 - sets;
    }

    static const int MAXN = 31;

    inline static int father[MAXN];

    inline static int sets;

    static void build(int m) {
        for (int i = 0; i < m; i++) {
            father[i] = i;
        }
        sets = m;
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

};