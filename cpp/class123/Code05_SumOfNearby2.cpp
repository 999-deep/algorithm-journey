// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code05_SumOfNearby2
// 题目：每个节点距离k以内的权值和(迭代版)
//   给定一棵 n 个点的树，每个点有点权；对每个点求距离不超过 k 的点权和
//   注意 k 并不大（k <= 20）
// 题目链接：https://www.luogu.com.cn/problem/P3047
// 原文件  ：src/class123/Code05_SumOfNearby2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_SumOfNearby2.cpp -o Code05_SumOfNearby2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例；
//           本文件把 dfs1 / dfs2 改成手写栈的迭代版，不依赖递归栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_SumOfNearby2 {

    static const int MAXN = 100001;

    static const int MAXK = 21;

    inline static int n;

    inline static int k;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int sum[MAXN][MAXK];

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

    // dfs1方法改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    inline static int ufe[MAXN][3];

    inline static int stackSize;

    inline static int u, f, e;

    static void push(int u, int f, int e) {
        ufe[stackSize][0] = u;
        ufe[stackSize][1] = f;
        ufe[stackSize][2] = e;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufe[stackSize][0];
        f = ufe[stackSize][1];
        e = ufe[stackSize][2];
    }

    static void dfs1(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            } else {
                for (int e = head[u], v; e != 0; e = next[e]) {
                    v = to[e];
                    if (v != f) {
                        for (int j = 1; j <= k; j++) {
                            sum[u][j] += sum[v][j - 1];
                        }
                    }
                }
            }
        }
    }

    // dfs2方法改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static void dfs2(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e);
                int v = to[e];
                if (v != f) {
                    dp[v][0] = sum[v][0];
                    dp[v][1] = sum[v][1] + dp[u][0];
                    for (int i = 2; i <= k; i++) {
                        dp[v][i] = sum[v][i] + dp[u][i - 1] - sum[v][i - 2];
                    }
                    push(v, u, -1);
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code05_SumOfNearby2::n;
    Code05_SumOfNearby2::build();
    cin >> Code05_SumOfNearby2::k;
    for (int i = 1, u, v; i < Code05_SumOfNearby2::n; i++) {
        cin >> u >> v;
        Code05_SumOfNearby2::addEdge(u, v);
        Code05_SumOfNearby2::addEdge(v, u);
    }
    for (int i = 1; i <= Code05_SumOfNearby2::n; i++) {
        cin >> Code05_SumOfNearby2::sum[i][0];
    }
    Code05_SumOfNearby2::dfs1(1);
    for (int i = 0; i <= Code05_SumOfNearby2::k; i++) {
        Code05_SumOfNearby2::dp[1][i] = Code05_SumOfNearby2::sum[1][i];
    }
    Code05_SumOfNearby2::dfs2(1);
    for (int i = 1, ans; i <= Code05_SumOfNearby2::n; i++) {
        ans = 0;
        for (int j = 0; j <= Code05_SumOfNearby2::k; j++) {
            ans += Code05_SumOfNearby2::dp[i][j];
        }
        cout << ans << '\n';
    }
    return 0;
}
#endif