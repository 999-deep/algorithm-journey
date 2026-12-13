// ============================================================
// 第 061 集【必备】最小生成树  ·  Code04_CheckingExistenceOfEdgeLengthLimit
// 题目：检查边长度限制的路径是否存在（LeetCode 1697）
//   n 点无向图，queries[j]={p,q,limit}，判断 p 到 q 是否存在
//   每条边都严格小于 limit 的路径
// 题目链接：https://leetcode.cn/problems/checking-existence-of-edge-length-limited-paths/
// 原文件  ：src/class061/Code04_CheckingExistenceOfEdgeLengthLimit.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CheckingExistenceOfEdgeLengthLimit.cpp -o Code04
// 提交 LeetCode 时把结构体名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 检查边长度限制的路径是否存在
// 给你一个 n 个点组成的无向图边集 edgeList
// 其中 edgeList[i] = [ui, vi, disi] 表示点 ui 和点 vi 之间有一条长度为 disi 的边
// 请注意，两个点之间可能有 超过一条边 。
// 给你一个查询数组queries ，其中 queries[j] = [pj, qj, limitj]
// 你的任务是对于每个查询 queries[j] ，判断是否存在从 pj 到 qj 的路径
// 且这条路径上的每一条边都 严格小于 limitj 。
// 请你返回一个 布尔数组 answer ，其中 answer.length == queries.length
// 当 queries[j] 的查询结果为 true 时， answer 第 j 个值为 true ，否则为 false
// 测试链接 : https://leetcode.cn/problems/checking-existence-of-edge-length-limited-paths/
struct Code04_CheckingExistenceOfEdgeLengthLimit {

    static const int MAXN = 100001;

    inline static int father[MAXN];

    static void build(int n) {
        for (int i = 0; i < n; i++) {
            father[i] = i;
        }
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static bool isSameSet(int x, int y) {
        return find(x) == find(y);
    }

    // 注：原方法名 union 是 C++ 关键字，改名 merge
    static void merge(int x, int y) {
        father[find(x)] = find(y);
    }

    static vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
        sort(edges.begin(), edges.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[2] < b[2];
        });
        int m = (int)edges.size();
        int k = (int)queries.size();
        // 原版用类内静态 questions 数组（4 列）；这里改成函数内 vector，
        // 避免多次调用时残留上一次的数据，排序和访问方式完全一致
        vector<array<int, 4>> questions(k);
        for (int i = 0; i < k; i++) {
            questions[i][0] = queries[i][0];
            questions[i][1] = queries[i][1];
            questions[i][2] = queries[i][2];
            questions[i][3] = i;
        }
        sort(questions.begin(), questions.end(), [](const array<int, 4>& a, const array<int, 4>& b) {
            return a[2] < b[2];
        });
        build(n);
        vector<bool> ans(k);
        for (int i = 0, j = 0; i < k; i++) {
            // i : 问题编号
            // j : 边的编号
            for (; j < m && edges[j][2] < questions[i][2]; j++) {
                merge(edges[j][0], edges[j][1]);
            }
            ans[questions[i][3]] = isSameSet(questions[i][0], questions[i][1]);
        }
        return ans;
    }

};