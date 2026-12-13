// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code02_DiameterAndCommonEdges2
// 题目：所有直径的公共部分(迭代版)
//   给定一棵树，边权都为正
//   打印直径长度、所有直径的公共部分有几条边
// 题目链接：https://www.luogu.com.cn/problem/P3304
// 原文件  ：src/class121/Code02_DiameterAndCommonEdges2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DiameterAndCommonEdges2.cpp -o Code02_DiameterAndCommonEdges2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例
//           与 Code02_DiameterAndCommonEdges1 的关系：同一套思路，
//           dfs 手工压栈改成迭代，深链也不会爆栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DiameterAndCommonEdges2 {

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
        dfs(1);
        start = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[start]) {
                start = i;
            }
        }
        dfs(start);
        end = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[end]) {
                end = i;
            }
        }
        diameter = dist[end];
    }

    // dfs方法改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    inline static int ufeStack[MAXN][3];

    inline static long long distStack[MAXN];

    inline static int stackSize;

    inline static int u, f, e;

    inline static long long c;

    static void push(int u, int f, int e, long long c) {
        ufeStack[stackSize][0] = u;
        ufeStack[stackSize][1] = f;
        ufeStack[stackSize][2] = e;
        distStack[stackSize] = c;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufeStack[stackSize][0];
        f = ufeStack[stackSize][1];
        e = ufeStack[stackSize][2];
        c = distStack[stackSize];
    }

    static void dfs(int root) {
        stackSize = 0;
        push(root, 0, -1, 0);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                last[u] = f;
                dist[u] = c;
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e, c);
                if (to[e] != f) {
                    push(to[e], u, -1, c + weight[e]);
                }
            }
        }
    }

    // maxDistanceExceptDiameter方法改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static long long maxDistanceExceptDiameter(int root) {
        stackSize = 0;
        push(root, 0, -1, 0);
        long long ans = 0;
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = next[e];
            }
            int v;
            if (e != 0) {
                push(u, f, e, c);
                v = to[e];
                if (!diameterPath[v] && v != f) {
                    push(v, u, -1, c + weight[e]);
                }
            } else {
                ans = max(ans, c);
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
            maxDist = maxDistanceExceptDiameter(i);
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
    cin >> Code02_DiameterAndCommonEdges2::n;
    Code02_DiameterAndCommonEdges2::build();
    for (int i = 1, u, v, w; i < Code02_DiameterAndCommonEdges2::n; i++) {
        cin >> u >> v >> w;
        Code02_DiameterAndCommonEdges2::addEdge(u, v, w);
        Code02_DiameterAndCommonEdges2::addEdge(v, u, w);
    }
    Code02_DiameterAndCommonEdges2::compute();
    cout << Code02_DiameterAndCommonEdges2::diameter << '\n';
    cout << Code02_DiameterAndCommonEdges2::commonEdges << '\n';
    return 0;
}
#endif