// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code04_VBCC1
// 题目：点双连通分量模版题1 · 洛谷 P8435 【模板】点双连通分量
//   给定 n 个点、m 条边的无向图，建图时忽略自环。
//   输出点双连通分量个数，再输出每个分量的大小和节点编号（顺序随意）。
//   每个孤立点单独算一个点双连通分量。
// 题目链接：https://www.luogu.com.cn/problem/P8435
// 原文件  ：src/class193/Code04_VBCC1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_VBCC1.cpp -o Code04_1
// 说明    ：ACM 模式，提交时类名改 Main。main 调迭代版 tarjan2。
//           本题 n 到 5*10^5、m 到 2*10^6，所有大数组都放静态区，
//           不占栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_VBCC1 {

    static const int MAXN = 500001;

    static const int MAXM = 2000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int vbccSiz[MAXN];
    inline static int vbccArr[MAXN << 1];
    inline static int vbccl[MAXN];
    inline static int vbccr[MAXN];
    inline static int idx;
    inline static int vbccCnt;

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int u, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = status;
        stack[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        status = stack[stacksize][1];
        e = stack[stacksize][2];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，Tarjan算法求解点双连通分量
    // 关键在 low[v] >= dfn[u]：一旦成立，u 就是这一层的"入口"，
    // 把边栈里从 v 开始的一段点全部弹出，加上 u，构成一个点双。
    // 注意 u 会被它参与的每个点双重复计入，这是点双的性质。
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    vbccCnt++;
                    vbccSiz[vbccCnt] = 1;
                    vbccArr[++idx] = u;
                    vbccl[vbccCnt] = idx;
                    int pv;
                    do {
                        pv = sta[top--];
                        vbccSiz[vbccCnt]++;
                        vbccArr[++idx] = pv;
                    } while (pv != v);
                    vbccr[vbccCnt] = idx;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版，Tarjan算法求解点双连通分量
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u]) {
                        vbccCnt++;
                        vbccSiz[vbccCnt] = 1;
                        vbccArr[++idx] = u;
                        vbccl[vbccCnt] = idx;
                        int pv;
                        do {
                            pv = sta[top--];
                            vbccSiz[vbccCnt]++;
                            vbccArr[++idx] = pv;
                        } while (pv != v);
                        vbccr[vbccCnt] = idx;
                    }
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_VBCC1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        if (u != v) {
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            if (C::head[i] == 0) {
                C::vbccCnt++;
                C::vbccSiz[C::vbccCnt] = 1;
                C::vbccArr[++C::idx] = i;
                C::vbccl[C::vbccCnt] = C::vbccr[C::vbccCnt] = C::idx;
            } else {
                // tarjan1(i);
                C::tarjan2(i);
            }
        }
    }
    cout << C::vbccCnt << "\n";
    for (int i = 1; i <= C::vbccCnt; i++) {
        cout << C::vbccSiz[i] << "\n";
        for (int j = C::vbccl[i]; j <= C::vbccr[i]; j++) {
            cout << C::vbccArr[j] << " ";
        }
        cout << "\n";
    }
    return 0;
}
#endif