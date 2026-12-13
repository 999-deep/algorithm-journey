// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code04_VBCC2
// 题目：点双连通分量模版题1 · 洛谷 P8435 【模板】点双连通分量
//   与 Code04_VBCC1 同一题，这里用递归版 Tarjan。
// 题目链接：https://www.luogu.com.cn/problem/P8435
// 原文件  ：src/class193/Code04_VBCC2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_VBCC2.cpp -o Code04_2
// 说明    ：ACM 模式，提交时类名改 Main。
//           注意递归深度：本题 n 到 5*10^5，最坏是一条长链，
//           递归深度等于链长。原 C++ 代码就是递归写法，这里保留；
//           实测本机默认栈能跑 5*10^5 的链，但真怕爆栈就用
//           Code04_VBCC1 的迭代版本。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_VBCC2 {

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

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版 Tarjan 求点双连通分量
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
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

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_VBCC2;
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
                C::tarjan(i);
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