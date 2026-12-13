// Kruskal 重构树模版题 —— Code01_KruskalRebuild2.java 里被注释掉的 C++ 段放开、按规范整理
// 图里有 n 个点，m 条无向边，每条边给定边权，图里可能有若干个连通的部分
// 查询 x y : 让 x 和 y 连通所经过边的最大边权的最小值；不连通输出 "impossible"
// 1 <= n <= 10^5，1 <= m <= 3 * 10^5，1 <= q <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2245
//
// 与 1.cpp 的差别只在写法：这里用 struct Edge + std::sort，无向树边用邻接表数组，
// dfs 是递归版（重构树在链状图上可以退化成 n 层，跑大用例要给足栈，见编译命令注释）。
// 新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <iostream>

namespace c164_01b {

struct Edge {
    int u, v, w;
};

bool cmp(Edge x, Edge y) {
    return x.w < y.w;
}

constexpr int MAXK = 200001;
constexpr int MAXM = 300001;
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

int dep[MAXK];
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

void initAll() {
    cntg = 0;
    cntu = 0;
    std::fill(head + 1, head + 2 * n + 1, 0);
    // 让 solve() 可以被连续调用（对拍要用），评测时只跑一次，多清一遍无害
    std::fill(nodeKey, nodeKey + 2 * n, 0);
    std::fill(dep, dep + 2 * n, 0);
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
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e > 0; e = nxt[e]) {
        dfs(to[e], u);
    }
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

void solve() {
    std::cin >> n >> m;
    initAll();
    for (int i = 1; i <= m; i++) {
        std::cin >> edge[i].u >> edge[i].v >> edge[i].w;
    }
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (i == father[i]) {
            dfs(i, 0);
        }
    }
    std::cin >> q;
    for (int i = 1, x, y; i <= q; i++) {
        std::cin >> x >> y;
        if (find(x) != find(y)) {
            std::cout << "impossible\n";
        } else {
            std::cout << nodeKey[lca(x, y)] << "\n";
        }
    }
}

}  // namespace c164_01b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_01b::solve();
    return 0;
}
#endif
