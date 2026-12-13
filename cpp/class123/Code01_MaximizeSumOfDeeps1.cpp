// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code01_MaximizeSumOfDeeps1
// 题目：最大深度和(递归版)
//   给定一棵 n 个点的树，找到一个节点，使得以这个节点为根时，
//   到达所有节点的深度之和最大；有多个答案时返回编号最小的
// 题目链接：https://www.luogu.com.cn/problem/P3478
// 原文件  ：src/class123/Code01_MaximizeSumOfDeeps1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximizeSumOfDeeps1.cpp -o Code01_MaximizeSumOfDeeps1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"；
//           C++ 这么写能通过，java 会因为递归层数太多而爆栈；
//           java 能通过的写法参考本节课 Code01_MaximizeSumOfDeeps2 文件。
//           （深链上递归需要大栈，见 md 的移植要点）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MaximizeSumOfDeeps1 {

    static const int MAXN = 1000001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int size[MAXN];

    inline static long long sum[MAXN];

    inline static long long dp[MAXN];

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
        size[u] = 1;
        sum[u] = 0;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                size[u] += size[v];
                sum[u] += sum[v] + size[v];
            }
        }
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp[v] = dp[u] - size[v] + n - size[v];
                dfs2(v, u);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_MaximizeSumOfDeeps1::n;
    Code01_MaximizeSumOfDeeps1::build();
    for (int i = 1, u, v; i < Code01_MaximizeSumOfDeeps1::n; i++) {
        cin >> u >> v;
        Code01_MaximizeSumOfDeeps1::addEdge(u, v);
        Code01_MaximizeSumOfDeeps1::addEdge(v, u);
    }
    Code01_MaximizeSumOfDeeps1::dfs1(1, 0);
    Code01_MaximizeSumOfDeeps1::dp[1] = Code01_MaximizeSumOfDeeps1::sum[1];
    Code01_MaximizeSumOfDeeps1::dfs2(1, 0);
    long long max = LLONG_MIN;
    int ans = 0;
    for (int i = 1; i <= Code01_MaximizeSumOfDeeps1::n; i++) {
        if (Code01_MaximizeSumOfDeeps1::dp[i] > max) {
            max = Code01_MaximizeSumOfDeeps1::dp[i];
            ans = i;
        }
    }
    cout << ans << '\n';
    return 0;
}
#endif