// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code01_CutVertex2
// 题目：割点模版题 · 洛谷 P3388 【模板】割点（割顶）
//   与 Code01_CutVertex1 同一题，这里用递归版 Tarjan。
// 题目链接：https://www.luogu.com.cn/problem/P3388
// 原文件  ：src/class193/Code01_CutVertex2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CutVertex2.cpp -o Code01_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           递归深度 = 图的 DFS 树深度，上限 n = 2*10^4，
//           这个规模递归完全安全，不需要改迭代。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CutVertex2 {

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

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，Tarjan算法求解割点
    static void tarjan(int u, bool root) {
        dfn[u] = low[u] = ++cntd;
        int son = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                son++;
                tarjan(v, false);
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

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_CutVertex2;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i, true);
        }
    }
    int cutCnt = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::cutVertex[i]) {
            cutCnt++;
        }
    }
    cout << cutCnt << "\n";
    for (int i = 1; i <= C::n; i++) {
        if (C::cutVertex[i]) {
            cout << i << " ";
        }
    }
    cout << "\n";
    return 0;
}
#endif