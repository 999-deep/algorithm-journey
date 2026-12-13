// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code09_HasPath1
// 题目：任意两点都有路 · 洛谷 P10944
//   n 个点 m 条边的有向图。两点 u、v 只要 u 能到 v 或 v 能到 u，
//   就叫「有路」。判断任意两点是否都有路：Yes / No。
// 题目链接：https://www.luogu.com.cn/problem/P10944
// 原文件  ：src/class189/Code09_HasPath1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_HasPath1.cpp -o Code09_HasPath1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 任意两点都有路
// 1 <= n <= 1000
// 1 <= m <= 6000
// 测试链接 : https://www.luogu.com.cn/problem/P10944

struct Code09_HasPath1 {

    static const int MAXN = 1001;

    static const int MAXM = 6001;

    inline static int t, n, m;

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
    inline static int sccCnt;

    inline static int indegree[MAXN];
    inline static int que[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
            } while (pop != u);
        }
    }

    // 缩点：把原图干掉，换成 sccCnt 个点的新图
    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 != scc2) {
                indegree[scc2]++;
                addEdge(scc1, scc2);
            }
        }
    }

    // 拓扑排序：每一层都必须恰好只有 1 个点，
    // 否则同一层两点互不可达，答案就是 No
    static bool topo() {
        int l = 1, r = 0;
        for (int i = 1; i <= sccCnt; i++) {
            if (indegree[i] == 0) {
                que[++r] = i;
            }
        }
        while (l <= r) {
            int siz = r - l + 1;
            if (siz > 1) {
                return false;
            }
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (--indegree[v] == 0) {
                    que[++r] = v;
                }
            }
        }
        return true;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code09_HasPath1;
    cin >> C::t;
    for (int c = 1; c <= C::t; c++) {
        cin >> C::n >> C::m;
        C::cntg = C::cntd = C::sccCnt = 0;
        C::top = 0;
        for (int i = 1; i <= C::n; i++) {
            C::head[i] = C::dfn[i] = C::belong[i] = C::indegree[i] = 0;
        }
        for (int i = 1; i <= C::m; i++) {
            cin >> C::a[i] >> C::b[i];
            C::addEdge(C::a[i], C::b[i]);
        }
        for (int i = 1; i <= C::n; i++) {
            if (C::dfn[i] == 0) {
                C::tarjan(i);
            }
        }
        C::condense();
        bool ans = C::topo();
        cout << (ans ? "Yes" : "No") << '\n';
    }
    return 0;
}
#endif