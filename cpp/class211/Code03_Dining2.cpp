// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code03_Dining2
// 题目：晚餐（Dining） · 洛谷 P2891
//   原 java 目录里这一份的正文是注释掉的 C++ 版，这里整理成合法、可编译的 cpp。
// 题目链接：https://www.luogu.com.cn/problem/P2891
// 原文件  ：src/class211/Code03_Dining2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Dining2.cpp -o bin
// 说明    ：与 Code0X 同名 Java 版逻辑完全一样，保留原 C++ 版的全局数组写法。
// ============================================================

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 501;
const int MAXM = 30001;
int INF = 1 << 30;
int n;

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, f, d;
    cin >> k >> f >> d;
    int food = k << 1;
    int drink = food + f;
    n = k + k + f + d;
    int s = ++n;
    int t = ++n;
    cntg = 1;
    for (int i = 1; i <= f; i++) {
        addEdge(s, food + i, 1);
        addEdge(food + i, s, 0);
    }
    for (int i = 1; i <= d; i++) {
        addEdge(drink + i, t, 1);
        addEdge(t, drink + i, 0);
    }
    for (int i = 1, fsiz, dsiz, u, v; i <= k; i++) {
        cin >> fsiz >> dsiz;
        addEdge(i, k + i, 1);
        addEdge(k + i, i, 0);
        for (int j = 1; j <= fsiz; j++) {
            cin >> u;
            addEdge(food + u, i, 1);
            addEdge(i, food + u, 0);
        }
        for (int j = 1; j <= dsiz; j++) {
            cin >> v;
            addEdge(k + i, drink + v, 1);
            addEdge(drink + v, k + i, 0);
        }
    }
    cout << maxflow(s, t) << '\n';
    return 0;
}
