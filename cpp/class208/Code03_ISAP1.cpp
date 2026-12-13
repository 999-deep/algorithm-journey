// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）
// Code03_ISAP1 · ISAP（Improved Shortest Augmenting Path）算法
// 题目：网络最大流 · 洛谷 P3376
//   n 个点、m 条有向边，给定源点 s、汇点 t 和每条边的容量，求最大流。
// 题目链接：https://www.luogu.com.cn/problem/P3376
// 原文件  ：src/class208/Code03_ISAP1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ISAP1.cpp -o Code03_ISAP
// 说明    ：ACM 模式。dfs 递归深度 <= 标号 <= n <= 200，不会爆栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_ISAP1 {

    static constexpr int MAXN = 201;

    static constexpr int MAXM = 5001;

    static constexpr long long INF = 1LL << 60;

    inline static int n, m;

    inline static int head[MAXN];

    inline static int nxt[MAXM << 1];

    inline static int to[MAXM << 1];

    inline static int limit[MAXM << 1];

    inline static int cntg;

    // dis[u]：u 到汇点 t 的距离标号（反向 bfs 得到），到不了记 n
    inline static int dis[MAXN];

    inline static int que[MAXN];

    // 当前弧
    inline static int cur[MAXN];

    // gap[i]：标号恰好为 i 的节点个数，用来做 gap 优化
    inline static int gap[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    // 只做一次，从汇点 t 反向 bfs；反向边有剩余容量才说明正向能走
    static void bfs(int t) {
        gap[0] = 0;
        for (int i = 1; i <= n; i++) {
            gap[i] = 0;
            dis[i] = n;
            cur[i] = head[i];
        }
        dis[t] = 0;
        int l = 1, r = 0;
        que[++r] = t;
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                // 从 u 反向走到 v，等价于正向的 v -> u，所以看 e^1 的剩余容量
                if (dis[v] == n && limit[e ^ 1] > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            gap[dis[i]]++;
        }
    }

    static long long dfs(int u, long long rest, int s, int t) {
        if (u == t) {
            return rest;
        }
        long long flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            int lim = limit[e];
            // 只走标号恰好减 1 的边（和 Dinic 走深度 +1 对应）
            if (dis[u] == dis[v] + 1 && lim > 0) {
                long long k = dfs(v, min(rest, (long long) lim), s, t);
                flow += k;
                rest -= k;
                limit[e] -= (int) k;
                limit[e ^ 1] += (int) k;
                // 源点标号被 gap 优化置成 n，整局结束
                if (dis[s] == n) {
                    return flow;
                }
            }
        }
        if (rest > 0) {
            // 还有没推完的量，说明 u 这条路走不通了，局部重标号
            if (--gap[dis[u]] > 0) {
                int lowest = n - 1;
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    if (u != v && limit[e] > 0) {
                        lowest = min(lowest, dis[v]);
                    }
                }
                // 隐蔽的坑点
                // 非源点 u 在 dfs 中，有父节点，父节点标号为 dis[u] + 1
                // 如果 flow > 0，那么 dfs 返回后，才会增加 u 指向父节点的剩余容量
                // 调整剩余容量是回到父节点之后才完成的，所以此时重标号，需要考虑这种情况
                // 防止可用节点，没有考虑父节点的情况
                if (u != s && flow > 0) {
                    lowest = min(lowest, dis[u] + 1);
                }
                dis[u] = lowest + 1;
                gap[dis[u]]++;
                cur[u] = head[u];
            } else {
                // 这一层没人了，源点再也到不了汇点，收工
                dis[s] = n;
            }
        }
        return flow;
    }

    static long long maxflow(int s, int t) {
        long long ans = 0;
        bfs(t);
        while (dis[s] != n) {
            ans += dfs(s, INF, s, t);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using ISAP = Code03_ISAP1;
    int s, t;
    cin >> ISAP::n >> ISAP::m >> s >> t;
    ISAP::cntg = 1;
    for (int i = 1, u, v, w; i <= ISAP::m; i++) {
        cin >> u >> v >> w;
        ISAP::addEdge(u, v, w);
        ISAP::addEdge(v, u, 0);
    }
    cout << ISAP::maxflow(s, t) << '\n';
    return 0;
}
#endif