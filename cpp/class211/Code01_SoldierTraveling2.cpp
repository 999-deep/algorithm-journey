// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code01_SoldierTraveling2
// 题目：士兵旅行（Soldier and Traveling） · Codeforces 546E
//   原 java 目录里这一份的正文是注释掉的 C++ 版，这里整理成合法、可编译的 cpp。
// 题目链接：https://codeforces.com/problemset/problem/546/E
// 原文件  ：src/class211/Code01_SoldierTraveling2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SoldierTraveling2.cpp -o Code01_2
// 说明    ：与 Code01_SoldierTraveling1 逻辑完全一样，保留原 C++ 版的全局数组写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 501;
const int MAXM = 1001;
const int INF = 1 << 30;
int n;

int arr[MAXN];
int ans[MAXN][MAXN];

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

void getAns(int k) {
    for (int source = 1; source <= k; source++) {
        for (int e = head[source]; e > 0; e = nxt[e]) {
            int v = to[e];
            int target = v - k;
            if (target >= 1 && target <= k) {
                ans[source][target] = limit[e ^ 1];
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, m;
    if (!(cin >> k >> m)) {
        return 0;
    }
    n = k << 1;
    int s = ++n;
    int t = ++n;
    cntg = 1;
    int suma = 0;
    for (int i = 1; i <= k; i++) {
        cin >> arr[i];
        suma += arr[i];
        addEdge(s, i, arr[i]);
        addEdge(i, s, 0);
        addEdge(i, i + k, arr[i]);
        addEdge(i + k, i, 0);
    }
    int sumb = 0;
    for (int i = 1, b; i <= k; i++) {
        cin >> b;
        sumb += b;
        addEdge(i + k, t, b);
        addEdge(t, i + k, 0);
    }
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge(u, v + k, arr[u]);
        addEdge(v + k, u, 0);
        addEdge(v, u + k, arr[v]);
        addEdge(u + k, v, 0);
    }
    if (suma != sumb || maxflow(s, t) != suma) {
        cout << "NO" << '\n';
    } else {
        getAns(k);
        cout << "YES" << '\n';
        for (int i = 1; i <= k; i++) {
            for (int j = 1; j <= k; j++) {
                cout << ans[i][j] << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}
