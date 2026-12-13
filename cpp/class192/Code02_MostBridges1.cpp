// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code02_MostBridges1
// 题目：最多的桥（java 版）· 洛谷 CF1000E / Codeforces 1000E
//   无向图 n 点 m 边，边走一次，问一条路径最多能经过多少条割边。
// 题目链接：https://www.luogu.com.cn/problem/CF1000E
//          https://codeforces.com/problemset/problem/1000/E
// 原文件  ：src/class192/Code02_MostBridges1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MostBridges1.cpp -o Code02_1
// 说明    ：ACM 模式。边双缩点后是一棵树，答案就是树的直径。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最多的桥
// 给定一张无向图，一共n个点、m条边，保证所有点连通
// 沿途的边只能经过一次，找到能通过最多割边的路径，打印割边的数量
// 1 <= n、m <= 3 * 10^5

// 保留原 Java 类名
struct Code02_MostBridges1 {

    static const int MAXN = 300001;

    static const int MAXM = 300001;

    inline static int n, m;

    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int ebccCnt;

    inline static int dist[MAXN];
    inline static int diameter;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归深度最坏 3*10^5（一条链），本地跑大数据请加 -Wl,--stack=268435456
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = ebccCnt;
            } while (pop != u);
        }
    }

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= ebccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int ebcc1 = belong[a[i]];
            int ebcc2 = belong[b[i]];
            // 跨边双的边一定是割边，缩点后每条都对应树上的 1 条边
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2);
                addEdge(ebcc2, ebcc1);
            }
        }
    }

    // 树上直径：dist[u] 是以 u 为头的向下最长链长度（边数）
    static void dpOnTree(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dpOnTree(v, u);
                diameter = max(diameter, dist[u] + dist[v] + 1);
                dist[u] = max(dist[u], dist[v] + 1);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_MostBridges1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
        C::addEdge(C::b[i], C::a[i]);
    }
    C::tarjan(1, 0);
    C::condense();
    C::dpOnTree(1, 0);
    cout << C::diameter << '\n';
    return 0;
}
#endif