// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code01_CutVertex1
// 题目：割点模版题 · 洛谷 P3388 【模板】割点（割顶）
//   给定 n 个点、m 条边的无向图，不保证连通。
//   先输出割点数量，再按编号从小到大输出所有割点。
// 题目链接：https://www.luogu.com.cn/problem/P3388
// 原文件  ：src/class193/Code01_CutVertex1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CutVertex1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           本文件对应原 java 版：main 里调用迭代版 tarjan2，
//           递归版 tarjan1 也保留，方便对照两种写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CutVertex1 {

    static const int MAXN = 20001;

    static const int MAXM = 100001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static bool cutVertex[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][5];
    inline static int u, root, son, status, e;
    inline static int stacksize;

    static void push(int u, int root, int son, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = root;
        stack[stacksize][2] = son;
        stack[stacksize][3] = status;
        stack[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        root = stack[stacksize][1];
        son = stack[stacksize][2];
        status = stack[stacksize][3];
        e = stack[stacksize][4];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，Tarjan算法求解割点
    static void tarjan1(int u, bool root) {
        dfn[u] = low[u] = ++cntd;
        int son = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                son++;
                tarjan1(v, false);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    if (!root || son >= 2) {
                        cutVertex[u] = true;
                    }
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版，Tarjan算法求解割点
    // 栈帧：(u, root, son, status, e)
    //   status = -1 : 刚进入 u，初始化 dfn/low，e 指向第一条出边
    //   status =  0 : 子树 v 已经处理完，回到 u，用 low[v] 更新
    //   status =  1 : 枚举到一条指向已访问点的边，用 dfn[v] 更新
    static void tarjan2(int node, bool rt) {
        stacksize = 0;
        push(node, rt ? 1 : 0, 0, -1, -1);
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
                    if (low[v] >= dfn[u]) {
                        if (root == 0 || son >= 2) {
                            cutVertex[u] = true;
                        }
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
                    push(u, root, son, 0, e);
                    push(v, 0, 0, -1, -1);
                } else {
                    push(u, root, son, 1, e);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_CutVertex1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // tarjan1(i, true);
            C::tarjan2(i, true);
        }
    }
    int cntCnt = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::cutVertex[i]) {
            cntCnt++;
        }
    }
    cout << cntCnt << "\n";
    for (int i = 1; i <= C::n; i++) {
        if (C::cutVertex[i]) {
            cout << i << " ";
        }
    }
    cout << "\n";
    return 0;
}
#endif