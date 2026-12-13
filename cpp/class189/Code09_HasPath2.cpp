// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code09_HasPath2
// 题目：任意两点都有路（作者提供的 C++ 版本） · 洛谷 P10944
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
// 题目链接：https://www.luogu.com.cn/problem/P10944
// 原文件  ：src/class189/Code09_HasPath2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_HasPath2.cpp -o Code09_HasPath2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 任意两点都有路，C++版
// 1 <= n <= 1000
// 1 <= m <= 6000

struct Code09_HasPath2 {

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
    using C = Code09_HasPath2;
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