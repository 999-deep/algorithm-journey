// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code07_Prom1
// 题目：新生舞会（洛谷 P3705）
// 题意：k 名男生、k 名女生配成 k 对；a[i][j] 是喜爱值，b[i][j] 是讨厌值；
//       方案得分 = 喜爱值之和 / 讨厌值之和，求最大得分，四舍五入保留 6 位小数。
// 题目链接：https://www.luogu.com.cn/problem/P3705
// 数据：1 <= k <= 100 / 1 <= 喜爱值、讨厌值 <= 10^4
// 原文件  ：src/class210/Code07_Prom1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Prom1.cpp -o Code07
// 说明    ：ACM 模式，原样提交即可。费用是浮点数，势能用 double。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code07_Prom1 {

    using ll = long long;

    static const int MAXN = 301;
    static const int MAXM = 20001;
    // java: public static long INF = 1L << 60; 这里用 long long，MinGW 的 long 只有 32 位
    static constexpr ll INF = 1LL << 60;

    inline static int k, n, s, t;

    inline static int a[MAXN][MAXN];
    inline static int b[MAXN][MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static ll weight[MAXM << 1];
    // 费用是 double：贡献值 a[i][j] - x * b[i][j] 带小数
    inline static double cost[MAXM << 1];
    inline static int cntg;

    inline static ll flow[MAXN];
    inline static int pre[MAXN];

    inline static queue<int> que;
    inline static double h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    using Node = pair<double, int>;
    inline static priority_queue<Node, vector<Node>, greater<Node>> heap;
    inline static double dist[MAXN];
    inline static bool vis[MAXN];

    inline static ll maxflow;
    inline static double mincost;

    static void addEdge(int u, int v, ll w, double c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        cost[cntg] = c;
        head[u] = cntg;
    }

    static bool spfa(int s) {
        for (int i = 1; i <= n; i++) {
            h[i] = (double) INF;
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
                ll w = weight[e];
                double c = cost[e];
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
            dist[i] = (double) INF;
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
            double d = cur.first;
            int u = cur.second;
            if (vis[u]) {
                continue;
            }
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                ll w = weight[e];
                double c = cost[e] + h[u] - h[v];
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
        maxflow = 0;
        mincost = 0;
        dijkstra(s);
        while (flow[t] != -1) {
            maxflow += flow[t];
            for (int u = t; u != s; u = to[pre[u] ^ 1]) {
                weight[pre[u]] -= flow[t];
                weight[pre[u] ^ 1] += flow[t];
                mincost += flow[t] * cost[pre[u]];
            }
            for (int i = 1; i <= n; i++) {
                if (dist[i] != (double) INF) {
                    h[i] += dist[i];
                }
            }
            dijkstra(s);
        }
        return false;
    }

    // 01 分数规划：判断是否存在方案使 sum(a - x*b) >= 0，等价于最大得分 >= x
    static bool check(double x) {
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
        }
        cntg = 1;
        // 男生 i 的编号为 i，女生 i 的编号为 k + i
        for (int i = 1; i <= k; i++) {
            addEdge(s, i, 1, 0);
            addEdge(i, s, 0, 0);
            addEdge(k + i, t, 1, 0);
            addEdge(t, k + i, 0, 0);
        }
        // 01 分数规划的常见转化
        for (int i = 1; i <= k; i++) {
            for (int j = 1; j <= k; j++) {
                // 男生 i 和女生 j 配对的贡献值 = 喜爱值 - 讨厌值 * x
                // 贡献值取相反数，求出最大的贡献和
                double c = a[i][j] - x * b[i][j];
                addEdge(i, k + j, 1, -c);
                addEdge(k + j, i, 0, c);
            }
        }
        ssp(s, t);
        // -mincost 是最大贡献和
        return -mincost >= 0;
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Prom1;
    cin >> C::k;
    for (int i = 1; i <= C::k; i++) {
        for (int j = 1; j <= C::k; j++) {
            cin >> C::a[i][j];
        }
    }
    for (int i = 1; i <= C::k; i++) {
        for (int j = 1; j <= C::k; j++) {
            cin >> C::b[i][j];
        }
    }
    C::n = C::k << 1;
    C::s = ++C::n;
    C::t = ++C::n;
    double l = 0, r = 10000;
    for (int i = 1; i <= 60; i++) {
        double x = (l + r) / 2;
        if (C::check(x)) {
            l = x;
        } else {
            r = x;
        }
    }
    cout << fixed << setprecision(6) << l << '\n';
    return 0;
}