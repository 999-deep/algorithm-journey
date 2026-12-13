// youyou 的军训 —— Code02_Training2.java 里被注释掉的 C++ 段放开、按规范整理
// 图里有 n 个点，m 条无向边，图里可能有若干个连通的部分；一开始 limit = 0
// 操作 1 x：修改生效并把 limit 设为 x；操作 2 x：只走边权 >= limit 的边，问能到几个点
// 操作 3 x y：第 x 条边改成 y，下次操作 1 才生效（保证边权始终互不相同、排名不变）
// 1 <= n、m、q <= 4 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9638
//
// 与 1.cpp 的差别只在写法：struct Edge + std::sort 降序，dfs 递归版。
// 新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <iostream>

namespace c164_02b {

struct Edge {
    int u, v, w, i;
};

bool cmp(Edge x, Edge y) {
    return x.w > y.w;
}

constexpr int MAXK = 800001;
constexpr int MAXM = 400001;
constexpr int MAXP = 20;

int n, m, q;

Edge edge[MAXM];
int edgeToTree[MAXM];

int pendEdge[MAXM];
int pendVal[MAXM];
int cntp = 0;

int father[MAXK];
int stackc[MAXK];

int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
int nodeKey[MAXK];
int cntu = 0;

int leafsiz[MAXK];
int stjump[MAXK][MAXP];

// 递归版 find：C++ 栈够大，这里就不改迭代了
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
    cntp = 0;
    std::fill(head + 1, head + 2 * n + 1, 0);
    std::fill(edgeToTree + 1, edgeToTree + m + 1, 0);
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
            edgeToTree[edge[i].i] = cntu;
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

int query(int u, int limit) {
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[u][p] > 0 && nodeKey[stjump[u][p]] >= limit) {
            u = stjump[u][p];
        }
    }
    return leafsiz[u];
}

void solve() {
    std::cin >> n >> m >> q;
    initAll();
    for (int i = 1; i <= m; i++) {
        std::cin >> edge[i].u >> edge[i].v >> edge[i].w;
        edge[i].i = i;
    }
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (i == father[i]) {
            dfs(i, 0);
        }
    }
    int op, x, y, limit = 0;
    for (int i = 1; i <= q; i++) {
        std::cin >> op;
        if (op == 1) {
            for (int k = 1; k <= cntp; k++) {
                nodeKey[edgeToTree[pendEdge[k]]] = pendVal[k];
            }
            cntp = 0;
            std::cin >> limit;
        } else if (op == 2) {
            std::cin >> x;
            std::cout << query(x, limit) << "\n";
        } else {
            std::cin >> x >> y;
            if (edgeToTree[x] != 0) {
                pendEdge[++cntp] = x;
                pendVal[cntp] = y;
            }
        }
    }
}

}  // namespace c164_02b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_02b::solve();
    return 0;
}
#endif
