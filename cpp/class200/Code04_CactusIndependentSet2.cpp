// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code04_CactusIndependentSet2
// 题目：仙人掌最大独立集 · 洛谷 P4410（带点权）/ P10779（点权全 1）
// 与 Code04_CactusIndependentSet1 同题同算法，这份是递归 tarjan + 全局数组。
// 环上 DP：不选环顶 u 时首点可自由；选 u 时首点必须不选，用 -INF 堵住。
// 题目链接：https://www.luogu.com.cn/problem/P4410
//           https://www.luogu.com.cn/problem/P10779
// 原文件  ：src/class200/Code04_CactusIndependentSet2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CactusIndependentSet2.cpp -o Code04_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           递归深度 O(n)，n = 10^5 时可能爆栈，稳妥用 ...IndependentSet1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MAXM = 200001;
const int INF = 1000000000;
int n, m;
int arr[MAXN];

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;
int sta[MAXN];
int top;

int cycle[MAXN];
int dp[MAXN][2];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void dpOnCycle(int u, int v) {
    int siz = 0;
    int pop;
    do {
        pop = sta[top--];
        cycle[++siz] = pop;
    } while (pop != v);
    // 不选 u
    int pre0 = dp[cycle[1]][0], pre1 = dp[cycle[1]][1];
    int cur0, cur1;
    for (int i = 2; i <= siz; i++) {
        int x = cycle[i];
        cur0 = max(pre0, pre1) + dp[x][0];
        cur1 = pre0 + dp[x][1];
        pre0 = cur0;
        pre1 = cur1;
    }
    dp[u][0] += max(pre0, pre1);
    // 选 u：首点强制不选
    pre0 = dp[cycle[1]][0];
    pre1 = -INF;
    for (int i = 2; i <= siz; i++) {
        int x = cycle[i];
        cur0 = max(pre0, pre1) + dp[x][0];
        cur1 = pre0 + dp[x][1];
        pre0 = cur0;
        pre1 = cur1;
    }
    dp[u][1] += pre0;
}

void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    dp[u][0] = 0;
    dp[u][1] = arr[u];
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            if (low[v] < dfn[u]) {
                low[u] = min(low[u], low[v]);
            } else if (low[v] > dfn[u]) {
                dp[u][0] += max(dp[v][0], dp[v][1]);
                dp[u][1] += dp[v][0];
                top--;
            } else {
                dpOnCycle(u, v);
            }
        } else if (dfn[v] < dfn[u]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    cntg = 1;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    // 洛谷 P4410，使用如下的点权设置
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }

    // 洛谷 P10779，使用如下的点权设置
    // for (int i = 1; i <= n; i++) {
    //     arr[i] = 1;
    // }

    tarjan(1, 0);
    cout << max(dp[1][0], dp[1][1]) << "\n";
    return 0;
}