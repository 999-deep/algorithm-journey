// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code07_Spy2
// 题目：间谍网络（作者提供的 C++ 版本） · 洛谷 P1262
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
// 题目链接：https://www.luogu.com.cn/problem/P1262
// 原文件  ：src/class189/Code07_Spy2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Spy2.cpp -o Code07_Spy2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 间谍网络，C++版
// 1 <= n <= 3000    0 <= 各自的价格 <= 20000    1 <= m <= 8000

struct Code07_Spy2 {

    static const int MAXN = 3001;

    static const int MAXM = 8001;

    static const int INF = 1000000001;

    inline static int n, p, m;

    inline static int cost[MAXN];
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
    inline static int minVal[MAXN];
    inline static int sccCnt;

    inline static int indegree[MAXN];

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
            minVal[sccCnt] = INF;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                minVal[sccCnt] = min(minVal[sccCnt], cost[pop]);
            } while (pop != u);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Spy2;
    cin >> C::n >> C::p;
    for (int i = 1; i <= C::n; i++) {
        C::cost[i] = C::INF;
    }
    for (int i = 1, u, c; i <= C::p; i++) {
        cin >> u >> c;
        C::cost[u] = c;
    }
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::cost[i] != C::INF && C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    bool check = true;
    int ans = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::belong[i] == 0) {
            check = false;
            ans = i;
            break;
        }
    }
    if (!check) {
        cout << "NO" << '\n';
        cout << ans << '\n';
    } else {
        for (int i = 1; i <= C::m; i++) {
            int scc1 = C::belong[C::a[i]];
            int scc2 = C::belong[C::b[i]];
            if (scc1 != scc2) {
                C::indegree[scc2]++;
            }
        }
        for (int i = 1; i <= C::sccCnt; i++) {
            if (C::indegree[i] == 0) {
                ans += C::minVal[i];
            }
        }
        cout << "YES" << '\n';
        cout << ans << '\n';
    }
    return 0;
}
#endif