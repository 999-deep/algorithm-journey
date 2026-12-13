// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code03_RobberyPlan1
// 题目：劫掠计划 · 洛谷 P3627 [APIO2009] 抢掠计划
//   n 个城市、m 条有向道路，每个城市有钱数；给定起点 s 和 p 个有酒吧的城市。
//   路线从 s 出发、在任意酒吧城市结束，重复经过城市只拿一次钱，
//   题目保证存在这样的路线，求最大钱数。
// 题目链接：https://www.luogu.com.cn/problem/P3627
// 原文件  ：src/class190/Code03_RobberyPlan1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_RobberyPlan1.cpp -o Code03
// 说明    ：n、m 到 5*10^5，递归 tarjan 深度也是 5*10^5，Windows 默认栈会爆，
//          所以 main 用迭代版 tarjan2；tarjan1 只作对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_RobberyPlan1 {

    static const int MAXN = 500001;
    static const int MAXM = 500001;
    static const int INF = 1000000001;
    inline static int n, m, s, p;

    inline static int money[MAXN];
    inline static bool isBar[MAXN];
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
    inline static int sum[MAXN];
    inline static bool hasBar[MAXN];
    inline static int sccCnt;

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

    // 递归版，java 会爆栈，C++ 也要加大栈才能跑深链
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
            sum[sccCnt] = 0;
            hasBar[sccCnt] = false;
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
                sum[sccCnt] += money[popv];
                hasBar[sccCnt] = hasBar[sccCnt] || isBar[popv];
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
                    sum[sccCnt] = 0;
                    hasBar[sccCnt] = false;
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                        sum[sccCnt] += money[popv];
                        hasBar[sccCnt] = hasBar[sccCnt] || isBar[popv];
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
            dp[uu] = -INF;
        }
        dp[belong[s]] = sum[belong[s]];
        for (int uu = sccCnt; uu > 0; uu--) {
            for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
                int v = to[ee];
                dp[v] = max(dp[v], dp[uu] + sum[v]);
            }
        }
        int ans = 0;
        for (int uu = 1; uu <= sccCnt; uu++) {
            if (hasBar[uu]) {
                ans = max(ans, dp[uu]);
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_RobberyPlan1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::money[i];
    }
    cin >> C::s >> C::p;
    for (int i = 1, x; i <= C::p; i++) {
        cin >> x;
        C::isBar[x] = true;
    }
    // C::tarjan1(C::s);
    C::tarjan2(C::s);
    C::condense();
    int ans = C::dpOnDAG();
    cout << ans << '\n';
    return 0;
}
#endif