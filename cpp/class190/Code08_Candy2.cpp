// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code08_Candy2
// 题目：糖果 · 洛谷 P3275 [SCOI2011] 糖果
//   每人至少 1 颗糖，5 种约束（==, <, >=, >, <=），求最少糖果总数，无解 -1。
// 题目链接：https://www.luogu.com.cn/problem/P3275
// 原文件  ：src/class190/Code08_Candy2.java
// 说明    ：原 java 文件正文是整段注释的 C++ 代码（左老师 C++ 版），
//          这里还原成可编译文件，逻辑与 Java 版完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Candy2.cpp -o Code08b
// 注意    ：递归 tarjan，n 到 10^5，Windows 默认 1MB 栈上长链会爆栈，
//          本地跑深链加 '-Wl,--stack,67108864'。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 100001;
const int MAXM = 200001;
int n, k, m;
int a[MAXM];
int b[MAXM];
int c[MAXM];

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
int weight[MAXM];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sccSiz[MAXN];
int sccCnt;

int indegree[MAXN];
ll dp[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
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
        sccSiz[sccCnt] = 0;
        int popv;
        do {
            popv = sta[top--];
            belong[popv] = sccCnt;
            sccSiz[sccCnt]++;
        } while (popv != u);
    }
}

bool condense() {
    cntg = 0;
    for (int i = 1; i <= sccCnt; i++) {
        head[i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]];
        int scc2 = belong[b[i]];
        int w = c[i];
        if (scc1 == scc2 && w > 0) {
            return false;
        }
        if (scc1 != scc2) {
            indegree[scc2]++;
            addEdge(scc1, scc2, w);
        }
    }
    return true;
}

ll dpOnDAG() {
    for (int u = sccCnt; u > 0; u--) {
        if (indegree[u] == 0) {
            dp[u] = 1;
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            dp[v] = max(dp[v], dp[u] + w);
        }
    }
    ll ans = 0;
    for (int i = 1; i <= sccCnt; i++) {
        ans += dp[i] * sccSiz[i];
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    m = 0;
    for (int i = 1, op, u, v; i <= k; i++) {
        cin >> op >> u >> v;
        if (op == 1) {
            a[++m] = u; b[m] = v; c[m] = 0;
            a[++m] = v; b[m] = u; c[m] = 0;
        } else if (op == 2) {
            a[++m] = u; b[m] = v; c[m] = 1;
        } else if (op == 3) {
            a[++m] = v; b[m] = u; c[m] = 0;
        } else if (op == 4) {
            a[++m] = v; b[m] = u; c[m] = 1;
        } else {
            a[++m] = u; b[m] = v; c[m] = 0;
        }
    }
    for (int i = 1; i <= m; i++) {
        addEdge(a[i], b[i], c[i]);
    }
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0) {
            tarjan(i);
        }
    }
    bool check = condense();
    if (!check) {
        cout << -1 << "\n";
    } else {
        ll ans = dpOnDAG();
        cout << ans << "\n";
    }
    return 0;
}
#endif