// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code04_MaximizeFlow2
// 题目：选择节点做根使流量和最大(迭代版)
//   给定一棵 n 个点的树，边权代表流量限制；以某点为根时，
//   流到所有叶节点的流量最大是多少（多组数据）
// 题目链接：http://poj.org/problem?id=3585
// 原文件  ：src/class123/Code04_MaximizeFlow2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximizeFlow2.cpp -o Code04_MaximizeFlow2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例；
//           本文件把 dfs1 / dfs2 改成手写栈的迭代版，不依赖递归栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MaximizeFlow2 {

    static const int MAXN = 200001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    inline static int degree[MAXN];

    inline static int flow[MAXN];

    inline static int dp[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(degree + 1, degree + n + 1, 0);
        fill(flow + 1, flow + n + 1, 0);
        fill(dp + 1, dp + n + 1, 0);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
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
                        if (degree[v] == 1) {
                            flow[u] += weight[e];
                        } else {
                            flow[u] += min(flow[v], weight[e]);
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
                    if (degree[u] == 1) {
                        dp[v] = flow[v] + weight[e];
                    } else {
                        int uOut = dp[u] - min(flow[v], weight[e]);
                        dp[v] = flow[v] + min(uOut, weight[e]);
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
    int testCase;
    cin >> testCase;
    for (int t = 1; t <= testCase; t++) {
        cin >> Code04_MaximizeFlow2::n;
        Code04_MaximizeFlow2::build();
        for (int i = 1, u, v, w; i < Code04_MaximizeFlow2::n; i++) {
            cin >> u >> v >> w;
            Code04_MaximizeFlow2::addEdge(u, v, w);
            Code04_MaximizeFlow2::addEdge(v, u, w);
            Code04_MaximizeFlow2::degree[u]++;
            Code04_MaximizeFlow2::degree[v]++;
        }
        Code04_MaximizeFlow2::dfs1(1);
        Code04_MaximizeFlow2::dp[1] = Code04_MaximizeFlow2::flow[1];
        Code04_MaximizeFlow2::dfs2(1);
        int ans = 0;
        for (int i = 1; i <= Code04_MaximizeFlow2::n; i++) {
            ans = max(ans, Code04_MaximizeFlow2::dp[i]);
        }
        cout << ans << '\n';
    }
    return 0;
}
#endif