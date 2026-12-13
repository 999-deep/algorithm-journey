// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code01_GridNumberTaking1
// 题目：方格取数加强版（洛谷 P2045）
// 题意：n*n 矩阵，每格非负收益；从 (1,1) 走到 (n,n) 共走 k 次，每步只能向右/下；
//       同一格子的收益只在第一次经过时获得，求最大总收益。
// 题目链接：https://www.luogu.com.cn/problem/P2045
// 数据：1 <= n <= 50 / 0 <= k <= 10 / 0 <= 格子的值 <= 1000
// 原文件  ：src/class210/Code01_GridNumberTaking1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GridNumberTaking1.cpp -o Code01
// 说明    ：ACM 模式，原样提交即可；原 java 用 FastReader，这里换成关同步的 cin。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code01_GridNumberTaking1 {

    static const int MAXG = 51;
    static const int MAXN = 5001;
    static const int MAXM = 10001;
    static const int INF = 1000000001;

    inline static int n;

    inline static int mat[MAXG][MAXG];

    // 链式前向星，cntg 从 1 开始，0 当作"没有边"的哨兵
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

    // 小根堆，元素 {dist, 节点}，按 dist 比较（java 的 Integer.compare(a[0], b[0])）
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

    // 只跑剩余容量 > 0 的边，求初始势能 h[]，顺带判负环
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

    // 势能 dijkstra：边权用 cost[e] + h[u] - h[v] 保证非负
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
    using C = Code01_GridNumberTaking1;
    int side, k;
    cin >> side >> k;
    for (int i = 1; i <= side; i++) {
        for (int j = 1; j <= side; j++) {
            cin >> C::mat[i][j];
        }
    }
    int ans = 0;
    // k == 0 时一次都不走，答案就是 0，不用建图
    if (k > 0) {
        int cells = side * side;
        C::n = cells << 1;
        int s = 1;
        int t = C::n;
        C::cntg = 1;
        for (int i = 1; i <= side; i++) {
            for (int j = 1; j <= side; j++) {
                // u 是当前格子的入点，v 是当前格子的出点，c 是当前格子的收益
                int u = (i - 1) * side + j;
                int v = cells + u;
                int c = C::mat[i][j];
                // 第一次经过可以获得收益，取负值转化成求解最大费用
                C::addEdge(u, v, 1, -c);
                C::addEdge(v, u, 0, c);
                // 其余路径也能经过，但是收益为 0
                C::addEdge(u, v, k - 1, 0);
                C::addEdge(v, u, 0, 0);
                // 从当前格子的出点，向右走，连到右格子的入点
                if (j < side) {
                    C::addEdge(v, u + 1, k, 0);
                    C::addEdge(u + 1, v, 0, 0);
                }
                // 从当前格子的出点，向下走，连到下格子的入点
                if (i < side) {
                    C::addEdge(v, u + side, k, 0);
                    C::addEdge(u + side, v, 0, 0);
                }
            }
        }
        C::ssp(s, t);
        ans = -C::mincost;
    }
    cout << ans << '\n';
    return 0;
}
