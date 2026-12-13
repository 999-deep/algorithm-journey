// 边权上限内第 k 大点权 —— Code07_Peaks2.java 里被注释掉的 C++ 段放开、按规范整理
// 查询 u x k : 只走权值 <= x 的边能到达的点中，第 k 大点权，不存在输出 -1
// 1 <= n <= 10^5，0 <= m、q <= 5 * 10^5，点权、边权 <= 10^9，强制在线
// 测试链接 : https://www.luogu.com.cn/problem/P7834
//
// 与 1.cpp 逻辑完全一样，写法换成 struct Edge / std::sort。
// 新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <iostream>

namespace c164_07b {

struct Edge {
    int u, v, w;
};

bool cmpEdgeW(Edge a, Edge b) {
    return a.w < b.w;
}

constexpr int MAXN = 100001;
constexpr int MAXK = 200001;
constexpr int MAXM = 500001;
constexpr int MAXT = MAXN * 40;
constexpr int MAXP = 20;

int n, m, q, s;
int node[MAXN];
int sorted[MAXN];
Edge edge[MAXM];

int father[MAXK];

int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
int nodeKey[MAXK];
int cntu = 0;

int stjump[MAXK][MAXP];
int leafsiz[MAXK];
int leafDfnMin[MAXK];
int leafseg[MAXK];
int cntd = 0;

int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int numcnt[MAXT];
int cntt = 0;

void initAll() {
    cntg = 0;
    cntd = 0;
    cntt = 0;
    cntu = n;
    std::fill(head + 1, head + 2 * n + 1, 0);
    // 让 solve() 可以被连续调用（对拍要用），评测时只跑一次，多清一遍无害
    std::fill(nodeKey, nodeKey + 2 * n, 0);
    std::fill(leafsiz, leafsiz + 2 * n, 0);
    std::fill(leafDfnMin, leafDfnMin + 2 * n, 0);
    std::fill(leafseg, leafseg + 2 * n, 0);
    std::fill(root + 1, root + n + 1, 0);
    for (int i = 0; i < 2 * n; i++) {
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
}

int kth(int num) {
    int left = 1, right = s, mid;
    while (left <= right) {
        mid = (left + right) / 2;
        if (sorted[mid] == num) {
            return mid;
        } else if (sorted[mid] < num) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void prepare() {
    for (int i = 1; i <= n; i++) {
        sorted[i] = node[i];
    }
    std::sort(sorted + 1, sorted + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++) {
        if (sorted[s] != sorted[i]) {
            sorted[++s] = sorted[i];
        }
    }
    for (int i = 1; i <= n; i++) {
        node[i] = kth(node[i]);
    }
}

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

int find(int i) {
    if (father[i] != i) {
        father[i] = find(father[i]);
    }
    return father[i];
}

void kruskalRebuild() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
    }
    std::sort(edge + 1, edge + m + 1, cmpEdgeW);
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
        leafDfnMin[u] = ++cntd;
        leafseg[cntd] = u;
    } else {
        leafsiz[u] = 0;
        leafDfnMin[u] = n + 1;
    }
    for (int e = head[u]; e > 0; e = nxt[e]) {
        leafsiz[u] += leafsiz[to[e]];
        leafDfnMin[u] = std::min(leafDfnMin[u], leafDfnMin[to[e]]);
    }
}

int build(int l, int r) {
    int rt = ++cntt;
    numcnt[rt] = 0;
    if (l < r) {
        int mid = (l + r) / 2;
        ls[rt] = build(l, mid);
        rs[rt] = build(mid + 1, r);
    }
    return rt;
}

int insert(int jobi, int l, int r, int i) {
    int rt = ++cntt;
    ls[rt] = ls[i];
    rs[rt] = rs[i];
    numcnt[rt] = numcnt[i] + 1;
    if (l < r) {
        int mid = (l + r) / 2;
        if (jobi <= mid) {
            ls[rt] = insert(jobi, l, mid, ls[rt]);
        } else {
            rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
        }
    }
    return rt;
}

int query(int jobk, int l, int r, int pre, int post) {
    if (l == r) {
        return l;
    }
    int rsize = numcnt[rs[post]] - numcnt[rs[pre]];
    int mid = (l + r) / 2;
    if (rsize >= jobk) {
        return query(jobk, mid + 1, r, rs[pre], rs[post]);
    } else {
        return query(jobk - rsize, l, mid, ls[pre], ls[post]);
    }
}

int kthMax(int u, int x, int k) {
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[u][p] > 0 && nodeKey[stjump[u][p]] <= x) {
            u = stjump[u][p];
        }
    }
    if (leafsiz[u] < k) {
        return 0;
    }
    int idx = query(k, 1, s, root[leafDfnMin[u] - 1], root[leafDfnMin[u] + leafsiz[u] - 1]);
    return sorted[idx];
}

void solve() {
    std::cin >> n >> m >> q;
    initAll();
    for (int i = 1; i <= n; i++) {
        std::cin >> node[i];
    }
    for (int i = 1; i <= m; i++) {
        std::cin >> edge[i].u >> edge[i].v >> edge[i].w;
    }
    prepare();
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (father[i] == i) {
            dfs(i, 0);
        }
    }
    root[0] = build(1, s);
    for (int i = 1; i <= n; i++) {
        root[i] = insert(node[leafseg[i]], 1, s, root[i - 1]);
    }
    for (int i = 1, u, x, k, lastAns = 0; i <= q; i++) {
        std::cin >> u >> x >> k;
        u = (u ^ lastAns) % n + 1;
        x = x ^ lastAns;
        k = (k ^ lastAns) % n + 1;
        lastAns = kthMax(u, x, k);
        if (lastAns == 0) {
            std::cout << -1 << "\n";
        } else {
            std::cout << lastAns << "\n";
        }
    }
}

}  // namespace c164_07b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_07b::solve();
    return 0;
}
#endif