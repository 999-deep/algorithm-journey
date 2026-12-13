// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code01_CutEdge2
// 题目：割边模版题1（作者给出的 C++ 版，逻辑与 java 版完全一样） · 洛谷 U582665
//   给定 n 个点、m 条边的无向图，可能有重边、自环、多个连通区，
//   先输出割边总数，再按边编号从小到大输出所有割边。
// 题目链接：https://www.luogu.com.cn/problem/U582665
// 原文件  ：src/class191/Code01_CutEdge2.java（原文件内容就是注释着的 C++，
//           这里把它恢复成可编译的 .cpp，并统一成同样的 struct 形式）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CutEdge2.cpp -o Code01_2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           注意：这一版是纯递归 tarjan，n = 5 * 10^5 的链上会爆栈，
//           要过大边界请用 Code01_CutEdge1.cpp 的迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 割边模版题1，作者 C++ 版
struct Code01_CutEdge2 {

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

    inline static bool cutEdge[MAXM];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
                if (low[v] > dfn[u]) {
                    cutEdge[e >> 1] = true;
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
    using C = Code01_CutEdge2;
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
    int ansCnt = 0;
    for (int i = 1; i <= C::m; i++) {
        if (C::cutEdge[i]) {
            ansCnt++;
        }
    }
    cout << ansCnt << '\n';
    for (int i = 1; i <= C::m; i++) {
        if (C::cutEdge[i]) {
            cout << i << " ";
        }
    }
    cout << '\n';
    return 0;
}
#endif