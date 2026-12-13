// ============================================================
// 第 183 集 静态点分治-上 · Code02_Exist2
// 题目：距离为 k 的点对是否存在（洛谷 P3806）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code02_Exist2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Exist2.cpp -o Code02_Exist2
// 说明    ：ACM 模式，提交时把类名改成 Main。逻辑与 1 版完全一致，输入换成 cin。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 距离为k的点对是否存在，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 一共有m条查询，每条查询给定数字k，打印树上距离为k的点对是否存在
// 1 <= n <= 10^4    1 <= 边权 <= 10^4
// 1 <= m <= 100     1 <= k <= 10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3806

struct Code02_Exist2 {

    static const int MAXN = 10001;
    static const int MAXM = 101;
    static const int MAXV = 10000001;

    inline static int n, m;

    inline static int query[MAXM];
    inline static int maxk;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int cur[MAXN];
    inline static int cntc;

    inline static int all[MAXN];
    inline static int cnta;

    inline static bool exist[MAXV];

    inline static bool ans[MAXM];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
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
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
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

    static void dfs(int u, int fa, int dis) {
        if (dis > maxk) {
            return;
        }
        cur[++cntc] = dis;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + weight[e]);
            }
        }
    }

    static void calc(int u) {
        cnta = 0;
        exist[0] = true;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                cntc = 0;
                dfs(v, u, weight[e]);
                for (int i = 1; i <= m; i++) {
                    for (int j = 1; !ans[i] && j <= cntc; j++) {
                        if (query[i] - cur[j] >= 0) {
                            ans[i] |= exist[query[i] - cur[j]];
                        }
                    }
                }
                for (int i = 1; i <= cntc; i++) {
                    all[++cnta] = cur[i];
                    exist[cur[i]] = true;
                }
            }
        }
        for (int i = 1; i <= cnta; i++) {
            exist[all[i]] = false;
        }
    }

    static void solve(int u) {
        vis[u] = true;
        calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                solve(getCentroid(v, u));
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code02_Exist2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::query[i];
        C::maxk = max(C::maxk, C::query[i]);
    }
    C::solve(C::getCentroid(1, 0));
    for (int i = 1; i <= C::m; i++) {
        if (C::ans[i]) {
            cout << "AYE" << '\n';
        } else {
            cout << "NAY" << '\n';
        }
    }
    return 0;
}
#endif
