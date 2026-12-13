// 边权上限内第 k 大点权，对应 Code07_Peaks1.java（Java 版转写）
// 图里有 n 个点，m 条无向边，点有点权、边有边权，图可能有若干个连通块
// 查询 u x k : 从 u 出发只能走权值 <= x 的边，所有能到达的点中第 k 大点权；不存在输出 -1
// 1 <= n <= 10^5，0 <= m、q <= 5 * 10^5，点权、边权 <= 10^9，强制在线
// 测试链接 : https://www.luogu.com.cn/problem/P7834
//
// 原 Java 注释：逻辑一定正确但过不了（空间按 C++ 标准卡），Code07_Peaks2 是 C++ 版。
//
// 转写说明：
//   1. 点权离散化：sorted 排序去重得 s，kth() 二分把每个点权换成排名（值域线段树的下标）；
//   2. 边权升序建 Kruskal 重构树，「只能走 <= x 的边」= 爬到 nodeKey <= x 的最高祖先所在子树，
//      叶子 dfn 连续 -> 区间 [leafDfnMin, leafDfnMin + leafsiz - 1]；
//   3. 在这个 dfn 序列上建可持久化值域线段树，区间第 k 大 = 两版本相减后优先走右儿子；
//   4. Java 的 FastIO 换成 cin/cout；新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace c164_07a {

constexpr int MAXN = 100001;
constexpr int MAXK = 200001;
constexpr int MAXM = 500001;
constexpr int MAXT = MAXN * 40;
constexpr int MAXP = 20;

int n, m, q, s;

int node[MAXN];
int sorted[MAXN];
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

// 倍增表
int stjump[MAXK][MAXP];
// 子树上的叶节点个数
int leafsiz[MAXK];
// 子树上叶节点的 dfn 序号最小值
int leafDfnMin[MAXK];
// leafseg[i] = j，表示 dfn 序号为 i 的叶节点，原始编号为 j
int leafseg[MAXK];
// dfn 的计数
int cntd = 0;

// 可持久化线段树：下标是数值，所以是值域线段树
// 数值范围 [l..r] 上一共有几个数字，就是 numcnt 的含义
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
    if (i != father[i]) {
        father[i] = find(father[i]);
    }
    return father[i];
}

// 升序
int cmpEdgeW(const void *a, const void *b) {
    const int *x = static_cast<const int *>(a);
    const int *y = static_cast<const int *>(b);
    return (x[2] > y[2]) - (x[2] < y[2]);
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

// 可持久化线段树的 build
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

// 数值范围 [l..r]，加了一个数字 jobi，生成新版本的可持久化线段树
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

// 前版本 pre，后版本 post，两版本做差得到数值范围 [l..r] 的词频，查询第 jobk 大的数字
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
        std::cin >> edge[i][0] >> edge[i][1] >> edge[i][2];
    }
    prepare();
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (i == father[i]) {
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

}  // namespace c164_07a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_07a::solve();
    return 0;
}
#endif