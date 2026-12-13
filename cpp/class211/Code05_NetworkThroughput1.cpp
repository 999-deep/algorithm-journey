// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code05_NetworkThroughput1
// 题目：网络吞吐量 · 洛谷 P3171 / CQOI2015
//   k 个路由器、m 条双向链路（有长度），每个路由器有吞吐量上限；
//   数据包只沿 1 到 k 的最短路走，求每秒最多发多少包。
// 题目链接：https://www.luogu.com.cn/problem/P3171
// 原文件  ：src/class211/Code05_NetworkThroughput1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NetworkThroughput1.cpp -o Code05
// 说明    ：ACM 模式，提交时把类名改成 Main。先 Dijkstra 求最短路，再在最短路 DAG 上跑最大流。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 网络吞吐量
// 1 <= k <= 500   1 <= m <= 100000   1 <= 链路长度、路由器吞吐量 <= 10^9

struct Code05_NetworkThroughput1 {

    static const int MAXK = 501;
    static const int MAXN = 1001;
    static const int MAXM = 200001;
    static constexpr ll INF = 1LL << 60;
    inline static int n;

    // 路由器数量最多 500，原图使用邻接矩阵建图即可
    inline static ll graph[MAXK][MAXK];

    // dijkstra 算法
    struct HeapNode {
        ll dist;
        int u;
        bool operator<(const HeapNode &other) const {
            return dist > other.dist; // 小根堆
        }
    };
    inline static priority_queue<HeapNode> heap;
    inline static ll dist[MAXN];
    inline static bool vis[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static ll limit[MAXM << 1];
    inline static int cntg;

    inline static int dis[MAXN];
    inline static int que[MAXN];
    inline static int cur[MAXN];

    static void addEdge(int u, int v, ll w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    static void bfs(int s) {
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
                ll lim = limit[e];
                if (dis[v] == n && lim > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
    }

    static ll dfs(int u, ll rest, int t) {
        if (u == t) {
            return rest;
        }
        ll flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            ll lim = limit[e];
            if (dis[u] + 1 == dis[v] && lim > 0) {
                ll k = dfs(v, min(rest, lim), t);
                flow += k;
                rest -= k;
                limit[e] -= k;
                limit[e ^ 1] += k;
            }
        }
        return flow;
    }

    static ll maxflow(int s, int t) {
        ll flow = 0;
        bfs(s);
        while (dis[t] != n) {
            flow += dfs(s, INF, t);
            bfs(s);
        }
        return flow;
    }

    static void dijkstra(int s, int k) {
        for (int i = 1; i <= k; i++) {
            dist[i] = INF;
            vis[i] = false;
        }
        dist[s] = 0;
        heap = priority_queue<HeapNode>();
        heap.push({0, s});
        while (!heap.empty()) {
            HeapNode node = heap.top();
            heap.pop();
            ll d = node.dist;
            int u = node.u;
            if (!vis[u]) {
                vis[u] = true;
                for (int v = 1; v <= k; v++) {
                    if (graph[u][v] != INF && !vis[v] && dist[v] > d + graph[u][v]) {
                        dist[v] = d + graph[u][v];
                        heap.push({dist[v], v});
                    }
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_NetworkThroughput1;
    int k, m;
    if (!(cin >> k >> m)) {
        return 0;
    }
    for (int i = 1; i <= k; i++) {
        for (int j = 1; j <= k; j++) {
            C::graph[i][j] = C::INF;
        }
    }
    // 如果 u 和 v 之间有多条直接链路，只保留长度最短的一条
    for (int i = 1, u, v, d; i <= m; i++) {
        cin >> u >> v >> d;
        if (d < C::graph[u][v]) {
            C::graph[u][v] = d;
            C::graph[v][u] = d;
        }
    }
    // 求 1 号路由器到各个路由器的最短距离
    C::dijkstra(1, k);
    // i 号路由器的入点为 i，出点为 k + i
    C::n = k << 1;
    int s = 1;
    int t = C::n;
    C::cntg = 1;
    for (int i = 1, w; i <= k; i++) {
        cin >> w;
        if (i == 1 || i == k) {
            C::addEdge(i, k + i, C::INF);
            C::addEdge(k + i, i, 0);
        } else {
            C::addEdge(i, k + i, w);
            C::addEdge(k + i, i, 0);
        }
    }
    for (int u = 1; u <= k; u++) {
        if (C::dist[u] != C::INF) {
            for (int v = 1; v <= k; v++) {
                // 如果 u 到 v 是最短路的边，那么 u 的出点连向 v 的入点
                if (C::graph[u][v] != C::INF && C::dist[u] + C::graph[u][v] == C::dist[v]) {
                    C::addEdge(k + u, v, C::INF);
                    C::addEdge(v, k + u, 0);
                }
            }
        }
    }
    cout << C::maxflow(s, t) << '\n';
    return 0;
}
#endif