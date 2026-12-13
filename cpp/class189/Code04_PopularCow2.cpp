// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code04_PopularCow2
// 题目：受欢迎的牛（作者提供的 C++ 版本） · 洛谷 P2341
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
// 题目链接：https://www.luogu.com.cn/problem/P2341
// 原文件  ：src/class189/Code04_PopularCow2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PopularCow2.cpp -o Code04_PopularCow2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 受欢迎的牛，C++版
// 1 <= n <= 10^4
// 1 <= m <= 5 * 10^4

struct Code04_PopularCow2 {

    static const int MAXN = 10001;

    static const int MAXM = 50001;

    inline static int n, m;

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
    inline static int sccSiz[MAXN];
    inline static int sccCnt;

    inline static int outdegree[MAXN];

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
                sccSiz[sccCnt]++;
            } while (pop != u);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_PopularCow2;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    for (int i = 1; i <= C::m; i++) {
        int scc1 = C::belong[C::a[i]];
        int scc2 = C::belong[C::b[i]];
        if (scc1 != scc2) {
            C::outdegree[scc1]++;
        }
    }
    int num = 0, siz = 0;
    for (int i = 1; i <= C::sccCnt; i++) {
        if (C::outdegree[i] == 0) {
            num++;
            siz = C::sccSiz[i];
        }
        if (num > 1) {
            siz = 0;
            break;
        }
    }
    cout << siz << '\n';
    return 0;
}
#endif