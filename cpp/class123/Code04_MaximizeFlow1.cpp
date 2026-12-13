// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code04_MaximizeFlow1
// 题目：选择节点做根使流量和最大(递归版)
//   给定一棵 n 个点的树，边权代表流量限制；以某点为根时，
//   流到所有叶节点的流量最大是多少（多组数据）
// 题目链接：http://poj.org/problem?id=3585
// 原文件  ：src/class123/Code04_MaximizeFlow1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximizeFlow1.cpp -o Code04_MaximizeFlow1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"；
//           C++ 这么写能通过，java 会因为递归层数太多而爆栈；
//           java 能通过的写法参考本节课 Code04_MaximizeFlow2 文件。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MaximizeFlow1 {

    static const int MAXN = 200001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    // degree[u] : 有几条边和u节点相连
    inline static int degree[MAXN];

    // flow[u] : 从u出发流向u节点为头的子树上，所有的叶节点，流量是多少
    inline static int flow[MAXN];

    // dp[u] : 从u出发流向u节点为根的整棵树上，所有的叶节点，流量是多少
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
                if (degree[v] == 1) {
                    flow[u] += weight[e];
                } else {
                    flow[u] += min(flow[v], weight[e]);
                }
            }
        }
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                if (degree[u] == 1) {
                    dp[v] = flow[v] + weight[e];
                } else {
                    // uOut : u流向外的流量
                    int uOut = dp[u] - min(flow[v], weight[e]);
                    dp[v] = flow[v] + min(uOut, weight[e]);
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
    int testCase;
    cin >> testCase;
    for (int t = 1; t <= testCase; t++) {
        cin >> Code04_MaximizeFlow1::n;
        Code04_MaximizeFlow1::build();
        for (int i = 1, u, v, w; i < Code04_MaximizeFlow1::n; i++) {
            cin >> u >> v >> w;
            Code04_MaximizeFlow1::addEdge(u, v, w);
            Code04_MaximizeFlow1::addEdge(v, u, w);
            Code04_MaximizeFlow1::degree[u]++;
            Code04_MaximizeFlow1::degree[v]++;
        }
        Code04_MaximizeFlow1::dfs1(1, 0);
        Code04_MaximizeFlow1::dp[1] = Code04_MaximizeFlow1::flow[1];
        Code04_MaximizeFlow1::dfs2(1, 0);
        int ans = 0;
        for (int i = 1; i <= Code04_MaximizeFlow1::n; i++) {
            ans = max(ans, Code04_MaximizeFlow1::dp[i]);
        }
        cout << ans << '\n';
    }
    return 0;
}
#endif