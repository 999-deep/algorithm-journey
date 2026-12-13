// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code02_SSP_Dijkstra_1 · 费用流主力模版：SSP + 势能 + Dijkstra
// 题目：洛谷 P3381 【模板】最小费用最大流
//   共 n 个点、m 条有向边，给定源点 s、汇点 t；每条边给 u v w c，
//   w 是容量、c 是单位费用。求最大流 + 该最大流下的最小费用。
// 题目链接：https://www.luogu.com.cn/problem/P3381
// 原文件  ：src/class209/Code02_SSP_Dijkstra_1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SSP_Dijkstra_1.cpp -o Code02_SSP_Dijkstra_1
// 说明    ：先用一次 SPFA 算出初始势能 h（= 原始单位费用最短路，可负），
//           之后每轮把边权换成"非负的"约化费用 c + h[u] - h[v]，就能用 Dijkstra，
//           增广完再把 dist 累加进 h。复杂度 O(F * m * log m)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SSP_Dijkstra_1 {

    static constexpr int MAXN = 5001;

    static constexpr int MAXM = 50001;

    static constexpr int INF = 1000000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cost[MAXM << 1];
    inline static int cntg;

    // ssp 算法，单路增广，所需的瓶颈流量和前驱边
    inline static int flow[MAXN];
    inline static int pre[MAXN];

    // ssp 算法，计算初始势能，spfa 算法 O(n * m)
    inline static queue<int> que;
    inline static int h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    // 堆元素：原 java 是 int[]{dist, u} 并用 a[0] 比较，这里换成只比 dist 的小根堆
    struct HeapNode {
        int dist;
        int u;

        // 注意：priority_queue 是大根堆，所以这里把比较反过来写
        bool operator<(const HeapNode &other) const {
            return dist > other.dist;
        }
    };

    // ssp 算法，计算费用最小的增广路，Dijkstra 算法
    // 普通堆实现 O(F * m * log m)，反向索引堆实现 O(F * m * log n)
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

    // 计算初始势能
    // 返回是否发现从 s 可达的负费用环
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
            // 同一个点可能被压进堆多次，取第一次弹出的（vis 判重）
            if (!vis[u]) {
                vis[u] = true;
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    int w = weight[e];
                    // 约化费用：h 是上一轮的势能，保证结果非负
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

    // 返回是否发现从 s 可达的负费用环
    // 如果初始时没有负费用环，那么后续每次增广都没有，课上解释了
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
            // 把这一轮的约化最短路累加进势能，下一轮继续非负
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
    using C = Code02_SSP_Dijkstra_1;
    int s, t;
    cin >> C::n >> C::m >> s >> t;
    C::cntg = 1;
    for (int i = 1, u, v, w, c; i <= C::m; i++) {
        cin >> u >> v >> w >> c;
        C::addEdge(u, v, w, c);
        C::addEdge(v, u, 0, -c);
    }
    if (C::ssp(s, t)) {
        cout << -1 << '\n';
    } else {
        cout << C::maxflow << ' ' << C::mincost << '\n';
    }
    return 0;
}
#endif