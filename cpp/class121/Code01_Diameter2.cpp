// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code01_Diameter2
// 题目：树的直径模版(树型dp)
//   给定一棵树，边权可能为负，求直径长度
// 题目链接：https://www.luogu.com.cn/problem/U81904
// 原文件  ：src/class121/Code01_Diameter2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Diameter2.cpp -o Code01_Diameter2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有的用例
//           与 Code01_Diameter1（两遍dfs）的关系：两遍dfs 在有负边时是错的，
//           树型dp 才是有负边时的正解；本文件里 dist 的初值 0 允许“一条边都不选”。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Diameter2 {

    static const int MAXN = 500001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    // dist[u] : 从u开始必须往下走，能走出的最大距离，可以不选任何边
    inline static int dist[MAXN];

    // ans[u] : 路径必须包含点u的情况下，最大路径和
    inline static int ans[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(dist + 1, dist + n + 1, 0);
        fill(ans + 1, ans + n + 1, 0);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void dp(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp(v, u);
            }
        }
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                ans[u] = max(ans[u], dist[u] + dist[v] + weight[e]);
                dist[u] = max(dist[u], dist[v] + weight[e]);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_Diameter2::n;
    Code01_Diameter2::build();
    for (int i = 1, u, v, w; i < Code01_Diameter2::n; i++) {
        cin >> u >> v >> w;
        Code01_Diameter2::addEdge(u, v, w);
        Code01_Diameter2::addEdge(v, u, w);
    }
    Code01_Diameter2::dp(1, 0);
    int diameter = INT_MIN;
    for (int i = 1; i <= Code01_Diameter2::n; i++) {
        diameter = max(diameter, Code01_Diameter2::ans[i]);
    }
    cout << diameter << '\n';
    return 0;
}
#endif