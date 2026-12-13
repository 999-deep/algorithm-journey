// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code03_MinimizePriceOfTrips1
// 题目：最小化旅行的价格总和(倍增方法求lca)
//   有n个节点形成一棵树，每个节点上有点权，再给定很多路径
//   每条路径有开始点和结束点，路径代价就是从开始点到结束点的点权和
//   所有路径的代价总和就是旅行的价格总和
//   你可以选择把某些点的点权减少一半，来降低旅行的价格总和
//   但是要求选择的点不能相邻
//   返回旅行的价格总和最少能是多少
// 题目链接：https://leetcode.cn/problems/minimize-the-total-price-of-the-trips/
// 原文件  ：src/class122/Code03_MinimizePriceOfTrips1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimizePriceOfTrips1.cpp -o Code03_MinimizePriceOfTrips1
// 说明    ：LeetCode 模式（原 java 没有 main）。提交 LeetCode 时把类名改成 Solution。
//           树的编号在这里统一 +1，改成从 1 号点开始
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimizePriceOfTrips1 {

    // 题目给定点的编号从0号点开始，代码中调整成从1号点开始
    static int minimumTotalPrice(int n, vector<vector<int>>& es, vector<int>& ps, vector<vector<int>>& ts) {
        build(n);
        for (int i = 0, j = 1; i < n; i++, j++) {
            price[j] = ps[i];
        }
        for (vector<int>& edge : es) {
            addEdge(edge[0] + 1, edge[1] + 1);
            addEdge(edge[1] + 1, edge[0] + 1);
        }
        dfs1(1, 0);
        int u, v, lca_, lcafather;
        for (vector<int>& trip : ts) {
            u = trip[0] + 1;
            v = trip[1] + 1;
            lca_ = lca(u, v);
            lcafather = stjump[lca_][0];
            num[u]++;
            num[v]++;
            num[lca_]--;
            num[lcafather]--;
        }
        dfs2(1, 0);
        dp(1, 0);
        return min(no, yes);
    }

    inline static int MAXN = 51;

    inline static int LIMIT = 6;

    inline static int power;

    static int log2(int n) {
        int ans = 0;
        while ((1 << ans) <= (n >> 1)) {
            ans++;
        }
        return ans;
    }

    inline static int price[51];

    inline static int num[51];

    inline static int head[51];

    inline static int next[51 << 1];

    inline static int to[51 << 1];

    inline static int cnt;

    inline static int deep[51];

    inline static int stjump[51][6];

    static void build(int n) {
        power = log2(n);
        fill(num + 1, num + n + 1, 0);
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void dfs1(int u, int f) {
        deep[u] = deep[f] + 1;
        stjump[u][0] = f;
        for (int p = 1; p <= power; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e != 0; e = next[e]) {
            if (to[e] != f) {
                dfs1(to[e], u);
            }
        }
    }

    static int lca(int a, int b) {
        if (deep[a] < deep[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        for (int p = power; p >= 0; p--) {
            if (deep[stjump[a][p]] >= deep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = power; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs2(v, u);
            }
        }
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                num[u] += num[v];
            }
        }
    }

    inline static int no, yes;

    static void dp(int u, int f) {
        int n = price[u] * num[u];
        int y = (price[u] / 2) * num[u];
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp(v, u);
                n += min(no, yes);
                y += no;
            }
        }
        no = n;
        yes = y;
    }
};

// 原 java 没有 main（LeetCode 模式），这里不提供 main，
// 保证本文件可以被 tests.cpp 直接 include 而不产生入口冲突。