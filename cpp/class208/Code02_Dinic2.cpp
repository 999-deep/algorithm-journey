// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）
// Code02_Dinic2 · Dinic 算法（原文件里的 C++ 版）
// 题目：网络最大流 · 洛谷 P3376
//   n 个点、m 条有向边，给定源点 s、汇点 t 和每条边的容量，求最大流。
// 题目链接：https://www.luogu.com.cn/problem/P3376
// 原文件  ：src/class208/Code02_Dinic2.java
//           该文件整个是注释掉的 C++ 实现，本文件取消注释、补头文件，
//           逻辑与原 java 版 Code02_Dinic1 完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Dinic2.cpp -o Code02_Dinic2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 201;
const int MAXM = 5001;
const ll INF = 1LL << 60;
int n, m;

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

ll dfs(int u, ll rest, int t) {
    if (u == t) {
        return rest;
    }
    ll flow = 0;
    for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            ll k = dfs(v, min(rest, (ll) lim), t);
            flow += k;
            rest -= k;
            limit[e] -= (int) k;
            limit[e ^ 1] += (int) k;
        }
    }
    return flow;
}

ll maxflow(int s, int t) {
    ll ans = 0;
    bfs(s);
    while (dis[t] != n) {
        ans += dfs(s, INF, t);
        bfs(s);
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int s, t;
    cin >> n >> m >> s >> t;
    cntg = 1;
    for (int i = 1, u, v, w; i <= m; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, 0);
    }
    ll ans = maxflow(s, t);
    cout << ans << '\n';
    return 0;
}
#endif