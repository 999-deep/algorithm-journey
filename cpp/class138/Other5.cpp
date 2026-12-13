// ============================================================
// 第 138 集【扩展】01分数规划  ·  Other5
// 题目：最佳团体（树形依赖 + 01分数规划）——固定 60 次二分版本
// 题目链接：https://www.luogu.com.cn/problem/P4322
// 原文件  ：src/class138/Other5.java
// 编译    ：g++ -std=c++17 -O2 -Wall Other5.cpp -o Other5
// ============================================================
// 题目5，最佳团体，另一种二分的写法
// 思路是不变的，二分的写法多种多样
// 代码中打注释的位置，就是更简单的二分逻辑，其他代码没有变化
// 测试链接 : https://www.luogu.com.cn/problem/P4322
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Other5 {

    static const int MAXN = 3001;

    static const int LIMIT = 10000;

    static constexpr double NA = -1e9;

    inline static int head[MAXN];

    inline static int next[MAXN];

    inline static int to[MAXN];

    inline static int edgeCnt;

    inline static int cost[MAXN];

    inline static int strength[MAXN];

    inline static int dfn[MAXN];

    inline static int dfnCnt;

    inline static double value[MAXN];

    inline static int size[MAXN];

    inline static double dp[MAXN][MAXN];

    inline static int k, n;

    static void prepare() {
        edgeCnt = 1;
        dfnCnt = 0;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[edgeCnt] = head[u];
        to[edgeCnt] = v;
        head[u] = edgeCnt++;
    }

    static int dfs(int u) {
        int i = ++dfnCnt;
        dfn[u] = i;
        size[i] = 1;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            size[i] += dfs(v);
        }
        return size[i];
    }

    static bool check(double x) {
        for (int i = 0; i <= n; i++) {
            value[dfn[i]] = (double)strength[i] - x * cost[i];
        }
        for (int j = 1; j <= k; j++) {
            dp[dfnCnt + 1][j] = NA;
        }
        for (int i = dfnCnt; i >= 2; i--) {
            for (int j = 1; j <= k; j++) {
                dp[i][j] = max(dp[i + size[i]][j], value[i] + dp[i + 1][j - 1]);
            }
        }
        return dp[2][k] >= 0;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Other5;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double d;
    cin >> d;
    S::k = (int)d;
    cin >> d;
    S::n = (int)d;
    S::prepare();
    for (int i = 1; i <= S::n; i++) {
        cin >> d;
        S::cost[i] = (int)d;
        cin >> d;
        S::strength[i] = (int)d;
        cin >> d;
        S::addEdge((int)d, i);
    }
    S::dfs(0);
    double l = 0, r = S::LIMIT, x;
    // 二分进行60次，足够达到题目要求的精度
    // 二分完成后，l就是答案
    for (int i = 1; i <= 60; i++) {
        x = (l + r) / 2;
        if (S::check(x)) {
            l = x;
        } else {
            r = x;
        }
    }
    printf("%.3f\n", l);
    cout.flush();
    return 0;
}
#endif