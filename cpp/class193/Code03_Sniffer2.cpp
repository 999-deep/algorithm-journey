// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code03_Sniffer2
// 题目：嗅探器 · 洛谷 P5058 [ZJOI2004] 嗅探器
//   与 Code03_Sniffer1 同一题，这里用递归版 Tarjan。
// 题目链接：https://www.luogu.com.cn/problem/P5058
// 原文件  ：src/class193/Code03_Sniffer2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Sniffer2.cpp -o Code03_2
// 说明    ：ACM 模式，边表以 "0 0" 结束，最后一行是 a b。
//           递归深度上限 n = 2*10^5，最坏是一条长链：
//           本文件按原 C++ 代码保留递归，评测机栈一般够用；
//           若担心爆栈，参考 Code03_Sniffer1 的迭代写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Sniffer2 {

    static const int MAXN = 200001;

    static const int MAXM = 500001;

    inline static int n, a, b;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static bool isKey[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版 Tarjan
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u] && u != a && u != b && dfn[b] >= dfn[v]) {
                    isKey[u] = true;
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
    using C = Code03_Sniffer2;
    cin >> C::n;
    int u, v;
    cin >> u >> v;
    while (u != 0 || v != 0) {
        C::addEdge(u, v);
        C::addEdge(v, u);
        cin >> u >> v;
    }
    cin >> C::a >> C::b;
    C::tarjan(C::a);
    int ans = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::isKey[i]) {
            ans = i;
            break;
        }
    }
    if (ans == 0) {
        cout << "No solution" << "\n";
    } else {
        cout << ans << "\n";
    }
    return 0;
}
#endif