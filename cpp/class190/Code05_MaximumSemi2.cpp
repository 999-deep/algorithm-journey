// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code05_MaximumSemi2
// 题目：最大半连通子图 · 洛谷 P2272 [ZJOI2007] 最大半连通子图
//   求最大半连通子图的点数与个数（对 x 取余）。
// 题目链接：https://www.luogu.com.cn/problem/P2272
// 原文件  ：src/class190/Code05_MaximumSemi2.java
// 说明    ：原 java 文件正文是整段注释的 C++ 代码（左老师 C++ 版），
//          这里还原成可编译文件。C++ 版比 java 版多了一句 cnte = 0，
//          本文件也保留（多组数据/多次调用时更安全）。
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximumSemi2.cpp -o Code05b
// 注意    ：递归 tarjan，n 到 10^5，Windows 默认 1MB 栈上长链会爆栈，
//          本地跑深链加 '-Wl,--stack,67108864'。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 100001;
const int MAXM = 1000001;
int n, m, x;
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
int sccSiz[MAXN];
int sccCnt;

ll edgeArr[MAXM];
int cnte;

int indegree[MAXN];
int dpSum[MAXN];
int dpCnt[MAXN];

int ans1, ans2;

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
        sccSiz[sccCnt] = 0;
        int popv;
        do {
            popv = sta[top--];
            belong[popv] = sccCnt;
            sccSiz[sccCnt]++;
        } while (popv != u);
    }
}

void condense() {
    cntg = 0;
    cnte = 0;
    for (int i = 1; i <= sccCnt; i++) {
        head[i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]];
        int scc2 = belong[b[i]];
        if (scc1 != scc2) {
            edgeArr[++cnte] = ((1LL * scc1) << 32) | (unsigned int) scc2;
        }
    }
    sort(edgeArr + 1, edgeArr + cnte + 1);
    ll pre = 0, cur;
    for (int i = 1; i <= cnte; i++) {
        cur = edgeArr[i];
        if (cur != pre) {
            int scc1 = (int)(cur >> 32);
            int scc2 = (int)(cur & 0xffffffffLL);
            indegree[scc2]++;
            addEdge(scc1, scc2);
            pre = cur;
        }
    }
}

void dpOnDAG() {
    for (int u = sccCnt; u > 0; u--) {
        if (indegree[u] == 0) {
            dpSum[u] = sccSiz[u];
            dpCnt[u] = 1;
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dpSum[v] < dpSum[u] + sccSiz[v]) {
                dpSum[v] = dpSum[u] + sccSiz[v];
                dpCnt[v] = dpCnt[u];
            } else if (dpSum[v] == dpSum[u] + sccSiz[v]) {
                dpCnt[v] = (dpCnt[v] + dpCnt[u]) % x;
            }
        }
    }
    ans1 = ans2 = 0;
    for (int i = 1; i <= sccCnt; i++) {
        if (dpSum[i] > ans1) {
            ans1 = dpSum[i];
            ans2 = dpCnt[i];
        } else if (dpSum[i] == ans1) {
            ans2 = (ans2 + dpCnt[i]) % x;
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> x;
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
    dpOnDAG();
    cout << ans1 << "\n";
    cout << ans2 << "\n";
    return 0;
}
#endif