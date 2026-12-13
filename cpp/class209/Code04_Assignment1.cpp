// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code04_Assignment1 · 费用流应用：分配问题（Java 直译）
// 题目：洛谷 P4014 分配问题
//   有 n 个人、n 件工作，每人恰好做一件、每件恰好一个人做；
//   c[i][j] 是第 i 人做第 j 件工作产生的效益。
//   求最小总效益和最大总效益。
// 题目链接：https://www.luogu.com.cn/problem/P4014
// 原文件  ：src/class209/Code04_Assignment1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Assignment1.cpp -o Code04_Assignment1
// 说明    ：二分图完美匹配的费用流版，人人边、工作到汇点的容量都是 1，
//           跑满流量就等价于一个排列；最大效益同样是费用取反再跑一遍。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Assignment1 {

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
    using C = Code04_Assignment1;
    int k;
    cin >> k;
    // 1..k 是人，k+1..2k 是工作，然后 n 自增出 S、T
    C::n = k + k;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    for (int i = 1; i <= k; i++) {
        C::addEdge(s, i, 1, 0);
        C::addEdge(i, s, 0, 0);
    }
    for (int j = 1; j <= k; j++) {
        C::addEdge(k + j, t, 1, 0);
        C::addEdge(t, k + j, 0, 0);
    }
    for (int i = 1, c; i <= k; i++) {
        for (int j = 1; j <= k; j++) {
            cin >> c;
            C::addEdge(i, k + j, C::INF, c);
            C::addEdge(k + j, i, 0, -c);
        }
    }
    C::ssp(s, t);
    int ans1 = C::mincost;
    for (int e = 2; e <= C::cntg; e += 2) {
        C::weight[e] += C::weight[e ^ 1];
        C::weight[e ^ 1] = 0;
        C::cost[e] = -C::cost[e];
        C::cost[e ^ 1] = -C::cost[e ^ 1];
    }
    C::ssp(s, t);
    int ans2 = -C::mincost;
    cout << ans1 << '\n';
    cout << ans2 << '\n';
    return 0;
}
#endif