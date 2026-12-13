// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code03_RobberyPlan2
// 题目：劫掠计划 · 洛谷 P3627 [APIO2009] 抢掠计划
//   从 s 出发到任意酒吧城市结束，点权只算一次，求最大钱数。
// 题目链接：https://www.luogu.com.cn/problem/P3627
// 原文件  ：src/class190/Code03_RobberyPlan2.java
// 说明    ：原 java 文件正文是整段注释掉的 C++ 代码（左老师的 C++ 版），
//          这里还原成可编译文件，逻辑与 Java 版一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_RobberyPlan2.cpp -o Code03b
// 注意    ：这份是递归 tarjan。n 到 5*10^5，Windows 默认 1MB 栈上深链会爆栈
//          （实测 n=10^5 长链在本地直接 STATUS_STACK_OVERFLOW），
//          本地要跑大链式数据必须加 '-Wl,--stack,67108864'；
//          Luogu 的栈是 8MB 以上，原提交没问题。不想加大栈就用 Code03_RobberyPlan1 的迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500001;
const int MAXM = 500001;
const int INF = 1000000001;
int n, m, s, p;

int money[MAXN];
bool isBar[MAXN];
int a[MAXM];
int b[MAXM];

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sumScc[MAXN];
bool hasBar[MAXN];
int sccCnt;

int dp[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void tarjan(int u) {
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
        sumScc[sccCnt] = 0;
        hasBar[sccCnt] = false;
        int popv;
        do {
            popv = sta[top--];
            belong[popv] = sccCnt;
            sumScc[sccCnt] += money[popv];
            hasBar[sccCnt] = hasBar[sccCnt] || isBar[popv];
        } while (popv != u);
    }
}

void condense() {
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

int dpOnDAG() {
    for (int u = 1; u <= sccCnt; u++) {
        dp[u] = -INF;
    }
    dp[belong[s]] = sumScc[belong[s]];
    for (int u = sccCnt; u > 0; u--) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            dp[v] = max(dp[v], dp[u] + sumScc[v]);
        }
    }
    int ans = 0;
    for (int u = 1; u <= sccCnt; u++) {
        if (hasBar[u]) {
            ans = max(ans, dp[u]);
        }
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
    }
    for (int i = 1; i <= n; i++) {
        cin >> money[i];
    }
    cin >> s >> p;
    for (int i = 1, x; i <= p; i++) {
        cin >> x;
        isBar[x] = true;
    }
    tarjan(s);
    condense();
    int ans = dpOnDAG();
    cout << ans << "\n";
    return 0;
}
#endif