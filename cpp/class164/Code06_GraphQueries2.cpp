// 删边和查询 —— Code06_GraphQueries2.java 里被注释掉的 C++ 段放开、按规范整理
// n 个点、m 条无向边、点权互不相同；操作 1 x 输出 x 所在连通块最大点权并把该点权置 0，
// 操作 2 x 删掉第 x 条边
// 1 <= n <= 2 * 10^5，1 <= m <= 3 * 10^5，1 <= q <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1416D
// 测试链接 : https://codeforces.com/problemset/problem/1416/D
//
// 与 1.cpp 逻辑完全一样，只是写法换成 struct Edge / struct Query / std::sort。
// 新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <iostream>

namespace c164_06b {

struct Edge {
    int u, v, w;
};

struct Query {
    int op, x;
};

bool cmpEdgeW(Edge a, Edge b) {
    return a.w < b.w;
}

constexpr int MAXN = 200001;
constexpr int MAXK = 400001;
constexpr int MAXM = 300001;
constexpr int MAXQ = 500001;
constexpr int MAXP = 20;

int n, m, q;
int node[MAXN];
Edge edge[MAXM];
Query ques[MAXQ];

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

int maxValueDfn[MAXN << 2];

void initAll() {
    cntu = n;
    cntg = 0;
    cntd = 0;
    std::fill(head + 1, head + 2 * n + 1, 0);
    // 让 solve() 可以被连续调用（对拍要用），评测时只跑一次，多清一遍无害
    std::fill(nodeKey, nodeKey + 2 * n, 0);
    std::fill(leafsiz, leafsiz + 2 * n, 0);
    std::fill(leafDfnMin, leafDfnMin + 2 * n, 0);
    std::fill(leafseg, leafseg + 2 * n, 0);
    std::fill(maxValueDfn + 1, maxValueDfn + 4 * n + 2, 0);
    for (int i = 0; i < 2 * n; i++) {
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
}

void prepare() {
    for (int i = 1; i <= q; i++) {
        if (ques[i].op == 2) {
            edge[ques[i].x].w = -1;
        }
    }
    int weight = 0;
    for (int i = 1; i <= m; i++) {
        if (edge[i].w != -1) {
            edge[i].w = ++weight;
        }
    }
    for (int i = q; i >= 1; i--) {
        if (ques[i].op == 2) {
            edge[ques[i].x].w = ++weight;
        }
    }
}

int find(int i) {
    if (father[i] != i) {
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

int getAncestor(int u, int limit) {
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[u][p] > 0 && nodeKey[stjump[u][p]] <= limit) {
            u = stjump[u][p];
        }
    }
    return u;
}

void up(int i) {
    int l = i << 1;
    int r = i << 1 | 1;
    if (node[leafseg[maxValueDfn[l]]] > node[leafseg[maxValueDfn[r]]]) {
        maxValueDfn[i] = maxValueDfn[l];
    } else {
        maxValueDfn[i] = maxValueDfn[r];
    }
}

void build(int l, int r, int i) {
    if (l == r) {
        maxValueDfn[i] = l;
    } else {
        int mid = (l + r) / 2;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
}

void update(int jobi, int jobv, int l, int r, int i) {
    if (l == r) {
        node[leafseg[jobi]] = jobv;
    } else {
        int mid = (l + r) / 2;
        if (jobi <= mid) {
            update(jobi, jobv, l, mid, i << 1);
        } else {
            update(jobi, jobv, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}

int query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return maxValueDfn[i];
    }
    int mid = (l + r) / 2;
    int ldfn = 0, rdfn = 0;
    if (jobl <= mid) {
        ldfn = query(jobl, jobr, l, mid, i << 1);
    }
    if (jobr > mid) {
        rdfn = query(jobl, jobr, mid + 1, r, i << 1 | 1);
    }
    if (node[leafseg[ldfn]] > node[leafseg[rdfn]]) {
        return ldfn;
    }
    return rdfn;
}

int queryAndUpdate(int x, int limit) {
    int anc = getAncestor(x, limit);
    int dfn = query(leafDfnMin[anc], leafDfnMin[anc] + leafsiz[anc] - 1, 1, n, 1);
    int ans = node[leafseg[dfn]];
    update(dfn, 0, 1, n, 1);
    return ans;
}

void solve() {
    std::cin >> n >> m >> q;
    initAll();
    for (int i = 1; i <= n; i++) {
        std::cin >> node[i];
    }
    for (int i = 1; i <= m; i++) {
        std::cin >> edge[i].u >> edge[i].v;
        edge[i].w = 0;
    }
    for (int i = 1; i <= q; i++) {
        std::cin >> ques[i].op >> ques[i].x;
    }
    prepare();
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (father[i] == i) {
            dfs(i, 0);
        }
    }
    build(1, n, 1);
    int limit = m;
    for (int i = 1; i <= q; i++) {
        if (ques[i].op == 1) {
            std::cout << queryAndUpdate(ques[i].x, limit) << "\n";
        } else {
            limit--;
        }
    }
}

}  // namespace c164_06b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_06b::solve();
    return 0;
}
#endif
