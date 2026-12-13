// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code03_CriticalNetworkLines1
// 题目：关键网络线路 · 洛谷 P7687 [CEOI2005] Critical Network Lines
//   n 个点、m 条边的连通无向图，k 个点提供 A 服务、l 个点提供 B 服务
//   （一个点可能两种都有，也可能都没有）。若断掉某条边，
//   会让某些点无法同时拿到 A、B 两种服务，这条边就是关键边。
//   输出关键边数量，再输出每条关键边的两个端点。
// 题目链接：https://www.luogu.com.cn/problem/P7687
// 原文件  ：src/class191/Code03_CriticalNetworkLines1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CriticalNetworkLines1.cpp -o Code03
// 说明    ：ACM 模式，提交时把结构体名改成 Main。main 跑迭代版 tarjan2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 关键网络线路
// 测试链接 : https://www.luogu.com.cn/problem/P7687
struct Code03_CriticalNetworkLines1 {

    static const int MAXN = 100001;
    static const int MAXM = 1000001;

    inline static int n, m, k, l;

    // acnt[u]、bcnt[u]：以 u 为根的 dfs 子树里，A 服务点 / B 服务点的个数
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

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stau[MAXN];
    inline static int stap[MAXN];
    inline static int stas[MAXN];
    inline static int stae[MAXN];
    inline static int u, preEdge, status, e;
    inline static int stasiz;

    static void push(int u, int preEdge, int status, int e) {
        stau[stasiz] = u;
        stap[stasiz] = preEdge;
        stas[stasiz] = status;
        stae[stasiz] = e;
        stasiz++;
    }

    static void pop() {
        stasiz--;
        u = stau[stasiz];
        preEdge = stap[stasiz];
        status = stas[stasiz];
        e = stae[stasiz];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版：n <= 10^5，链上递归深度会到 10^5，本地会爆栈，
    // main 里跑的是下面的迭代版，这里保留用于对照
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v, e);
                low[u] = min(low[u], low[v]);
                // 割边 (u, v) 把图分成 v 这一侧和 u 这一侧，
                // 只要有一侧拿不到全部 A 或全部 B，这条边就关键：
                //   一侧没有 A -> acnt[v] == 0，一侧包含全部 A -> acnt[v] == k
                if (low[v] > dfn[u]) {
                    if (acnt[v] == 0 || acnt[v] == k || bcnt[v] == 0 || bcnt[v] == l) {
                        cnta++;
                        ans1[cnta] = v;
                        ans2[cnta] = u;
                    }
                }
                // 子树的信息合并回父亲，注意一定在判完割边之后加
                acnt[u] += acnt[v];
                bcnt[u] += bcnt[v];
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版
    static void tarjan2(int node, int pree) {
        stasiz = 0;
        push(node, pree, -1, -1);
        int v;
        while (stasiz > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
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
                e = nxt[e];
            }
            if ((e ^ 1) == preEdge) {
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, preEdge, 0, e);
                    push(v, e, -1, -1);
                } else {
                    push(u, preEdge, 1, e);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_CriticalNetworkLines1;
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
    // C::tarjan1(1, 0);
    C::tarjan2(1, 0);
    cout << C::cnta << '\n';
    for (int i = 1; i <= C::cnta; i++) {
        cout << C::ans1[i] << " " << C::ans2[i] << '\n';
    }
    return 0;
}
#endif