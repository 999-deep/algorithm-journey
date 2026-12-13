// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code08_Checkposts1
// 题目：检查站 · 洛谷 CF427C Checkposts
//   n 个点、m 条有向边，每个点有点权。一个强连通分量里选点权最小的点，
//   就能控制整个分量。选择若干点控制全图：输出最小点权和、以及方案数
//   （方案数对 1000000007 取余）。
// 题目链接：https://www.luogu.com.cn/problem/CF427C
//          https://codeforces.com/problemset/problem/427/C
// 原文件  ：src/class189/Code08_Checkposts1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Checkposts1.cpp -o Code08_Checkposts1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 检查站
// 1 <= n <= 10^5
// 1 <= m <= 3 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF427C

struct Code08_Checkposts1 {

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
    // 每个分量的最小点权，以及取到最小值的点数
    inline static int minVal[MAXN];
    inline static int minCnt[MAXN];
    inline static int sccCnt;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，n = 10^5 的深链建议换迭代版（本集 Code01 有写法）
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
    using C = Code08_Checkposts1;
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
    // 每个分量独立贡献「最小点权」和「取最小的点有几个」，
    // 方案数是各分量方案数相乘
    long long ans1 = 0, ans2 = 1;
    for (int i = 1; i <= C::sccCnt; i++) {
        ans1 += C::minVal[i];
        ans2 = (ans2 * C::minCnt[i]) % C::MOD;
    }
    cout << ans1 << ' ' << ans2 << '\n';
    return 0;
}
#endif