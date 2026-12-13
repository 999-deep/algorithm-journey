// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code10_SafeMarriage2
// 题目：稳定婚姻（作者提供的 C++ 版本） · 洛谷 P1407
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
// 题目链接：https://www.luogu.com.cn/problem/P1407
// 原文件  ：src/class189/Code10_SafeMarriage2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code10_SafeMarriage2.cpp -o Code10_SafeMarriage2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 稳定婚姻，C++版
// 1 <= n <= 4000    0 <= m <= 20000

struct Code10_SafeMarriage2 {

    static const int MAXN = 10001;

    static const int MAXM = 30001;

    inline static int n, m;

    inline static int a[MAXN];
    inline static int b[MAXN];
    inline static int cntn;

    inline static unordered_map<string, int> nameId;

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

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code10_SafeMarriage2;
    cin >> C::n;
    string girl, boy;
    for (int i = 1; i <= C::n; i++) {
        cin >> girl >> boy;
        C::a[i] = ++C::cntn;
        C::b[i] = ++C::cntn;
        C::nameId[girl] = C::a[i];
        C::nameId[boy] = C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> girl >> boy;
        // 原 java 的 nextString 只认字母，这里 cin >> string 等价
        C::addEdge(C::nameId[boy], C::nameId[girl]);
    }
    for (int i = 1; i <= C::cntn; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::belong[C::a[i]] == C::belong[C::b[i]]) {
            cout << "Unsafe" << '\n';
        } else {
            cout << "Safe" << '\n';
        }
    }
    return 0;
}
#endif