// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code05_MaximumSemi1
// 题目：最大半连通子图 · 洛谷 P2272 [ZJOI2007] 最大半连通子图
//   有向图中 u、v 只要一方能到另一方就叫半连通；任意两点半连通的子图叫半连通图。
//   求最大半连通子图的点数，以及这样的子图有多少个（对 x 取余）。
// 题目链接：https://www.luogu.com.cn/problem/P2272
// 原文件  ：src/class190/Code05_MaximumSemi1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximumSemi1.cpp -o Code05
// 说明    ：缩点后图变成 DAG，最大半连通子图 = DAG 上一条链（含 SCC 内部所有点），
//          所以一边按反拓扑序做「最长链 + 方案数」DP，一边把重边去重（重边会重复计数）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_MaximumSemi1 {

    static const int MAXN = 100001;
    static const int MAXM = 1000001;
    inline static int n, m, x;
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccSiz[MAXN];
    inline static int sccCnt;

    // 把 (scc1, scc2) 压进一个 long，排序后去重
    inline static long long edgeArr[MAXM];
    inline static int cnte;

    inline static int indegree[MAXN];
    inline static int dpSum[MAXN];
    inline static int dpCnt[MAXN];

    inline static int ans1, ans2;

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stackArr[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int uu, int st, int ee) {
        stackArr[stacksize][0] = uu;
        stackArr[stacksize][1] = st;
        stackArr[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stackArr[stacksize][0];
        status = stackArr[stacksize][1];
        e = stackArr[stacksize][2];
    }

    static void addEdge(int uu, int v) {
        nxt[++cntg] = head[uu];
        to[cntg] = v;
        head[uu] = cntg;
    }

    // 递归版，java 会爆栈，C++ 深链也要加大栈
    static void tarjan1(int uu) {
        dfn[uu] = low[uu] = ++cntd;
        sta[++top] = uu;
        for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[uu] = min(low[uu], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[uu] = min(low[uu], dfn[v]);
                }
            }
        }
        if (dfn[uu] == low[uu]) {
            sccCnt++;
            sccSiz[sccCnt] = 0;
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
                sccSiz[sccCnt]++;
            } while (popv != uu);
        }
    }

    // 迭代版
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
                }
                if (status == 1 && belong[v] == 0) {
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
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    sccSiz[sccCnt] = 0;
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                        sccSiz[sccCnt]++;
                    } while (popv != u);
                }
            }
        }
    }

    static void condense() {
        cntg = 0;
        cnte = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 != scc2) {
                edgeArr[++cnte] = ((long long) scc1 << 32) | (unsigned int) scc2;
            }
        }
        sort(edgeArr + 1, edgeArr + cnte + 1);
        long long pre = 0, cur;
        for (int i = 1; i <= cnte; i++) {
            cur = edgeArr[i];
            if (cur != pre) {
                int scc1 = (int)(cur >> 32);
                int scc2 = (int)(cur & 0xffffffffLL);
                indegree[scc2]++;
                addEdge(scc1, scc2);
                pre = cur;
            }
        }
    }

    static void dpOnDAG() {
        for (int uu = sccCnt; uu > 0; uu--) {
            if (indegree[uu] == 0) {
                dpSum[uu] = sccSiz[uu];
                dpCnt[uu] = 1;
            }
            for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
                int v = to[ee];
                if (dpSum[v] < dpSum[uu] + sccSiz[v]) {
                    dpSum[v] = dpSum[uu] + sccSiz[v];
                    dpCnt[v] = dpCnt[uu];
                } else if (dpSum[v] == dpSum[uu] + sccSiz[v]) {
                    dpCnt[v] = (dpCnt[v] + dpCnt[uu]) % x;
                }
            }
        }
        ans1 = ans2 = 0;
        for (int i = 1; i <= sccCnt; i++) {
            if (dpSum[i] > ans1) {
                ans1 = dpSum[i];
                ans2 = dpCnt[i];
            } else if (dpSum[i] == ans1) {
                ans2 = (ans2 + dpCnt[i]) % x;
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_MaximumSemi1;
    cin >> C::n >> C::m >> C::x;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);
            C::tarjan2(i);
        }
    }
    C::condense();
    C::dpOnDAG();
    cout << C::ans1 << '\n';
    cout << C::ans2 << '\n';
    return 0;
}
#endif