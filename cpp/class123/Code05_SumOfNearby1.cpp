// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code05_SumOfNearby1
// 题目：每个节点距离k以内的权值和(递归版)
//   给定一棵 n 个点的树，每个点有点权；对每个点求距离不超过 k 的点权和
//   注意 k 并不大（k <= 20）
// 题目链接：https://www.luogu.com.cn/problem/P3047
// 原文件  ：src/class123/Code05_SumOfNearby1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_SumOfNearby1.cpp -o Code05_SumOfNearby1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"；
//           C++ 这么写能通过，java 会因为递归层数太多而爆栈；
//           java 能通过的写法参考本节课 Code05_SumOfNearby2 文件。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_SumOfNearby1 {

    static const int MAXN = 100001;

    static const int MAXK = 21;

    inline static int n;

    inline static int k;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    // sum[u][i] : 以u为头的子树内，距离为i的节点权值和
    inline static int sum[MAXN][MAXK];

    // dp[u][i] : 以u做根，整棵树上，距离为i的节点权值和
    inline static int dp[MAXN][MAXK];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void dfs1(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs1(v, u);
            }
        }
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                for (int j = 1; j <= k; j++) {
                    sum[u][j] += sum[v][j - 1];
                }
            }
        }
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp[v][0] = sum[v][0];
                dp[v][1] = sum[v][1] + dp[u][0];
                for (int i = 2; i <= k; i++) {
                    dp[v][i] = sum[v][i] + dp[u][i - 1] - sum[v][i - 2];
                }
                dfs2(v, u);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code05_SumOfNearby1::n;
    Code05_SumOfNearby1::build();
    cin >> Code05_SumOfNearby1::k;
    for (int i = 1, u, v; i < Code05_SumOfNearby1::n; i++) {
        cin >> u >> v;
        Code05_SumOfNearby1::addEdge(u, v);
        Code05_SumOfNearby1::addEdge(v, u);
    }
    for (int i = 1; i <= Code05_SumOfNearby1::n; i++) {
        cin >> Code05_SumOfNearby1::sum[i][0];
    }
    Code05_SumOfNearby1::dfs1(1, 0);
    for (int i = 0; i <= Code05_SumOfNearby1::k; i++) {
        Code05_SumOfNearby1::dp[1][i] = Code05_SumOfNearby1::sum[1][i];
    }
    Code05_SumOfNearby1::dfs2(1, 0);
    for (int i = 1, ans; i <= Code05_SumOfNearby1::n; i++) {
        ans = 0;
        for (int j = 0; j <= Code05_SumOfNearby1::k; j++) {
            ans += Code05_SumOfNearby1::dp[i][j];
        }
        cout << ans << '\n';
    }
    return 0;
}
#endif