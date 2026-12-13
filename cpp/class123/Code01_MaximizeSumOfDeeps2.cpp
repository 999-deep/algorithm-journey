// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code01_MaximizeSumOfDeeps2
// 题目：最大深度和(迭代版)
//   给定一棵 n 个点的树，找到一个节点，使得以这个节点为根时，
//   到达所有节点的深度之和最大；有多个答案时返回编号最小的
// 题目链接：https://www.luogu.com.cn/problem/P3478
// 原文件  ：src/class123/Code01_MaximizeSumOfDeeps2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximizeSumOfDeeps2.cpp -o Code01_MaximizeSumOfDeeps2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例；
//           本文件把 dfs1 / dfs2 改成手写栈的迭代版，不依赖递归栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MaximizeSumOfDeeps2 {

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
                    dp[v] = dp[u] - size[v] + (n - size[v]);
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
    cin >> Code01_MaximizeSumOfDeeps2::n;
    Code01_MaximizeSumOfDeeps2::build();
    for (int i = 1, u, v; i < Code01_MaximizeSumOfDeeps2::n; i++) {
        cin >> u >> v;
        Code01_MaximizeSumOfDeeps2::addEdge(u, v);
        Code01_MaximizeSumOfDeeps2::addEdge(v, u);
    }
    Code01_MaximizeSumOfDeeps2::dfs1(1);
    Code01_MaximizeSumOfDeeps2::dp[1] = Code01_MaximizeSumOfDeeps2::sum[1];
    Code01_MaximizeSumOfDeeps2::dfs2(1);
    long long max = LLONG_MIN;
    int ans = 0;
    for (int i = 1; i <= Code01_MaximizeSumOfDeeps2::n; i++) {
        if (Code01_MaximizeSumOfDeeps2::dp[i] > max) {
            max = Code01_MaximizeSumOfDeeps2::dp[i];
            ans = i;
        }
    }
    cout << ans << '\n';
    return 0;
}
#endif