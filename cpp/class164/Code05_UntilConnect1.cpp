// 加边直到连通，对应 Code05_UntilConnect1.java（Java 版转写）
// 图里有 n 个点，m 条无向边，点的编号 1~n，边的编号 1~m，所有点都连通
// 查询 l r : 至少要加完编号前多少的边，才能使得 [l, r] 中的所有点连通
// 1 <= n <= 10^5，1 <= m、q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1706E
// 测试链接 : https://codeforces.com/problemset/problem/1706/E
//
// 转写说明：
//   1. 保留 Java 版二维 edge 数组 + qsort，按边的编号升序建重构树（点权 = 边编号）；
//   2. [l, r] 全部连通 <=> lca(其中 dfn 最小点, dfn 最大点) 的点权，于是再套一个
//      「按点编号顺序、对 dfn 建 st 表」求区间 dfn 的最小/最大，和 Java 版一致；
//   3. Java 的 FastIO 换成 cin/cout —— 注意原版输出是「每个答案后面跟一个空格，
//      每组数据末尾再换行」，这里照原样输出；
//   4. 新增 initAll()（clear() 之外再清 cntu），便于反复调用 solve()。

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace c164_05a {

constexpr int MAXN = 100001;
constexpr int MAXK = 200001;
constexpr int MAXM = 200001;
constexpr int MAXP = 20;

int t, n, m, q;

int edge[MAXM][3];

// 并查集
int father[MAXK];

// Kruskal 重构树
int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
int nodeKey[MAXK];
int cntu = 0;

// 深度
int dep[MAXK];
// dfn 序
int dfn[MAXK];
// seg[i] = j，代表树上节点的 dfn 序号为 i，对应原始节点的编号为 j
int seg[MAXK];
// 树上的倍增表
int stjump[MAXK][MAXP];
// dfn 序号的计数
int cntd = 0;

// 一维数组的倍增表，查询区间最大值、最小值
int lg2[MAXN];
int stmax[MAXN][MAXP];
int stmin[MAXN][MAXP];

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

// 按边权（即边的编号）升序
int cmpEdgeW(const void *a, const void *b) {
    const int *x = static_cast<const int *>(a);
    const int *y = static_cast<const int *>(b);
    return (x[2] > y[2]) - (x[2] < y[2]);
}

void clear() {
    cntg = 0;
    cntd = 0;
    std::fill(head + 1, head + 2 * n + 1, 0);
    // 让 solve() 可以被连续调用（对拍要用），评测时只跑一次，多清一遍无害
    std::fill(nodeKey, nodeKey + 2 * n, 0);
    std::fill(dep, dep + 2 * n, 0);
    std::fill(dfn, dfn + 2 * n, 0);
    std::fill(seg, seg + 2 * n, 0);
    for (int i = 0; i < 2 * n; i++) {
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
}

void kruskalRebuild() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
    }
    std::qsort(edge + 1, static_cast<size_t>(m), sizeof(edge[0]), cmpEdgeW);
    cntu = n;
    for (int i = 1, fx, fy; i <= m; i++) {
        fx = find(edge[i][0]);
        fy = find(edge[i][1]);
        if (fx != fy) {
            father[fx] = father[fy] = ++cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i][2];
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

// 对「点编号 1..n 对应的 dfn」建 st 表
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
            std::cin >> edge[i][0] >> edge[i][1];
            edge[i][2] = i;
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

}  // namespace c164_05a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_05a::solve();
    return 0;
}
#endif