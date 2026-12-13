// youyou 的军训，对应 Code02_Training1.java（Java 版转写）
// 图里有 n 个点，m 条无向边，每条边给定不同的边权，图里可能有若干个连通的部分
// 一开始 limit = 0，接下来有 q 条操作，每种操作的格式如下
// 操作 1 x   : 所有修改操作生效，然后 limit 设置成 x
// 操作 2 x   : 从点 x 出发，只能走 边权 >= limit 的边，查询最多到达几个点
// 操作 3 x y : 第 x 条边的边权修改为 y，不是立刻生效，等到下次操作 1 发生时生效
// 题目保证边权不管如何修改，所有边权都不相等，并且每条边的边权排名不发生变化
// 1 <= n、m、q <= 4 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9638
//
// 转写说明：
//   1. 保留 Java 版的二维 edge 数组（u、v、w、边编号）和 qsort，按边权降序建重构树；
//   2. 保留「递归 dfs1 作对照 + main 用迭代 dfs2」以及迭代版 find（原注释说递归 find 会爆栈）；
//   3. Java 的 FastIO 换成 cin/cout；
//   4. 新增 initAll()：cntg / cntu / cntp / head / edgeToTree 都要清，否则反复调用 solve() 会读到上一轮脏数据。

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace c164_02a {

constexpr int MAXK = 800001;
constexpr int MAXM = 400001;
constexpr int MAXP = 20;

int n, m, q;

// 每条边的信息，节点 u、节点 v、边权 w、边的编号 i
int edge[MAXM][4];
// 边的编号对应重构树上的点的编号
int edgeToTree[MAXM];

// 边权的修改操作先不生效，等到下次操作 1 发生时生效
// 修改了哪些边
int pendEdge[MAXM];
// 修改成了什么边权
int pendVal[MAXM];
// 修改操作的个数
int cntp = 0;

// 并查集
int father[MAXK];
int stackc[MAXK];

// Kruskal 重构树
int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
int nodeKey[MAXK];
int cntu = 0;

// 树上 dfs，Kruskal 重构树的节点，子树上面有几个叶节点
int leafsiz[MAXK];
// 树上 dfs，Kruskal 重构树的节点，倍增表
int stjump[MAXK][MAXP];

// 迭代版 dfs 的手写栈
int ufe[MAXK][3];
int stacksize, u, f, e;

// 并查集的 find 方法，原 Java 注释：需要改成迭代版不然会爆栈
int find(int i) {
    int size = 0;
    while (i != father[i]) {
        stackc[size++] = i;
        i = father[i];
    }
    while (size > 0) {
        father[stackc[--size]] = i;
    }
    return i;
}

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

// 按边权降序（qsort 比较 int[4] 的第三个元素）
int cmpEdgeW(const void *a, const void *b) {
    const int *x = static_cast<const int *>(a);
    const int *y = static_cast<const int *>(b);
    return (x[2] < y[2]) - (x[2] > y[2]);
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
            edgeToTree[edge[i][3]] = cntu;
        }
    }
}

// dfs1 是递归函数，原 Java 注释说需要改成迭代版；这里递归版留着作对照
void dfs1(int cu, int fa) {
    stjump[cu][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[cu][p] = stjump[stjump[cu][p - 1]][p - 1];
    }
    for (int ee = head[cu]; ee > 0; ee = nxt[ee]) {
        dfs1(to[ee], cu);
    }
    if (cu <= n) {
        leafsiz[cu] = 1;
    } else {
        leafsiz[cu] = 0;
    }
    for (int ee = head[cu]; ee > 0; ee = nxt[ee]) {
        leafsiz[cu] += leafsiz[to[ee]];
    }
}

void push(int cu, int cf, int ce) {
    ufe[stacksize][0] = cu;
    ufe[stacksize][1] = cf;
    ufe[stacksize][2] = ce;
    stacksize++;
}

void pop() {
    --stacksize;
    u = ufe[stacksize][0];
    f = ufe[stacksize][1];
    e = ufe[stacksize][2];
}

// dfs2 是 dfs1 的迭代版：第一次出栈时建倍增表，最后一次出栈（没有孩子可走）时汇总 leafsiz
void dfs2(int cur, int fa) {
    stacksize = 0;
    push(cur, fa, -1);
    while (stacksize > 0) {
        pop();
        if (e == -1) {
            stjump[u][0] = f;
            for (int p = 1; p < MAXP; p++) {
                stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
            }
            e = head[u];
        } else {
            e = nxt[e];
        }
        if (e != 0) {
            push(u, f, e);
            push(to[e], u, -1);
        } else {
            if (u <= n) {
                leafsiz[u] = 1;
            } else {
                leafsiz[u] = 0;
            }
            for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                leafsiz[u] += leafsiz[to[ei]];
            }
        }
    }
}

// 从 u 往上爬，只要祖先的点权还 >= limit 就继续爬，最后落在的点，子树叶节点数就是答案
int query(int cu, int limit) {
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[cu][p] > 0 && nodeKey[stjump[cu][p]] >= limit) {
            cu = stjump[cu][p];
        }
    }
    return leafsiz[cu];
}

void solve() {
    std::cin >> n >> m >> q;
    initAll();
    for (int i = 1; i <= m; i++) {
        std::cin >> edge[i][0] >> edge[i][1] >> edge[i][2];
        edge[i][3] = i;
    }
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (i == father[i]) {
            dfs2(i, 0);
        }
    }
    int op, x, y, limit = 0;
    for (int i = 1; i <= q; i++) {
        std::cin >> op;
        if (op == 1) {
            // 收集的修改操作生效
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
            // 收集修改操作；不是重构树上的边（非树边）改了也影响不了连通性，直接忽略
            if (edgeToTree[x] != 0) {
                pendEdge[++cntp] = x;
                pendVal[cntp] = y;
            }
        }
    }
}

}  // namespace c164_02a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_02a::solve();
    return 0;
}
#endif
