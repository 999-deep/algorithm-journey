// 边的最大编号的最小值（Stamp Rally）—— Code03_StampRally2.java 里被注释掉的 C++ 段放开、按规范整理
// 图里有 n 个点，m 条无向边，边的编号 1~m，所有点连通
// 查询 x y z：从 x、y 出发（点可重复经过、只算一次），走到过的点数为 z 时，经过边最大编号的最小值
// 3 <= n、m、q <= 10^5，3 <= z <= n
// 测试链接 : https://www.luogu.com.cn/problem/AT_agc002_d
// 测试链接 : https://atcoder.jp/contests/agc002/tasks/agc002_d
//
// 与 1.cpp 的差别只在写法：struct Edge + std::sort，递归 dfs。
// 新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <iostream>

namespace c164_03b {

struct Edge {
    int u, v, w;
};

bool cmp(Edge x, Edge y) {
    return x.w < y.w;
}

constexpr int MAXK = 200001;
constexpr int MAXM = 100001;
constexpr int MAXP = 20;

int n, m, q;
Edge edge[MAXM];
int father[MAXK];

int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
int nodeKey[MAXK];
int cntu = 0;

int leafsiz[MAXK];
int stjump[MAXK][MAXP];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

int find(int i) {
    if (i != father[i]) {
        father[i] = find(father[i]);
    }
    return father[i];
}

void initAll() {
    cntg = 0;
    cntu = 0;
    std::fill(head + 1, head + 2 * n + 1, 0);
    // 让 solve() 可以被连续调用（对拍要用），评测时只跑一次，多清一遍无害
    std::fill(nodeKey, nodeKey + 2 * n, 0);
    std::fill(leafsiz, leafsiz + 2 * n, 0);
    for (int i = 0; i < 2 * n; i++) {
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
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
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e > 0; e = nxt[e]) {
        dfs(to[e], u);
    }
    if (u <= n) {
        leafsiz[u] = 1;
    } else {
        leafsiz[u] = 0;
    }
    for (int e = head[u]; e > 0; e = nxt[e]) {
        leafsiz[u] += leafsiz[to[e]];
    }
}

bool check(int x, int y, int z, int limit) {
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[x][p] > 0 && nodeKey[stjump[x][p]] <= limit) {
            x = stjump[x][p];
        }
    }
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[y][p] > 0 && nodeKey[stjump[y][p]] <= limit) {
            y = stjump[y][p];
        }
    }
    if (x == y) {
        return leafsiz[x] >= z;
    } else {
        return leafsiz[x] + leafsiz[y] >= z;
    }
}

int query(int x, int y, int z) {
    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(x, y, z, mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

void solve() {
    std::cin >> n >> m;
    initAll();
    for (int i = 1; i <= m; i++) {
        std::cin >> edge[i].u >> edge[i].v;
        edge[i].w = i;
    }
    kruskalRebuild();
    dfs(cntu, 0);
    std::cin >> q;
    for (int i = 1; i <= q; i++) {
        int x, y, z;
        std::cin >> x >> y >> z;
        std::cout << query(x, y, z) << "\n";
    }
}

}  // namespace c164_03b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_03b::solve();
    return 0;
}
#endif
