// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code01_CondenseTopo2
// 题目：缩点结合动态规划模版题 · 洛谷 P3387 【模板】缩点
//   给定 n 个点、m 条边的有向图，每个点有非负点权；
//   重复经过一个点，点权只获得一次；求一条路径的最大点权和。
// 题目链接：https://www.luogu.com.cn/problem/P3387
// 原文件  ：src/class190/Code01_CondenseTopo2.java
// 说明    ：原 java 文件的正文就是一份被整段注释掉的 C++ 代码（左老师给的
//          「C++ 版」），逻辑与 Java 版完全一致。这里把它还原成可编译的 .cpp，
//          全局数组 + 普通函数，按原样保留递归版 tarjan。
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CondenseTopo2.cpp -o Code01b
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;
const int MAXM = 100001;
int n, m;

int arr[MAXN];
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
int sccCnt;

int indegree[MAXN];
int que[MAXN];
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
        int popv;
        do {
            popv = sta[top--];
            belong[popv] = sccCnt;
            sumScc[sccCnt] += arr[popv];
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
        if (scc1 != scc2) {
            indegree[scc2]++;
            addEdge(scc1, scc2);
        }
    }
}

int topo() {
    int l = 1, r = 0;
    for (int i = 1; i <= sccCnt; i++) {
        if (indegree[i] == 0) {
            dp[i] = sumScc[i];
            que[++r] = i;
        }
    }
    while (l <= r) {
        int u = que[l++];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            dp[v] = max(dp[v], dp[u] + sumScc[v]);
            if (--indegree[v] == 0) {
                que[++r] = v;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= sccCnt; i++) {
        ans = max(ans, dp[i]);
    }
    return ans;
}

int dpOnDAG() {
    for (int u = sccCnt; u > 0; u--) {
        if (indegree[u] == 0) {
            dp[u] = sumScc[u];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            dp[v] = max(dp[v], dp[u] + sumScc[v]);
        }
    }
    int ans = 0;
    for (int u = 1; u <= sccCnt; u++) {
        ans = max(ans, dp[u]);
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
    }
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0) {
            tarjan(i);
        }
    }
    condense();
    // int ans = topo();
    int ans = dpOnDAG();
    cout << ans << "\n";
    return 0;
}
#endif