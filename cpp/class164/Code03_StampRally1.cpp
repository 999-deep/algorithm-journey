// 边的最大编号的最小值（Stamp Rally），对应 Code03_StampRally1.java（Java 版转写）
// 图里有 n 个点，m 条无向边，边的编号 1~m，没有边权，所有点都连通
// 查询 x y z : 从两个点 x 和 y 出发，希望经过的点数量等于 z
//              每个点可以重复经过，但是重复经过只计算一次
//              经过边的最大编号，最小是多少
// 3 <= n、m、q <= 10^5，3 <= z <= n
// 测试链接 : https://www.luogu.com.cn/problem/AT_agc002_d
// 测试链接 : https://atcoder.jp/contests/agc002/tasks/agc002_d
//
// 转写说明：
//   1. 保留 Java 版的二维 edge 数组 + qsort（把边的编号当作边权，升序建重构树）；
//   2. 保留 Java 版的递归 dfs 和「二分答案 + check」结构；
//   3. Java 的 FastIO 换成 cin/cout；新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace c164_03a {

constexpr int MAXK = 200001;
constexpr int MAXM = 100001;
constexpr int MAXP = 20;

int n, m, q;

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

// 树上 dfs
int leafsiz[MAXK];
int stjump[MAXK][MAXP];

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

// 只走编号 <= limit 的边，x、y 各自能到的点集大小之和（同一个点集就只算一次）够不够 z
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
    int l = 1, r = m, mid, ans = 0;
    while (l <= r) {
        mid = (l + r) / 2;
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
        std::cin >> edge[i][0] >> edge[i][1];
        edge[i][2] = i;
    }
    kruskalRebuild();
    dfs(cntu, 0);
    std::cin >> q;
    for (int i = 1, x, y, z; i <= q; i++) {
        std::cin >> x >> y >> z;
        std::cout << query(x, y, z) << "\n";
    }
}

}  // namespace c164_03a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_03a::solve();
    return 0;
}
#endif
