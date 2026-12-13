// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code02_DiameterAndCommonEdges1
// 题目：所有直径的公共部分(递归版)
//   给定一棵树，边权都为正
//   打印直径长度、所有直径的公共部分有几条边
// 题目链接：https://www.luogu.com.cn/problem/P3304
// 原文件  ：src/class121/Code02_DiameterAndCommonEdges1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DiameterAndCommonEdges1.cpp -o Code02_DiameterAndCommonEdges1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"；
//           C++这么写能通过，java会因为递归层数太多而爆栈；
//           java能通过的写法参考本节课 Code02_DiameterAndCommonEdges2 文件。
//           （本文件测试里只用浅树，深链会爆栈，见 md 的移植要点）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DiameterAndCommonEdges1 {

    static const int MAXN = 200001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    inline static int start;

    inline static int end;

    inline static long long dist[MAXN];

    inline static int last[MAXN];

    inline static long long diameter;

    inline static bool diameterPath[MAXN];

    inline static int commonEdges;

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(diameterPath + 1, diameterPath + n + 1, false);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void road() {
        dfs(1, 0, 0);
        start = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[start]) {
                start = i;
            }
        }
        dfs(start, 0, 0);
        end = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[end]) {
                end = i;
            }
        }
        diameter = dist[end];
    }

    static void dfs(int u, int f, long long c) {
        last[u] = f;
        dist[u] = c;
        for (int e = head[u]; e != 0; e = next[e]) {
            if (to[e] != f) {
                dfs(to[e], u, c + weight[e]);
            }
        }
    }

    // 不能走向直径路径上的节点
    // 能走出的最大距离
    static long long maxDistanceExceptDiameter(int u, int f, long long c) {
        long long ans = c;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (!diameterPath[v] && v != f) {
                ans = max(ans, maxDistanceExceptDiameter(v, u, c + weight[e]));
            }
        }
        return ans;
    }

    static void compute() {
        road();
        for (int i = end; i != 0; i = last[i]) {
            diameterPath[i] = true;
        }
        int l = start;
        int r = end;
        long long maxDist;
        for (int i = last[end]; i != start; i = last[i]) {
            maxDist = maxDistanceExceptDiameter(i, 0, 0);
            if (maxDist == diameter - dist[i]) {
                r = i;
            }
            if (maxDist == dist[i] && l == start) {
                l = i;
            }
        }
        if (l == r) {
            commonEdges = 0;
        } else {
            commonEdges = 1;
            for (int i = last[r]; i != l; i = last[i]) {
                commonEdges++;
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code02_DiameterAndCommonEdges1::n;
    Code02_DiameterAndCommonEdges1::build();
    for (int i = 1, u, v, w; i < Code02_DiameterAndCommonEdges1::n; i++) {
        cin >> u >> v >> w;
        Code02_DiameterAndCommonEdges1::addEdge(u, v, w);
        Code02_DiameterAndCommonEdges1::addEdge(v, u, w);
    }
    Code02_DiameterAndCommonEdges1::compute();
    cout << Code02_DiameterAndCommonEdges1::diameter << '\n';
    cout << Code02_DiameterAndCommonEdges1::commonEdges << '\n';
    return 0;
}
#endif