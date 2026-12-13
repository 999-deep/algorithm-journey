// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code02_Electricity2
// 题目：电力 · LOJ 10103 / POJ 2117 Electricity
//   与 Code02_Electricity1 同一题，这里用递归版 Tarjan。
// 题目链接：https://loj.ac/p/10103
//           http://poj.org/problem?id=2117
// 原文件  ：src/class193/Code02_Electricity2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Electricity2.cpp -o Code02_2
// 说明    ：ACM 模式，多组数据，读到 "0 0" 结束；提交时类名改 Main。
//           递归深度上限 n = 10^4，安全。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_Electricity2 {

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

    // 递归版 Tarjan：一次 DFS 顺手算出「删掉哪个点最划算」
    static void tarjan(int u, bool root) {
        dfn[u] = low[u] = ++cntd;
        int son = 0, cut = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                son++;
                tarjan(v, false);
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

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Electricity2;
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
                C::tarjan(i, true);
            }
        }
        cout << (C::block + (C::ans - 1)) << "\n";
        cin >> C::n >> C::m;
    }
    return 0;
}
#endif