// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code02_AlmostPermutation1
// 题目：近似排列（洛谷 CF863F · Codeforces 863F）
// 题意：数组长度 n，每个数是 1..n 的整数且可重复；q 条限制 op l r v，
//       op=1 要求 [l,r] 每个数 >= v，op=2 要求 <= v；代价为各数字出现次数的平方和，
//       求满足全部限制的最小代价，无解输出 -1。
// 题目链接：https://codeforces.com/problemset/problem/863/F
// 数据：1 <= n <= 50 / 0 <= q <= 100
// 原文件  ：src/class210/Code02_AlmostPermutation1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_AlmostPermutation1.cpp -o Code02
// 说明    ：ACM 模式，原样提交即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code02_AlmostPermutation1 {

    static const int MAXN = 201;
    static const int MAXM = 10001;
    static const int INF = 1000000001;

    inline static int n;

    // 每个位置能填的数的区间
    inline static int low[MAXN];
    inline static int high[MAXN];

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

    using Node = pair<int, int>;
    inline static priority_queue<Node, vector<Node>, greater<Node>> heap;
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
                int v = to[e], w = weight[e], c = cost[e];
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
        heap = decltype(heap)();
        heap.push({0, s});
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int d = cur.first;
            int u = cur.second;
            if (vis[u]) {
                continue;
            }
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e], w = weight[e];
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_AlmostPermutation1;
    int len, q;
    cin >> len >> q;
    C::n = len << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    // 每个位置先放宽到 [1, len]，再被每条限制收紧
    for (int i = 1; i <= len; i++) {
        C::low[i] = 1;
        C::high[i] = len;
    }
    for (int i = 1, op, l, r, v; i <= q; i++) {
        cin >> op >> l >> r >> v;
        for (int j = l; j <= r; j++) {
            if (op == 1) {
                C::low[j] = max(C::low[j], v);
            } else {
                C::high[j] = min(C::high[j], v);
            }
        }
    }
    // 源点 -> 位置（每个位置必须恰好放一个数）
    for (int i = 1; i <= len; i++) {
        C::addEdge(s, i, 1, 0);
        C::addEdge(i, s, 0, 0);
        for (int v = C::low[i]; v <= C::high[i]; v++) {
            C::addEdge(i, len + v, 1, 0);
            C::addEdge(len + v, i, 0, 0);
        }
    }
    // 数字 v 第 k 次出现时，代价从 (k-1)*(k-1) 增加到 k*k，新增代价为 2*k - 1
    // 因此数字 v 向汇点连 len 条平行边，每条容量 1，费用依次 1, 3, 5 ..
    // 如果数字 v 出现 x 次，最小费用流会选最便宜的 x 条边，费用恰好为 x*x
    for (int v = 1; v <= len; v++) {
        for (int k = 1, c = 1; k <= len; k++, c += 2) {
            C::addEdge(len + v, t, 1, c);
            C::addEdge(t, len + v, 0, -c);
        }
    }
    C::ssp(s, t);
    // 满流说明 len 个位置全都安排好了，否则就是某个位置无解
    if (C::maxflow == len) {
        cout << C::mincost << '\n';
    } else {
        cout << -1 << '\n';
    }
    return 0;
}
