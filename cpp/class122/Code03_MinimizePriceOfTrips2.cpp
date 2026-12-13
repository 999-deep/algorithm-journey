// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code03_MinimizePriceOfTrips2
// 题目：最小化旅行的价格总和(tarjan方法求lca)
//   有n个节点形成一棵树，每个节点上有点权，再给定很多路径
//   每条路径有开始点和结束点，路径代价就是从开始点到结束点的点权和
//   所有路径的代价总和就是旅行的价格总和
//   你可以选择把某些点的点权减少一半，来降低旅行的价格总和
//   但是要求选择的点不能相邻
//   返回旅行的价格总和最少能是多少
// 题目链接：https://leetcode.cn/problems/minimize-the-total-price-of-the-trips/
// 原文件  ：src/class122/Code03_MinimizePriceOfTrips2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimizePriceOfTrips2.cpp -o Code03_MinimizePriceOfTrips2
// 说明    ：LeetCode 模式（原 java 没有 main）。提交 LeetCode 时把类名改成 Solution。
//           和 Code03_MinimizePriceOfTrips1 只有求 lca 的手段不同：这里是 tarjan 离线
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimizePriceOfTrips2 {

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
        int m = (int) ts.size();
        for (int i = 0, j = 1; i < m; i++, j++) {
            addQuery(ts[i][0] + 1, ts[i][1] + 1, j);
            addQuery(ts[i][1] + 1, ts[i][0] + 1, j);
        }
        tarjan(1, 0);
        for (int i = 0, j = 1, u, v, lca_, lcafather; i < m; i++, j++) {
            u = ts[i][0] + 1;
            v = ts[i][1] + 1;
            lca_ = ans[j];
            lcafather = father[lca_];
            num[u]++;
            num[v]++;
            num[lca_]--;
            num[lcafather]--;
        }
        dfs(1, 0);
        dp(1, 0);
        return min(no, yes);
    }

    inline static int MAXN = 51;

    inline static int MAXM = 101;

    inline static int price[51];

    inline static int num[51];

    inline static int headEdge[51];

    inline static int edgeNext[51 << 1];

    inline static int edgeTo[51 << 1];

    inline static int tcnt;

    inline static int headQuery[51];

    inline static int queryNext[101 << 1];

    inline static int queryTo[101 << 1];

    inline static int queryIndex[101 << 1];

    inline static int qcnt;

    inline static bool visited[51];

    inline static int unionfind[51];

    inline static int father[51];

    inline static int ans[101];

    static void build(int n) {
        fill(num + 1, num + n + 1, 0);
        tcnt = qcnt = 1;
        fill(headEdge + 1, headEdge + n + 1, 0);
        fill(headQuery + 1, headQuery + n + 1, 0);
        fill(visited + 1, visited + n + 1, false);
        for (int i = 1; i <= n; i++) {
            unionfind[i] = i;
        }
    }

    static void addEdge(int u, int v) {
        edgeNext[tcnt] = headEdge[u];
        edgeTo[tcnt] = v;
        headEdge[u] = tcnt++;
    }

    static void addQuery(int u, int v, int i) {
        queryNext[qcnt] = headQuery[u];
        queryTo[qcnt] = v;
        queryIndex[qcnt] = i;
        headQuery[u] = qcnt++;
    }

    static int find(int i) {
        if (i != unionfind[i]) {
            unionfind[i] = find(unionfind[i]);
        }
        return unionfind[i];
    }

    static void tarjan(int u, int f) {
        visited[u] = true;
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                tarjan(v, u);
            }
        }
        for (int e = headQuery[u], v; e != 0; e = queryNext[e]) {
            v = queryTo[e];
            if (visited[v]) {
                ans[queryIndex[e]] = find(v);
            }
        }
        unionfind[u] = f;
        father[u] = f;
    }

    static void dfs(int u, int f) {
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                dfs(v, u);
            }
        }
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                num[u] += num[v];
            }
        }
    }

    inline static int no, yes;

    static void dp(int u, int f) {
        int n = price[u] * num[u];
        int y = (price[u] / 2) * num[u];
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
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

// 原 java 没有 main（LeetCode 模式），这里不提供 main。