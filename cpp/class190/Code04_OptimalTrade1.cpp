// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code04_OptimalTrade1
// 题目：最优贸易 · 洛谷 P1073 [NOIP2009] 最优贸易
//   n 个城市各有水晶球价格，m 条道路，格式 a b op：
//   op=1 是 a->b 单向，op=2 是双向。
//   从 1 号城市出发、走到 n 号城市，沿途买入一次、之后卖出一次，
//   求最大差价；1 到不了 n 输出 0。
// 题目链接：https://www.luogu.com.cn/problem/P1073
// 原文件  ：src/class190/Code04_OptimalTrade1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_OptimalTrade1.cpp -o Code04
// 说明    ：缩点后 SCC 内价格可以随便挑最低买、最高卖，
//          所以每个 SCC 记 sccMin / sccMax，DAG 上同时转移「前缀最低价」和「最大差价」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_OptimalTrade1 {

    static const int MAXN = 100001;
    static const int MAXM = 500001;
    static const int INF = 1000000001;
    inline static int n, m;

    inline static int val[MAXN];
    inline static int a[MAXM];
    inline static int b[MAXM];

    // 双向边要存 2*m 条，所以链式前向星开到 MAXM << 1
    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccMin[MAXN];
    inline static int sccMax[MAXN];
    inline static int sccCnt;

    inline static int premin[MAXN];
    inline static int dp[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stackArr[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int uu, int st, int ee) {
        stackArr[stacksize][0] = uu;
        stackArr[stacksize][1] = st;
        stackArr[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stackArr[stacksize][0];
        status = stackArr[stacksize][1];
        e = stackArr[stacksize][2];
    }

    static void addEdge(int uu, int v) {
        nxt[++cntg] = head[uu];
        to[cntg] = v;
        head[uu] = cntg;
    }

    // 递归版，java 会爆栈，C++ 深链也要加大栈
    static void tarjan1(int uu) {
        dfn[uu] = low[uu] = ++cntd;
        sta[++top] = uu;
        for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[uu] = min(low[uu], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[uu] = min(low[uu], dfn[v]);
                }
            }
        }
        if (dfn[uu] == low[uu]) {
            sccCnt++;
            sccMin[sccCnt] = INF;
            sccMax[sccCnt] = -INF;
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
                sccMin[sccCnt] = min(sccMin[sccCnt], val[popv]);
                sccMax[sccCnt] = max(sccMax[sccCnt], val[popv]);
            } while (popv != uu);
        }
    }

    // 迭代版
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    sccMin[sccCnt] = INF;
                    sccMax[sccCnt] = -INF;
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                        sccMin[sccCnt] = min(sccMin[sccCnt], val[popv]);
                        sccMax[sccCnt] = max(sccMax[sccCnt], val[popv]);
                    } while (popv != u);
                }
            }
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
            if (scc1 > 0 && scc2 > 0 && scc1 != scc2) {
                addEdge(scc1, scc2);
            }
        }
    }

    static int dpOnDAG() {
        for (int uu = 1; uu <= sccCnt; uu++) {
            premin[uu] = INF;
            dp[uu] = -INF;
        }
        int st = belong[1];
        premin[st] = sccMin[st];
        dp[st] = sccMax[st] - sccMin[st];
        for (int uu = sccCnt; uu > 0; uu--) {
            for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
                int v = to[ee];
                // 先更新到达 v 为止的最低买入价，再用它算 v 处的最大差价
                premin[v] = min(premin[v], min(premin[uu], sccMin[v]));
                dp[v] = max(dp[v], max(dp[uu], sccMax[v] - premin[v]));
            }
        }
        return dp[belong[n]];
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_OptimalTrade1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::val[i];
    }
    for (int i = 1, op; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> op;
        if (op == 1) {
            C::addEdge(C::a[i], C::b[i]);
        } else {
            C::addEdge(C::a[i], C::b[i]);
            C::addEdge(C::b[i], C::a[i]);
        }
    }
    // C::tarjan1(1);
    C::tarjan2(1);
    if (C::belong[C::n] == 0) {
        // 1 号点根本到不了 n 号点
        cout << 0 << '\n';
    } else {
        C::condense();
        int ans = C::dpOnDAG();
        cout << ans << '\n';
    }
    return 0;
}
#endif