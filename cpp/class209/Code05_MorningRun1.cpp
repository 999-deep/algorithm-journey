// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code05_MorningRun1 · 费用流应用：晨跑（拆点限制点容量，Java 直译）
// 题目：洛谷 P2153 [SCOI2007] 晨跑
//   n 个点、m 条有向边，源点 1、汇点 n；每条边给 u v c，容量都是 1，c 是费用。
//   除源汇外，每个点最多允许 1 单位流量通过（源汇不限）。
//   求 1 → n 的最大流，以及该最大流下的最小费用。
// 题目链接：https://www.luogu.com.cn/problem/P2153
// 原文件  ：src/class209/Code05_MorningRun1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MorningRun1.cpp -o Code05_MorningRun1
// 说明    ：点容量 → 拆点。点 i 拆成 i（入）和 i+n（出），中间连一条容量边；
//           原图中的 u → v 变成 u+n → v。源汇的拆点边设 INF，其他点设 1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MorningRun1 {

    static constexpr int MAXN = 401;

    static constexpr int MAXM = 30001;

    static constexpr int INF = 1000000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cost[MAXM << 1];
    inline static int cntg;

    inline static int flow[MAXN];
    inline static int pre[MAXN];

    inline static queue<int> que;
    inline static int h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    struct HeapNode {
        int dist;
        int u;

        bool operator<(const HeapNode &other) const {
            return dist > other.dist;
        }
    };

    inline static priority_queue<HeapNode> heap;
    inline static int dist[MAXN];
    inline static bool vis[MAXN];

    inline static int maxflow, mincost;

    static void addEdge(int u, int v, int w, int c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        cost[cntg] = c;
        head[u] = cntg;
    }

    static bool spfa(int s) {
        for (int i = 1; i <= n; i++) {
            h[i] = INF;
            update[i] = 0;
            enter[i] = false;
        }
        h[s] = 0;
        update[s] = 1;
        enter[s] = true;
        que = queue<int>();
        que.push(s);
        while (!que.empty()) {
            int u = que.front();
            que.pop();
            enter[u] = false;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                int c = cost[e];
                if (w > 0 && h[v] > h[u] + c) {
                    h[v] = h[u] + c;
                    if (!enter[v]) {
                        if (++update[v] > n) {
                            return true;
                        }
                        que.push(v);
                        enter[v] = true;
                    }
                }
            }
        }
        return false;
    }

    static void dijkstra(int s) {
        for (int i = 1; i <= n; i++) {
            dist[i] = INF;
            flow[i] = -1;
            vis[i] = false;
        }
        flow[s] = INF;
        dist[s] = 0;
        heap = priority_queue<HeapNode>();
        heap.push({0, s});
        while (!heap.empty()) {
            HeapNode cur = heap.top();
            heap.pop();
            int d = cur.dist;
            int u = cur.u;
            if (!vis[u]) {
                vis[u] = true;
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    int w = weight[e];
                    int c = cost[e] + h[u] - h[v];
                    if (w > 0 && !vis[v] && dist[v] > d + c) {
                        dist[v] = dist[u] + c;
                        flow[v] = min(w, flow[u]);
                        pre[v] = e;
                        heap.push({dist[v], v});
                    }
                }
            }
        }
    }

    static bool ssp(int s, int t) {
        bool negCycle = spfa(s);
        if (negCycle) {
            return true;
        }
        maxflow = mincost = 0;
        dijkstra(s);
        while (flow[t] != -1) {
            maxflow += flow[t];
            for (int u = t; u != s; u = to[pre[u] ^ 1]) {
                weight[pre[u]] -= flow[t];
                weight[pre[u] ^ 1] += flow[t];
                mincost += flow[t] * cost[pre[u]];
            }
            for (int i = 1; i <= n; i++) {
                if (dist[i] != INF) {
                    h[i] += dist[i];
                }
            }
            dijkstra(s);
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_MorningRun1;
    cin >> C::n >> C::m;
    C::cntg = 1;
    // 源点、汇点拆开后的中间边不限流量
    C::addEdge(1, 1 + C::n, C::INF, 0);
    C::addEdge(1 + C::n, 1, 0, 0);
    C::addEdge(C::n, C::n + C::n, C::INF, 0);
    C::addEdge(C::n + C::n, C::n, 0, 0);
    // 中间点：入点 → 出点，容量 1（每个点最多过 1 单位流量）
    for (int i = 2; i < C::n; i++) {
        C::addEdge(i, i + C::n, 1, 0);
        C::addEdge(i + C::n, i, 0, 0);
    }
    for (int i = 1, u, v, c; i <= C::m; i++) {
        cin >> u >> v >> c;
        // 原图边 u → v 从 u 的出点出发，容量 1
        C::addEdge(u + C::n, v, 1, c);
        C::addEdge(v, u + C::n, 0, -c);
    }
    // 拆点之后点数翻倍，spfa / dijkstra 的循环上界都用新的 n
    C::n <<= 1;
    C::ssp(1, C::n);
    cout << C::maxflow << ' ' << C::mincost << '\n';
    return 0;
}
#endif