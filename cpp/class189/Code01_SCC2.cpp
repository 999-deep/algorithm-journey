// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code01_SCC2
// 题目：强连通分量模版题1（作者提供的 C++ 版本） · 洛谷 B3609
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code01_SCC1 完全一样，只是用递归版 tarjan。
// 题目链接：https://www.luogu.com.cn/problem/B3609
// 原文件  ：src/class189/Code01_SCC2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SCC2.cpp -o Code01_SCC2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 强连通分量模版题1，C++版
// 1 <= n <= 10^4
// 1 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/B3609

struct Code01_SCC2 {

    static const int MAXN = 10001;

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
    inline static int sccArr[MAXN];
    inline static int sccl[MAXN];
    inline static int sccr[MAXN];
    inline static int idx;
    inline static int sccCnt;

    inline static bool sccPrint[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版 tarjan：n = 10^4 时 C++ 默认栈够用；
    // 若数据改成 10^5 级别的链，请换 Code01_SCC1 里的 tarjan2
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
            sccl[sccCnt] = idx + 1;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                sccArr[++idx] = pop;
            } while (pop != u);
            sccr[sccCnt] = idx;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_SCC2;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    cout << C::sccCnt << '\n';
    for (int i = 1; i <= C::sccCnt; i++) {
        sort(C::sccArr + C::sccl[i], C::sccArr + C::sccr[i] + 1);
    }
    for (int i = 1; i <= C::n; i++) {
        int scc = C::belong[i];
        if (!C::sccPrint[scc]) {
            C::sccPrint[scc] = true;
            for (int j = C::sccl[scc]; j <= C::sccr[scc]; j++) {
                cout << C::sccArr[j] << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}
#endif