// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code02_PickMushroom2
// 题目：采蘑菇 · 洛谷 P2656
//   有向图，边权为 (初始收益, 恢复系数)，重复走按 init、init*rec、init*rec^2 ...
//   递减收益；从 s 出发求收益最大路径。
// 题目链接：https://www.luogu.com.cn/problem/P2656
// 原文件  ：src/class190/Code02_PickMushroom2.java
// 说明    ：原 java 文件正文是一份整段注释的 C++ 代码（左老师的 C++ 版），
//          逻辑与 Java 版完全一致，这里还原成可编译文件。
//          原版读 double 用 cin >> rec，再 (int)(rec*10) 转成整数。
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PickMushroom2.cpp -o Code02b
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 80001;
const int MAXM = 200001;
const int INF = 1000000001;
int n, m, s;

int a[MAXM];
int b[MAXM];
int initVal[MAXM];
int recVal[MAXM];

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
int sumScc[MAXN];
int sccCnt;

int dp[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

// 递归版 tarjan：n <= 8*10^4，深链在 Windows 默认 1MB 栈上可能溢出，
// 本地要跑大链式数据请加 -Wl,--stack,67108864。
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
        if (scc1 > 0 && scc2 > 0) {
            int val = initVal[i];
            int rec = recVal[i];
            if (scc1 == scc2) {
                // 同一个 SCC 里这条边可以无限绕，等比收益一直取到 0
                while (val > 0) {
                    sumScc[scc1] += val;
                    val = val * rec / 10;
                }
            } else {
                addEdge(scc1, scc2, val);
            }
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
            int w = weight[e];
            dp[v] = max(dp[v], dp[u] + w + sumScc[v]);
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
    double rec;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i] >> initVal[i];
        cin >> rec;
        recVal[i] = (int)(rec * 10);
        addEdge(a[i], b[i], 0);
    }
    cin >> s;
    tarjan(s);
    condense();
    int ans = dpOnDAG();
    cout << ans << "\n";
    return 0;
}
#endif