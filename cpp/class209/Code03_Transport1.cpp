// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code03_Transport1 · 费用流应用：运输问题（Java 直译）
// 题目：洛谷 P4015 运输问题
//   有 a 个仓库（给定库存量）、b 个商店（给定需求量），库存总和 = 需求总和；
//   c[i][j] 是仓库 i 向商店 j 运 1 单位货的费用。
//   求把货全部运完、恰好满足每个商店需求时的最小运输费用和最大运输费用。
// 题目链接：https://www.luogu.com.cn/problem/P4015
// 原文件  ：src/class209/Code03_Transport1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Transport1.cpp -o Code03_Transport1
// 说明    ：建图 = 超级源点 S → 仓库（容量=库存,费用0）、仓库 → 商店（容量 INF,
//           费用 c[i][j]）、商店 → 超级汇点 T（容量=需求,费用0）。
//           最大费用 = 把所有单位费用取反后再跑一遍最小费用。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Transport1 {

    static constexpr int MAXN = 301;

    static constexpr int MAXM = 20001;

    static constexpr int INF = 1000000001;

    inline static int n;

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
    using C = Code03_Transport1;
    int a, b;
    cin >> a >> b;
    C::n = a + b;
    // 注意这里的编号：1..a 是仓库，a+1..a+b 是商店，然后 n 自增出 S、T
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    // 超级源点 s 向仓库连边
    for (int i = 1, w; i <= a; i++) {
        cin >> w;
        C::addEdge(s, i, w, 0);
        C::addEdge(i, s, 0, 0);
    }
    // 商店向超级汇点 t 连边
    for (int j = 1, w; j <= b; j++) {
        cin >> w;
        C::addEdge(a + j, t, w, 0);
        C::addEdge(t, a + j, 0, 0);
    }
    // 仓库向商店连边，设置单位费用
    for (int i = 1, c; i <= a; i++) {
        for (int j = 1; j <= b; j++) {
            cin >> c;
            C::addEdge(i, a + j, C::INF, c);
            C::addEdge(a + j, i, 0, -c);
        }
    }
    // 最小费用的求解
    C::ssp(s, t);
    int ans1 = C::mincost;
    // 每条边的单位费用取相反数，最小费用模版求解最大费用
    for (int e = 2; e <= C::cntg; e += 2) {
        // 恢复初始正向边的剩余容量：增广后 正边剩余 + 反边流量 = 初始容量
        C::weight[e] += C::weight[e ^ 1];
        C::weight[e ^ 1] = 0;
        C::cost[e] = -C::cost[e];
        C::cost[e ^ 1] = -C::cost[e ^ 1];
    }
    // 最大费用的求解
    C::ssp(s, t);
    // 结果取相反数才是真实的最大费用
    int ans2 = -C::mincost;
    cout << ans1 << '\n';
    cout << ans2 << '\n';
    return 0;
}
#endif