// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code04_OptimalTrade2
// 题目：最优贸易 · 洛谷 P1073 [NOIP2009] 最优贸易
//   1 号城市到 n 号城市，沿途买卖一次水晶球，求最大差价，不可达输出 0。
// 题目链接：https://www.luogu.com.cn/problem/P1073
// 原文件  ：src/class190/Code04_OptimalTrade2.java
// 说明    ：原 java 文件正文是整段注释的 C++ 代码（左老师 C++ 版），
//          这里还原为可编译文件，逻辑与 Java 版完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_OptimalTrade2.cpp -o Code04b
// 注意    ：递归 tarjan，n 到 10^5，Windows 默认 1MB 栈上长链会爆栈，
//          本地跑深链加 '-Wl,--stack,67108864'。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MAXM = 500001;
const int INF = 1000000001;
int n, m;

int val[MAXN];
int a[MAXM];
int b[MAXM];

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sccMin[MAXN];
int sccMax[MAXN];
int sccCnt;

int premin[MAXN];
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
        premin[u] = INF;
        dp[u] = -INF;
    }
    int s = belong[1];
    premin[s] = sccMin[s];
    dp[s] = sccMax[s] - sccMin[s];
    for (int u = sccCnt; u > 0; u--) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            premin[v] = min(premin[v], min(premin[u], sccMin[v]));
            dp[v] = max(dp[v], max(dp[u], sccMax[v] - premin[v]));
        }
    }
    return dp[belong[n]];
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }
    for (int i = 1, op; i <= m; i++) {
        cin >> a[i] >> b[i] >> op;
        if (op == 1) {
            addEdge(a[i], b[i]);
        } else {
            addEdge(a[i], b[i]);
            addEdge(b[i], a[i]);
        }
    }
    tarjan(1);
    if (belong[n] == 0) {
        cout << 0 << "\n";
    } else {
        condense();
        int ans = dpOnDAG();
        cout << ans << "\n";
    }
    return 0;
}
#endif