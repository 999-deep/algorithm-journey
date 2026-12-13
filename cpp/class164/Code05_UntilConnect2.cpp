// 加边直到连通 —— Code05_UntilConnect2.java 里被注释掉的 C++ 段放开、按规范整理
// n 个点、m 条无向边（编号 1~m），所有点连通；查询 l r：
// 至少加完编号前多少条边，[l, r] 里的点才两两连通
// 1 <= n <= 10^5，1 <= m、q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1706E
// 测试链接 : https://codeforces.com/problemset/problem/1706/E
//
// 与 1.cpp 的差别只在写法：struct Edge + std::sort，递归 dfs。
// 新增 initAll()（clear() 之外再清 cntu），便于反复调用 solve()。

#include <algorithm>
#include <iostream>

namespace c164_05b {

struct Edge {
    int u, v, w;
};

bool cmp(Edge x, Edge y) {
    return x.w < y.w;
}

constexpr int MAXN = 100001;
constexpr int MAXK = 200001;
constexpr int MAXM = 200001;
constexpr int MAXP = 20;

int t, n, m, q;
Edge edge[MAXM];

int father[MAXK];

int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
int nodeKey[MAXK];
int cntu = 0;

int dep[MAXK];
int dfn[MAXK];
int seg[MAXK];
int stjump[MAXK][MAXP];
int cntd = 0;

int lg2[MAXN];
int stmax[MAXN][MAXP];
int stmin[MAXN][MAXP];

void clear() {
    cntg = 0;
    cntd = 0;
    for (int i = 1; i <= n * 2; i++) {
        head[i] = 0;
        nodeKey[i] = 0;
        dep[i] = 0;
        dfn[i] = 0;
        seg[i] = 0;
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
}

int find(int i) {
    if (i != father[i]) {
        father[i] = find(father[i]);
    }
    return father[i];
}

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void kruskalRebuild() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
    }
    std::sort(edge + 1, edge + m + 1, cmp);
    cntu = n;
    for (int i = 1; i <= m; i++) {
        int fx = find(edge[i].u);
        int fy = find(edge[i].v);
        if (fx != fy) {
            father[fx] = father[fy] = ++cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i].w;
            addEdge(cntu, fx);
            addEdge(cntu, fy);
        }
    }
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    dfn[u] = ++cntd;
    seg[cntd] = u;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e > 0; e = nxt[e]) {
        dfs(to[e], u);
    }
}

void buildst() {
    lg2[0] = -1;
    for (int i = 1; i <= n; i++) {
        lg2[i] = lg2[i >> 1] + 1;
        stmax[i][0] = dfn[i];
        stmin[i][0] = dfn[i];
    }
    for (int p = 1; p <= lg2[n]; p++) {
        for (int i = 1; i + (1 << p) - 1 <= n; i++) {
            stmax[i][p] = std::max(stmax[i][p - 1], stmax[i + (1 << (p - 1))][p - 1]);
            stmin[i][p] = std::min(stmin[i][p - 1], stmin[i + (1 << (p - 1))][p - 1]);
        }
    }
}

int dfnmin(int l, int r) {
    int p = lg2[r - l + 1];
    return std::min(stmin[l][p], stmin[r - (1 << p) + 1][p]);
}

int dfnmax(int l, int r) {
    int p = lg2[r - l + 1];
    return std::max(stmax[l][p], stmax[r - (1 << p) + 1][p]);
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) {
        int tmp = a;
        a = b;
        b = tmp;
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

int query(int l, int r) {
    int x = seg[dfnmin(l, r)];
    int y = seg[dfnmax(l, r)];
    return nodeKey[lca(x, y)];
}

void solve() {
    std::cin >> t;
    for (int test = 1; test <= t; test++) {
        std::cin >> n >> m >> q;
        for (int i = 1; i <= m; i++) {
            std::cin >> edge[i].u >> edge[i].v;
            edge[i].w = i;
        }
        clear();
        kruskalRebuild();
        dfs(cntu, 0);
        buildst();
        for (int i = 1, l, r; i <= q; i++) {
            std::cin >> l >> r;
            if (l == r) {
                std::cout << 0 << " ";
            } else {
                std::cout << query(l, r) << " ";
            }
        }
        std::cout << "\n";
    }
}

}  // namespace c164_05b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_05b::solve();
    return 0;
}
#endif