// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code02_Electricity1
// 题目：电力 · LOJ 10103 / POJ 2117 Electricity
//   给定 n 个点、m 条边的无向图，点编号 0 ~ n-1，不保证连通。
//   最多删掉一个点，问剩下的连通块最多有多少个。
// 题目链接：https://loj.ac/p/10103
//           http://poj.org/problem?id=2117
// 原文件  ：src/class193/Code02_Electricity1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Electricity1.cpp -o Code02_1
// 说明    ：ACM 模式，多组数据，读到 "0 0" 结束；提交时类名改 Main。
//           main 调用迭代版 tarjan2，递归版 tarjan1 保留作对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_Electricity1 {

    static const int MAXN = 10001;

    static const int MAXM = 20001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int block, ans;

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][6];
    inline static int u, root, son, cut, status, e;
    inline static int stacksize;

    static void push(int u, int root, int son, int cut, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = root;
        stack[stacksize][2] = son;
        stack[stacksize][3] = cut;
        stack[stacksize][4] = status;
        stack[stacksize][5] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        root = stack[stacksize][1];
        son = stack[stacksize][2];
        cut = stack[stacksize][3];
        status = stack[stacksize][4];
        e = stack[stacksize][5];
    }

    static void prepare() {
        cntg = cntd = block = ans = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = dfn[i] = low[i] = 0;
        }
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    // cut 记录 u 有几个儿子满足 low[v] >= dfn[u]，删掉 u 之后
    // 这些儿子各自变成独立连通块，所以删 u 得到 cut + 1 块；
    // 若 u 是 DFS 树根，则得到 son 块（根自己没有"上面"那一块）
    static void tarjan1(int u, bool root) {
        dfn[u] = low[u] = ++cntd;
        int son = 0, cut = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                son++;
                tarjan1(v, false);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u] && !root) {
                    cut++;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (root) {
            ans = max(ans, son);
        } else {
            ans = max(ans, cut + 1);
        }
    }

    // 迭代版
    static void tarjan2(int node, bool rt) {
        stacksize = 0;
        push(node, rt ? 1 : 0, 0, 0, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u] && root == 0) {
                        cut++;
                    }
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    son++;
                    push(u, root, son, cut, 0, e);
                    push(v, 0, 0, 0, -1, -1);
                } else {
                    push(u, root, son, cut, 1, e);
                }
            } else {
                if (root == 1) {
                    ans = max(ans, son);
                } else {
                    ans = max(ans, cut + 1);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Electricity1;
    cin >> C::n >> C::m;
    while (C::n != 0 || C::m != 0) {
        C::prepare();
        for (int i = 1, u, v; i <= C::m; i++) {
            cin >> u >> v;
            u++;
            v++;
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        for (int i = 1; i <= C::n; i++) {
            if (C::dfn[i] == 0) {
                C::block++;
                // tarjan1(i, true);
                C::tarjan2(i, true);
            }
        }
        // 原来 block 个连通块，删掉最划算的点后多出 ans-1 块
        cout << C::block + (C::ans - 1) << "\n";
        cin >> C::n >> C::m;
    }
    return 0;
}
#endif