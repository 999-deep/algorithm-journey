// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code03_CriticalNetworkLines2
// 题目：关键网络线路（作者给出的 C++ 版）· 洛谷 P7687 [CEOI2005]
//   n 个点、m 条边的连通无向图，k 个点提供 A 服务、l 个点提供 B 服务。
//   若断掉某条边会让某些点无法同时拿到 A、B 两种服务，这条边就是关键边。
// 题目链接：https://www.luogu.com.cn/problem/P7687
// 原文件  ：src/class191/Code03_CriticalNetworkLines2.java（原文件内容就是注释着的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CriticalNetworkLines2.cpp -o Code03_2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           这一版是纯递归 tarjan，n = 10^5 的链上会爆栈，过大边界用 Code03_...1.cpp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 关键网络线路，作者 C++ 版
struct Code03_CriticalNetworkLines2 {

    static const int MAXN = 100001;
    static const int MAXM = 1000001;

    inline static int n, m, k, l;

    inline static int acnt[MAXN];
    inline static int bcnt[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int ans1[MAXN];
    inline static int ans2[MAXN];
    inline static int cnta;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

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
                    if (acnt[v] == 0 || acnt[v] == k || bcnt[v] == 0 || bcnt[v] == l) {
                        cnta++;
                        ans1[cnta] = v;
                        ans2[cnta] = u;
                    }
                }
                acnt[u] += acnt[v];
                bcnt[u] += bcnt[v];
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
    using C = Code03_CriticalNetworkLines2;
    C::cntg = 1;
    cin >> C::n >> C::m >> C::k >> C::l;
    for (int i = 1, x; i <= C::k; i++) {
        cin >> x;
        C::acnt[x] = 1;
    }
    for (int i = 1, x; i <= C::l; i++) {
        cin >> x;
        C::bcnt[x] = 1;
    }
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::addEdge(a, b);
        C::addEdge(b, a);
    }
    C::tarjan(1, 0);
    cout << C::cnta << '\n';
    for (int i = 1; i <= C::cnta; i++) {
        cout << C::ans1[i] << " " << C::ans2[i] << '\n';
    }
    return 0;
}
#endif