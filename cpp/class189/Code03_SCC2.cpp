// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code03_SCC2
// 题目：强连通分量模版题3（作者提供的 C++ 版本） · 洛谷 P1726
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
// 题目链接：https://www.luogu.com.cn/problem/P1726
// 原文件  ：src/class189/Code03_SCC2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SCC2.cpp -o Code03_SCC2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 强连通分量模版题3，C++版
// 1 <= n <= 5 * 10^3
// 0 <= m <= 5 * 10^4

struct Code03_SCC2 {

    static const int MAXN = 5001;

    static const int MAXM = 100001;

    inline static int n, m;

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
    using C = Code03_SCC2;
    cin >> C::n >> C::m;
    for (int i = 1, a, b, t; i <= C::m; i++) {
        cin >> a >> b >> t;
        if (t == 1) {
            C::addEdge(a, b);
        } else {
            C::addEdge(a, b);
            C::addEdge(b, a);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    int largest = 0;
    for (int i = 1; i <= C::sccCnt; i++) {
        largest = max(largest, C::sccSiz[i]);
    }
    cout << largest << '\n';
    for (int i = 1; i <= C::n; i++) {
        if (C::sccSiz[C::belong[i]] == largest) {
            int scc = C::belong[i];
            for (int j = i; j <= C::n; j++) {
                if (C::belong[j] == scc) {
                    cout << j << ' ';
                }
            }
            break;
        }
    }
    cout << '\n';
    return 0;
}
#endif