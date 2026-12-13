// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）
// Code04_HLPP2 · HLPP 算法（原文件里的 C++ 版）
// 题目：网络最大流（加强版）· 洛谷 P4722
//   n 个点、m 条有向边，给定源点 s、汇点 t 和每条边的容量，求最大流。
//   1 <= n <= 1200，1 <= m <= 120000。
// 题目链接：https://www.luogu.com.cn/problem/P4722
// 原文件  ：src/class208/Code04_HLPP2.java
//           该文件整个是注释掉的 C++ 实现，本文件取消注释、补头文件，
//           逻辑与原 java 版 Code04_HLPP1 完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_HLPP2.cpp -o Code04_HLPP2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 1201;
const int MAXM = 120001;
int n, m;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int limit[MAXM << 1];
int cntg;

ll excess[MAXN];
int dis[MAXN];
int que[MAXN];
int cur[MAXN];
int gap[MAXN << 1];

int bucket[MAXN << 1];
int nextActive[MAXN];
int highest;

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    limit[cntg] = w;
    head[u] = cntg;
}

void addActive(int u) {
    highest = max(highest, dis[u]);
    nextActive[u] = bucket[dis[u]];
    bucket[dis[u]] = u;
}

void pushFlow(int u, int v, int e, ll k) {
    excess[u] -= k;
    excess[v] += k;
    limit[e] -= (int) k;
    limit[e ^ 1] += (int) k;
}

void bfs(int t) {
    for (int i = 1; i <= n; i++) {
        dis[i] = n + 1;
        cur[i] = head[i];
    }
    dis[t] = 0;
    int l = 1, r = 0;
    que[++r] = t;
    while (l <= r) {
        int u = que[l++];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dis[v] == n + 1 && limit[e ^ 1] > 0) {
                dis[v] = dis[u] + 1;
                que[++r] = v;
            }
        }
    }
}

void relabel(int u) {
    int h = dis[u];
    if (gap[h] == 1) {
        // 标号层计数从 1 掉到 0，说明这一层被「挖断」，
        // 标号在 [h, n-1] 的点都回不到汇点了，统一改成 n + 1
        for (int i = 1; i <= n; i++) {
            if (dis[i] >= h && dis[i] < n) {
                gap[dis[i]]--;
                dis[i] = n + 1;
                gap[dis[i]]++;
                cur[i] = head[i];
            }
        }
    } else {
        int lowest = (n << 1) - 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (u != v && limit[e] > 0) {
                lowest = min(lowest, dis[v]);
            }
        }
        gap[h]--;
        dis[u] = lowest + 1;
        gap[dis[u]]++;
        cur[u] = head[u];
    }
}

void discharge(int s, int t) {
    int u = bucket[highest];
    bucket[highest] = nextActive[u];
    int e = cur[u];
    while (excess[u] > 0) {
        cur[u] = e;
        if (e > 0) {
            int v = to[e];
            int lim = limit[e];
            if (dis[u] == dis[v] + 1 && lim > 0) {
                if (v != s && v != t && excess[v] == 0) {
                    addActive(v);
                }
                pushFlow(u, v, e, min(excess[u], (ll) lim));
            }
            e = nxt[e];
        } else {
            relabel(u);
            e = cur[u];
        }
    }
}

ll maxflow(int s, int t) {
    bfs(t);
    if (dis[s] == n + 1) {
        return 0;
    }
    dis[s] = n;
    for (int i = 1; i <= n; i++) {
        gap[dis[i]]++;
    }
    for (int e = head[s]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dis[v] < n) {
            pushFlow(s, v, e, limit[e]);
        }
    }
    for (int i = 0; i <= (n << 1); i++) {
        bucket[i] = 0;
    }
    highest = -1;
    for (int i = 1; i <= n; i++) {
        if (i != s && i != t && excess[i] > 0) {
            addActive(i);
        }
    }
    while (highest >= 0) {
        if (bucket[highest] == 0) {
            highest--;
        } else {
            discharge(s, t);
        }
    }
    return excess[t];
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