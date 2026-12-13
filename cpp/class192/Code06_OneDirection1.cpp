// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code06_OneDirection1
// 题目：只能一个方向（java 版）· 洛谷 CF555E / Codeforces 555E
//   无向图（可能不连通），要求把每条边定向，使得 q 条 (x → y) 要求全部可达。
//   边双内部随便绕，缩点后在树上用 upCnt / downCnt 判同一方向是否冲突。
// 题目链接：https://www.luogu.com.cn/problem/CF555E
//          https://codeforces.com/problemset/problem/555/E
// 原文件  ：src/class192/Code06_OneDirection1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_OneDirection1.cpp -o Code06_1
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 只能一个方向
// 给定一张无向图，一共n个点、m条边，图上可能有多个连通区
// 给定q条要求，格式 x y : 从点x出发，要求可以去往点y
// 你必须把每条无向边变成有向边，也就是每条边确定唯一的方向
// 如果改造后能满足所有要求，打印"Yes"，如果不存在方案，打印"No"
// 1 <= n、m <= 2 * 10^5

// 保留原 Java 类名
struct Code06_OneDirection1 {

    static const int MAXN = 200001;

    static const int MAXM = 200001;

    static const int MAXP = 20;

    inline static int n, m, q;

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

    inline static int block[MAXN];
    inline static int dep[MAXN];
    inline static int stjump[MAXN][MAXP];

    inline static bool vis[MAXN];
    inline static int upCnt[MAXN];
    inline static int downCnt[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归深度最坏 2*10^5，本地跑大数据请加 -Wl,--stack=268435456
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
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2);
                addEdge(ebcc2, ebcc1);
            }
        }
    }

    // 图可能不连通，按连通块分别建 LCA 表，bid 是连通块编号
    static void dfs(int u, int fa, int bid) {
        block[u] = bid;
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs(v, u, bid);
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            swap(a, b);
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    // 自底向上把差分合并，若某个点同时被要求「向上走」和「向下走」就冲突
    static bool check(int u, int fa) {
        vis[u] = true;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                if (!check(v, u)) {
                    return false;
                }
                upCnt[u] += upCnt[v];
                downCnt[u] += downCnt[v];
            }
        }
        return upCnt[u] == 0 || downCnt[u] == 0;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_OneDirection1;
    C::cntg = 1;
    cin >> C::n >> C::m >> C::q;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
        C::addEdge(C::b[i], C::a[i]);
    }
    // 可能多连通块，每个没访问过的点都开一次 tarjan
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i, 0);
        }
    }
    C::condense();
    // 原 java 写的是 for (int i = 1, b = 0; ...)，用局部 b 盖住了全局数组 b，
    // 这里换名 bid，语义一致
    int bid = 0;
    for (int i = 1; i <= C::ebccCnt; i++) {
        if (C::block[i] == 0) {
            C::dfs(i, 0, ++bid);
        }
    }
    bool ans = true;
    for (int i = 1, x, y, xylca; i <= C::q; i++) {
        cin >> x >> y;
        x = C::belong[x];
        y = C::belong[y];
        if (C::block[x] != C::block[y]) {
            ans = false;
            break;
        }
        // x → y 在树上分成 x → lca 的向上段、lca → y 的向下段
        xylca = C::getLca(x, y);
        C::upCnt[x]++;
        C::upCnt[xylca]--;
        C::downCnt[y]++;
        C::downCnt[xylca]--;
    }
    if (ans) {
        for (int i = 1; i <= C::ebccCnt; i++) {
            if (!C::vis[i] && !C::check(i, 0)) {
                ans = false;
                break;
            }
        }
    }
    cout << (ans ? "Yes" : "No") << '\n';
    return 0;
}
#endif