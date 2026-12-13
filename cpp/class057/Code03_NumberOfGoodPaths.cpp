// ============================================================
// 第 057 集【必备】并查集-下  ·  Code03_NumberOfGoodPaths
// 题目：好路径的数目（LeetCode 2421）
//   一棵 n 个点的树，vals[i] 为点权；好路径要求两端点权相同，
//   且路径上所有点权都不超过端点的点权；求好路径条数（单点算一条）。
// 题目链接：https://leetcode.cn/problems/number-of-good-paths/
// 原文件  ：src/class057/Code03_NumberOfGoodPaths.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_NumberOfGoodPaths.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           union 是 C++ 关键字，方法名改为 union_。
//           本文件带原作者的 main（课上例子1、例子2），仅作演示。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 好路径的数目
// 给你一棵 n 个节点的树（连通无向无环的图）
// 节点编号从0到n-1，且恰好有n-1条边
// 给你一个长度为 n 下标从 0 开始的整数数组 vals
// 分别表示每个节点的值。同时给你一个二维整数数组 edges
// 其中 edges[i] = [ai, bi] 表示节点 ai 和 bi 之间有一条 无向 边
// 好路径需要满足以下条件：开始和结束节点的值相同、 路径中所有值都小于等于开始的值
// 请你返回不同好路径的数目
// 注意，一条路径和它反向的路径算作 同一 路径
// 比方说， 0 -> 1 与 1 -> 0 视为同一条路径。单个节点也视为一条合法路径
// 测试链接 : https://leetcode.cn/problems/number-of-good-paths/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_NumberOfGoodPaths {

    static const int MAXN = 30001;

    // 需要保证集合中，代表节点的值，一定是整个集合的最大值
    inline static int father[MAXN];

    // 集合中最大值的次数，也就是 集合中代表节点的值有几个
    inline static int maxcnt[MAXN];

    static void build(int n) {
        for (int i = 0; i < n; i++) {
            father[i] = i;
            maxcnt[i] = 1;
        }
    }

    // 这个并查集的优化只来自扁平化
    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 核心！
    // 注意以下的写法！
    // 谁的值大，谁做代表节点
    // 同时注意 maxcnt 的更新
    static int union_(int x, int y, vector<int>& vals) {
        // fx : x所在集团的代表节点，同时也是x所在集团的最大值下标
        int fx = find(x);
        // fy : y所在集团的代表节点，同时也是y所在集团的最大值下标
        int fy = find(y);
        int path = 0;
        if (vals[fx] > vals[fy]) {
            father[fy] = fx;
        } else if (vals[fx] < vals[fy]) {
            father[fx] = fy;
        } else {
            // 两个集团最大值一样！
            path = maxcnt[fx] * maxcnt[fy];
            father[fy] = fx;
            maxcnt[fx] += maxcnt[fy];
        }
        return path;
    }

    static int numberOfGoodPaths(vector<int>& vals, vector<array<int, 2>>& edges) {
        int n = (int)vals.size();
        build(n);
        int ans = n;
        // 课上重点讲这个核心排序！
        // 处理边的时候，依次从小节点往大节点处理
        sort(edges.begin(), edges.end(), [&vals](const array<int, 2>& e1, const array<int, 2>& e2) {
            return max(vals[e1[0]], vals[e1[1]]) < max(vals[e2[0]], vals[e2[1]]);
        });
        for (auto& edge : edges) {
            ans += union_(edge[0], edge[1], vals);
        }
        return ans;
    }

    // 课上讲解的例子1和例子2
    static void demo() {
        // 课上例子1
        //              0  1  2  3  4  5  6  7
        vector<int> vals1 = { 2, 1, 1, 2, 2, 1, 1, 2 };
        vector<array<int, 2>> edges1 = {
                { 0, 1 },
                { 0, 2 },
                { 1, 3 },
                { 2, 4 },
                { 2, 5 },
                { 5, 6 },
                { 6, 7 } };
        cout << numberOfGoodPaths(vals1, edges1) << '\n';

        // 课上例子2
        //              0  1  2  3  4  5  6  7  8  9 10 11 12
        vector<int> vals2 = { 1, 2, 2, 3, 1, 2, 2, 1, 1, 3, 3, 3, 3 };
        vector<array<int, 2>> edges2 = {
                { 0, 1 },
                { 0, 2 },
                { 0, 3 },
                { 1, 4 },
                { 4, 7 },
                { 4, 8 },
                { 3, 5 },
                { 3, 6 },
                { 6, 9 },
                { 6, 10 },
                { 6, 11 },
                { 9, 12 } };
        cout << numberOfGoodPaths(vals2, edges2) << '\n';
    }

};

#ifndef NO_MAIN
int main() {
    Code03_NumberOfGoodPaths::demo();
    return 0;
}
#endif