// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code08_Checkposts2
// 题目：检查站（作者提供的 C++ 版本） · 洛谷 CF427C
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
// 题目链接：https://www.luogu.com.cn/problem/CF427C
//          https://codeforces.com/problemset/problem/427/C
// 原文件  ：src/class189/Code08_Checkposts2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Checkposts2.cpp -o Code08_Checkposts2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 检查站，C++版
// 1 <= n <= 10^5
// 1 <= m <= 3 * 10^5

struct Code08_Checkposts2 {

    static const int MAXN = 100001;

    static const int MAXM = 300001;

    static const int MOD = 1000000007;

    inline static int n, m;

    inline static int val[MAXN];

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
    inline static int minCnt[MAXN];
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
            minVal[sccCnt] = 1000000001;
            minCnt[sccCnt] = 0;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                if (minVal[sccCnt] > val[pop]) {
                    minVal[sccCnt] = val[pop];
                    minCnt[sccCnt] = 1;
                } else if (minVal[sccCnt] == val[pop]) {
                    minCnt[sccCnt]++;
                }
            } while (pop != u);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_Checkposts2;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::val[i];
    }
    cin >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    long long ans1 = 0, ans2 = 1;
    for (int i = 1; i <= C::sccCnt; i++) {
        ans1 += C::minVal[i];
        ans2 = (ans2 * C::minCnt[i]) % C::MOD;
    }
    cout << ans1 << ' ' << ans2 << '\n';
    return 0;
}
#endif