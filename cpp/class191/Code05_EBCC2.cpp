// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code05_EBCC2
// 题目：边双连通分量模版题（作者给出的 C++ 版）· 洛谷 P8436
//   n 个点、m 条边的无向图，可能有重边、自环、多个连通区。
//   先输出边双连通分量总数，再逐个输出点数 + 点编号。
// 题目链接：https://www.luogu.com.cn/problem/P8436
// 原文件  ：src/class191/Code05_EBCC2.java（原文件内容就是注释着的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_EBCC2.cpp -o Code05_2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           纯递归版，n = 5 * 10^5 的链上会爆栈，过大边界用 Code05_EBCC1.cpp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 边双连通分量模版题，作者 C++ 版
struct Code05_EBCC2 {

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

    inline static int ebccSiz[MAXN];
    inline static int ebccArr[MAXN];
    inline static int ebccl[MAXN];
    inline static int ebccr[MAXN];
    inline static int idx;
    inline static int ebccCnt;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            ebccSiz[ebccCnt] = 0;
            ebccl[ebccCnt] = idx + 1;
            int pop;
            do {
                pop = sta[top--];
                ebccSiz[ebccCnt]++;
                ebccArr[++idx] = pop;
            } while (pop != u);
            ebccr[ebccCnt] = idx;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_EBCC2;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::addEdge(a, b);
        C::addEdge(b, a);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i, 0);
        }
    }
    cout << C::ebccCnt << '\n';
    for (int i = 1; i <= C::ebccCnt; i++) {
        cout << C::ebccSiz[i] << '\n';
        for (int j = C::ebccl[i]; j <= C::ebccr[i]; j++) {
            cout << C::ebccArr[j] << " ";
        }
        cout << '\n';
    }
    return 0;
}
#endif