// ============================================================
// 第 183 集 静态点分治-上 · Code07_Message2
// 题目：消息传递（洛谷 P6626）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code07_Message2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code07_Message2.cpp -o Code07_Message2
// 说明    ：ACM 模式，提交时把类名改成 Main。与 1 版逻辑一致，
//           保留递归 getSize / dfs，查询记录收成 Node 数组。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 消息传递，C++版
// 一共有n个节点，给定n-1条边，每条边的权值为1，所有节点组成一棵树
// 一共有m条查询，格式 x k : 打印有多少点与x的距离恰好为k
// 1 <= n、m <= 10^5
// 0 <= k < n
// 测试链接 : https://www.luogu.com.cn/problem/P6626

struct Code07_Message2 {

    struct Node {
        int need, qid;
    };

    static const int MAXN = 100001;

    inline static int t, n, m;

    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    inline static int headq[MAXN];
    inline static int nextq[MAXN];
    inline static int dis[MAXN];
    inline static int qid[MAXN];
    inline static int cntq;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int nodeCnt[MAXN];
    inline static int maxEdge;

    inline static Node arr[MAXN];
    inline static int cnta;

    inline static int ans[MAXN];

    static void addEdge(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addQuery(int u, int k, int id) {
        nextq[++cntq] = headq[u];
        dis[cntq] = k;
        qid[cntq] = id;
        headq[u] = cntq;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroid(int u, int fa) {
        getSize(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = headg[u]; e > 0; e = nextg[e]) {
                int v = tog[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    static void dfs(int u, int fa, int edge) {
        nodeCnt[edge]++;
        maxEdge = max(maxEdge, edge);
        for (int e = headq[u]; e > 0; e = nextq[e]) {
            if (dis[e] >= edge) {
                arr[++cnta] = {dis[e] - edge, qid[e]};
            }
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, edge + 1);
            }
        }
    }

    static void calc(int u, int edge, int effect) {
        cnta = 0;
        maxEdge = 0;
        dfs(u, 0, edge);
        for (int i = 1; i <= cnta; i++) {
            ans[arr[i].qid] += nodeCnt[arr[i].need] * effect;
        }
        for (int v = 0; v <= maxEdge; v++) {
            nodeCnt[v] = 0;
        }
    }

    static void solve(int u) {
        vis[u] = true;
        calc(u, 0, 1);
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (!vis[v]) {
                calc(v, 1, -1);
                solve(getCentroid(v, u));
            }
        }
    }

    static void prepare() {
        cntg = 0;
        cntq = 0;
        for (int i = 1; i <= n; i++) {
            headg[i] = 0;
            headq[i] = 0;
            vis[i] = false;
        }
        for (int i = 1; i <= m; i++) {
            ans[i] = 0;
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code07_Message2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::t;
    for (int c = 1; c <= C::t; c++) {
        cin >> C::n >> C::m;
        C::prepare();
        for (int i = 1, u, v; i < C::n; i++) {
            cin >> u >> v;
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        for (int i = 1, x, k; i <= C::m; i++) {
            cin >> x >> k;
            C::addQuery(x, k, i);
        }
        C::solve(C::getCentroid(1, 0));
        for (int i = 1; i <= C::m; i++) {
            cout << C::ans[i] << '\n';
        }
    }
    return 0;
}
#endif
