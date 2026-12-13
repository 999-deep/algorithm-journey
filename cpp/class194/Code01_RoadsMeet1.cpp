// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code01_RoadsMeet1
// 题目：道路相遇 · 洛谷 P4320
//   无向连通图，q 次询问 x y：从 x 到 y 无论怎么走都一定会经过的点有几个，
//   起点和终点也算必经点。
//   1 <= n <= 5e5，1 <= m <= 1e6，1 <= q <= 5e5
// 题目链接：https://www.luogu.com.cn/problem/P4320
// 原文件  ：src/class194/Code01_RoadsMeet1.java（java 版，含迭代写法）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_RoadsMeet1.cpp -o Code01_RoadsMeet1
// 说明    ：ACM 模式。tarjan 建圆方树 -> 倍增求 lca -> 答案 = 树上距离/2+1。
//           本文件同时保留了递归版 tarjan1 / dfs1 和迭代版 tarjan2 / dfs2，
//           main 里调用的是迭代版（和原 java 一致），因为 n=5e5 时递归会爆栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_RoadsMeet1 {

    static const int MAXN = 500001;
    static const int MAXM = 1000001;
    static const int MAXP = 20;

    inline static int n, m, q, cntn;

    // 原图的链式前向星
    inline static int head1[MAXN];
    inline static int next1[MAXM << 1];
    inline static int to1[MAXM << 1];
    inline static int cnt1;

    // 圆方树的链式前向星
    inline static int head2[MAXN << 1];
    inline static int next2[MAXM << 2];
    inline static int to2[MAXM << 2];
    inline static int cnt2;

    // tarjan 算法
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    // 圆方树建立深度表和倍增表
    inline static int dep[MAXN << 1];
    inline static int stjump[MAXN << 1][MAXP];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    // 每行 4 个字段：节点、状态(-1 刚进 / 0 子节点回来了 / 1 边已走过)、父亲、当前边
    inline static int stack[MAXN << 1][4];
    inline static int u, status, fa, e;
    inline static int stacksize;

    static void push(int u, int status, int fa, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = status;
        stack[stacksize][2] = fa;
        stack[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        status = stack[stacksize][1];
        fa = stack[stacksize][2];
        e = stack[stacksize][3];
    }

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        head2[u] = cnt2;
    }

    // 递归版，tarjan 算法建立圆方树
    // 每个点双连通分量建一个方点，方点和分量里的每个圆点连边
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    cntn++;
                    addEdge2(cntn, u);
                    addEdge2(u, cntn);
                    int pop_;
                    do {
                        pop_ = sta[top--];
                        addEdge2(cntn, pop_);
                        addEdge2(pop_, cntn);
                    } while (pop_ != v);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版，tarjan 算法建立圆方树
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, 0, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head1[u];
            } else {
                v = to1[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u]) {
                        cntn++;
                        addEdge2(cntn, u);
                        addEdge2(u, cntn);
                        int pop_;
                        do {
                            pop_ = sta[top--];
                            addEdge2(cntn, pop_);
                            addEdge2(pop_, cntn);
                        } while (pop_ != v);
                    }
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
                e = next1[e];
            }
            if (e != 0) {
                v = to1[e];
                if (dfn[v] == 0) {
                    push(u, 0, 0, e);
                    push(v, -1, 0, -1);
                } else {
                    push(u, 1, 0, e);
                }
            }
        }
    }

    // 递归版，圆方树建立深度表和倍增表
    static void dfs1(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
    }

    // 迭代版，圆方树建立深度表和倍增表
    static void dfs2(int cur, int father) {
        stacksize = 0;
        push(cur, 0, father, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[fa] + 1;
                stjump[u][0] = fa;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head2[u];
            } else {
                e = next2[e];
            }
            if (e != 0) {
                push(u, 0, fa, e);
                if (to2[e] != fa) {
                    push(to2[e], 0, u, -1);
                }
            }
        }
    }

    // 圆方树上，x 和 y 的最低公共祖先
    static int getLca(int x, int y) {
        if (dep[x] < dep[y]) {
            swap(x, y);
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[x][p]] >= dep[y]) {
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return x;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        return stjump[x][0];
    }

    // 圆方树上，x 到 y 路径上的边数
    static int getDist(int x, int y) {
        return dep[x] + dep[y] - 2 * dep[getLca(x, y)];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_RoadsMeet1;
    cin >> C::n >> C::m;
    C::cntn = C::n;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    // C::tarjan1(1);
    C::tarjan2(1);
    // C::dfs1(1, 0);
    C::dfs2(1, 0);
    cin >> C::q;
    for (int i = 1, x, y; i <= C::q; i++) {
        cin >> x >> y;
        // 圆方树上相邻两点一定是一圆一方，所以树上距离必然是偶数
        // 距离/2 就是圆点个数-1（不含终点），再加 1 就是必经点个数
        cout << (C::getDist(x, y) / 2 + 1) << "\n";
    }
    return 0;
}
#endif
