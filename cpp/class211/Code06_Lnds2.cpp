// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code06_Lnds2
// 题目：最长不下降子序列问题（LNDS） · 洛谷 P2766
//   原 java 目录里这一份的正文是注释掉的 C++ 版，这里整理成合法、可编译的 cpp。
// 题目链接：https://www.luogu.com.cn/problem/P2766
// 原文件  ：src/class211/Code06_Lnds2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Lnds2.cpp -o bin
// 说明    ：与 Code0X 同名 Java 版逻辑完全一样，保留原 C++ 版的全局数组写法。
// ============================================================

#include <bits/stdc++.h>

using namespace std;

const int MAXK = 501;
const int MAXN = 2001;
const int MAXM = 100001;
int INF = 1 << 30;
int n;

int arr[MAXK];
int dp[MAXK];

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int limit[MAXM << 1];
int cntg;

int dis[MAXN];
int que[MAXN];
int cur[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    limit[cntg] = w;
    head[u] = cntg;
}

void bfs(int s) {
    for (int i = 1; i <= n; i++) {
        dis[i] = n;
        cur[i] = head[i];
    }
    dis[s] = 0;
    int l = 1, r = 0;
    que[++r] = s;
    while (l <= r) {
        int u = que[l++];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (dis[v] == n && lim > 0) {
                dis[v] = dis[u] + 1;
                que[++r] = v;
            }
        }
    }
}

int dfs(int u, int rest, int t) {
    if (u == t) {
        return rest;
    }
    int flow = 0;
    for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            int k = dfs(v, min(rest, lim), t);
            flow += k;
            rest -= k;
            limit[e] -= k;
            limit[e ^ 1] += k;
        }
    }
    return flow;
}

int maxflow(int s, int t) {
    int flow = 0;
    bfs(s);
    while (dis[t] != n) {
        flow += dfs(s, INF, t);
        bfs(s);
    }
    return flow;
}

int compute1(int k) {
    int ans = 0;
    for (int i = 1; i <= k; i++) {
        dp[i] = 1;
        for (int j = 1; j < i; j++) {
            if (arr[j] <= arr[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

int compute2(int x, int k, int s, int t) {
    for (int i = 1; i <= k; i++) {
        addEdge(i, k + i, 1);
        addEdge(k + i, i, 0);
        if (dp[i] == 1) {
            addEdge(s, i, INF);
            addEdge(i, s, 0);
        }
        if (dp[i] == x) {
            addEdge(k + i, t, INF);
            addEdge(t, k + i, 0);
        }
        for (int j = 1; j < i; j++) {
            if (arr[j] <= arr[i] && dp[j] + 1 == dp[i]) {
                addEdge(k + j, i, INF);
                addEdge(i, k + j, 0);
            }
        }
    }
    return (int) maxflow(s, t);
}

int compute3(int x, int ans2, int k, int s, int t) {
    if (x == 2 && arr[1] <= arr[k]) {
        return k - 1;
    }
    addEdge(1, k + 1, INF);
    addEdge(k + 1, 1, 0);
    addEdge(k, k + k, INF);
    addEdge(k + k, k, 0);
    return ans2 + maxflow(s, t);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    for (int i = 1; i <= k; i++) {
        cin >> arr[i];
    }
    int ans1, ans2, ans3;
    ans1 = compute1(k);
    if (ans1 == 1) {
        ans2 = ans3 = k;
    } else {
        n = k << 1;
        int s = ++n;
        int t = ++n;
        cntg = 1;
        ans2 = compute2(ans1, k, s, t);
        ans3 = compute3(ans1, ans2, k, s, t);
    }
    cout << ans1 << '\n';
    cout << ans2 << '\n';
    cout << ans3 << '\n';
    return 0;
}
