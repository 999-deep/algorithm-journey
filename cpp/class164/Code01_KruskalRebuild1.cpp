// Kruskal 重构树模版题，对应 Code01_KruskalRebuild1.java（Java 版转写）
// 图里有 n 个点，m 条无向边，每条边给定边权，图里可能有若干个连通的部分
// 一共有 q 条查询，每条查询都是如下的格式
// 查询 x y : 点 x 和点 y 希望连通起来，其中的最大边权希望尽量小，打印这个值
//            如果怎样都无法联通，打印 "impossible"
// 1 <= n <= 10^5
// 1 <= m <= 3 * 10^5
// 1 <= q <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2245
//
// 转写说明：
//   1. 保留 Java 版的二维 edge 数组和 qsort —— C++ 的 std::sort 不能整体赋值 int[3]，
//      qsort 按字节搬移，正好可以排这种行数组；
//   2. 保留 Java 版「递归 dfs1 留作对照，main 里用迭代 dfs2」的结构（注释里那句
//      "C++实现不需要" 说的是 C++ 栈大，这里两份都留着，便于对照）；
//   3. Java 的 FastIO 换成 cin/cout，同步在 main 里关掉；
//   4. 新增 initAll()：把 cntg / head 的清零集中起来，方便 tests.cpp 反复调用 solve()。

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace c164_01a {

constexpr int MAXK = 200001;
constexpr int MAXM = 300001;
constexpr int MAXP = 20;

int n, m, q;

// 每条边有三个信息，节点 u、节点 v、边权 w
int edge[MAXM][3];

// 并查集
int father[MAXK];
// Kruskal 重构树的建图
int head[MAXK];
int nxt[MAXK];
int to[MAXK];
int cntg = 0;
// Kruskal 重构树上，节点的权值
int nodeKey[MAXK];
// Kruskal 重构树上，点的数量
int cntu = 0;

// Kruskal 重构树上，dfs 过程建立的信息
int dep[MAXK];
int stjump[MAXK][MAXP];

// 迭代版 dfs 的手写栈
int ufe[MAXK][3];
int stacksize, u, f, e;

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

// 按边权升序（qsort 的比较器，比较的是 int[3] 的第三个元素）
int cmpEdgeW(const void *a, const void *b) {
    const int *x = static_cast<const int *>(a);
    const int *y = static_cast<const int *>(b);
    return (x[2] > y[2]) - (x[2] < y[2]);
}

void initAll() {
    cntg = 0;
    cntu = 0;
    std::fill(head + 1, head + 2 * n + 1, 0);
    // 评测时程序只跑一次，这里额外清一遍按点下标存的状态，
    // 是为了让 solve() 可以被连续调用多次（对拍程序要用）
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

// dfs1 是递归函数，原 Java 注释说"需要改成迭代版不然会爆栈"；这里递归版留着作对照
void dfs1(int u, int fa) {
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int ee = head[u]; ee > 0; ee = nxt[ee]) {
        dfs1(to[ee], u);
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

// dfs2 是 dfs1 的迭代版
void dfs2(int cur, int fa) {
    stacksize = 0;
    push(cur, fa, -1);
    while (stacksize > 0) {
        pop();
        if (e == -1) {
            dep[u] = dep[f] + 1;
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
        }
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
        std::cin >> edge[i][0] >> edge[i][1] >> edge[i][2];
    }
    kruskalRebuild();
    for (int i = 1; i <= cntu; i++) {
        if (i == father[i]) {
            dfs2(i, 0);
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

}  // namespace c164_01a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_01a::solve();
    return 0;
}
#endif
