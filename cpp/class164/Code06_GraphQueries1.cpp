// 删边和查询，对应 Code06_GraphQueries1.java（Java 版转写）
// 图里有 n 个点，m 条无向边，初始点权互不相同，图可能有若干连通块
// 操作 1 x : 找到 x 所在连通块中点权最大的点 y，输出它的点权，然后把 y 的点权改为 0
// 操作 2 x : 删掉第 x 条边
// 1 <= n <= 2 * 10^5，1 <= m <= 3 * 10^5，1 <= q <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1416D
// 测试链接 : https://codeforces.com/problemset/problem/1416/D
//
// 转写说明：
//   1. 保留 Java 版的二维 edge、ques 数组；
//   2. 删边在线做不了，所以 prepare() 反着来：先把被删的边权重记 -1，剩下的边按编号
//      1.. 赋权；再从操作 q 到 1 倒序，把被删的边依次赋 ++weight —— 越早删的边权重越大；
//   3. Kruskal 重构树按「边权」升序建（等价于按「删边时间」倒序合并），
//      于是「当前连通的点集」= 往上爬到 nodeKey <= limit 的最高祖先所在的子树，limit 从 m 开始每删一条边减一；
//   4. 线段树下标是 dfn，维护「点权最大的叶子的 dfn」，修改即把该点权置 0 后沿路 up，和 Java 版一致；
//   5. Java 的 FastIO 换成 cin/cout；新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace c164_06a {

constexpr int MAXN = 200001;
constexpr int MAXK = 400001;
constexpr int MAXM = 300001;
constexpr int MAXQ = 500001;
constexpr int MAXP = 20;

int n, m, q;

// 节点值的数组，需要记录，线段树也要使用
int node[MAXN];
// 所有边的数组，逆序处理删除操作，设置每条边的权值
int edge[MAXM][3];
// 记录所有操作
int ques[MAXQ][2];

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

// 线段树的下标是 dfn 序号，维护范围内，拥有最大点权的 dfn 序号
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
        if (ques[i][0] == 2) {
            edge[ques[i][1]][2] = -1;
        }
    }
    int weight = 0;
    for (int i = 1; i <= m; i++) {
        if (edge[i][2] != -1) {
            edge[i][2] = ++weight;
        }
    }
    for (int i = q; i >= 1; i--) {
        if (ques[i][0] == 2) {
            edge[ques[i][1]][2] = ++weight;
        }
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

// dfn 序号为 jobi，点权更新成 jobv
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

// dfn 范围 [jobl..jobr]，哪个节点拥有最大点权，返回该节点的 dfn 序号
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
        std::cin >> edge[i][0] >> edge[i][1];
        edge[i][2] = 0;
    }
    for (int i = 1; i <= q; i++) {
        std::cin >> ques[i][0] >> ques[i][1];
    }
    prepare();
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (i == father[i]) {
            dfs(i, 0);
        }
    }
    build(1, n, 1);
    int limit = m;
    for (int i = 1; i <= q; i++) {
        if (ques[i][0] == 1) {
            std::cout << queryAndUpdate(ques[i][1], limit) << "\n";
        } else {
            limit--;
        }
    }
}

}  // namespace c164_06a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_06a::solve();
    return 0;
}
#endif
