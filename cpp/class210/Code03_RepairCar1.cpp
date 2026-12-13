// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code03_RepairCar1
// 题目：修车（洛谷 P2053）
// 题意：a 个技师、b 辆车，mat[i][j] 是 j 号技师修 i 号车的时间；每车只能给一个技师，
//       技师修完一辆才能修下一辆；等待时间 = 到修好为止的总时间，求平均等待时间最小值，
//       保留两位小数。
// 题目链接：https://www.luogu.com.cn/problem/P2053
// 数据：2 <= a <= 9 / 1 <= b <= 60 / 1 <= mat[i][j] <= 1000
// 原文件  ：src/class210/Code03_RepairCar1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_RepairCar1.cpp -o Code03
// 说明    ：ACM 模式，原样提交即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code03_RepairCar1 {

    static const int MAXN = 1001;
    static const int MAXM = 50001;
    static const int INF = 1000000001;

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
    using C = Code03_RepairCar1;
    int a, b;
    cin >> a >> b;
    // 节点 1..b 是车，b+1..b+a*b 是"技师的倒数第 k 个修车位"，再往后是 s、t
    C::n = b + a * b;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    for (int i = 1; i <= b; i++) {
        C::addEdge(s, i, 1, 0);
        C::addEdge(i, s, 0, 0);
        for (int j = 1, time; j <= a; j++) {
            cin >> time;
            // u 是 j 号技师倒数第 k 个修车位置的编号，从 i 向 u 连边，表示 i 号车安排在这里
            // 因为是倒数第 k 个，所以当前车主和之后的 k-1 个车主，都要等这辆车修好
            // 本车的修理时间 time，费用 c 为 time * k
            for (int k = 1; k <= b; k++) {
                int u = j * b + k;
                int c = time * k;
                C::addEdge(i, u, 1, c);
                C::addEdge(u, i, 0, -c);
            }
        }
    }
    // 每个修车位置向汇点连一条容量 1、费用 0 的边，保证每个位置最多安排一辆车
    for (int u = b + 1; u < s; u++) {
        C::addEdge(u, t, 1, 0);
        C::addEdge(t, u, 0, 0);
    }
    C::ssp(s, t);
    double ans = (double) C::mincost / b;
    cout << fixed << setprecision(2) << ans << '\n';
    return 0;
}
