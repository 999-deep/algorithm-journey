// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）
// Code04_HLPP1 · HLPP（Highest Label Preflow Push，最高标号预流推进）
// 题目：网络最大流（加强版）· 洛谷 P4722
//   n 个点、m 条有向边，给定源点 s、汇点 t 和每条边的容量，求最大流。
//   1 <= n <= 1200，1 <= m <= 120000，容量非负整数。
// 题目链接：https://www.luogu.com.cn/problem/P4722
// 原文件  ：src/class208/Code04_HLPP1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_HLPP1.cpp -o Code04_HLPP
// 说明    ：ACM 模式。全程迭代，没有 dfs 递归。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_HLPP1 {

    static constexpr int MAXN = 1201;

    static constexpr int MAXM = 120001;

    inline static int n, m;

    inline static int head[MAXN];

    inline static int nxt[MAXM << 1];

    inline static int to[MAXM << 1];

    inline static int limit[MAXM << 1];

    inline static int cntg;

    // excess[u]：u 的盈余 = 流入 - 流出，> 0 且不是 s/t 就是活跃节点
    inline static long long excess[MAXN];

    // dis[u]：u 到汇点的距离标号；源点固定 n，到不了汇点的点记 n + 1
    inline static int dis[MAXN];

    inline static int que[MAXN];

    inline static int cur[MAXN];

    // gap[i]：标号恰好为 i 的点数；标号最大到 n + 1，所以开两倍
    inline static int gap[MAXN << 1];

    // 桶：bucket[i] 是标号为 i 的活跃节点链表头，nextActive 串链表
    inline static int bucket[MAXN << 1];

    inline static int nextActive[MAXN];

    inline static int highest;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    static void addActive(int u) {
        highest = max(highest, dis[u]);
        nextActive[u] = bucket[dis[u]];
        bucket[dis[u]] = u;
    }

    static void pushFlow(int u, int v, int e, long long k) {
        excess[u] -= k;
        excess[v] += k;
        limit[e] -= (int) k;
        limit[e ^ 1] += (int) k;
    }

    // 只做一次，从汇点反向 bfs 求初始标号
    static void bfs(int t) {
        for (int i = 1; i <= n; i++) {
            dis[i] = n + 1;
            cur[i] = head[i];
        }
        dis[t] = 0;
        int l = 1, r = 0;
        que[++r] = t;
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (dis[v] == n + 1 && limit[e ^ 1] > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
    }

    // 重标号：要么触发 gap 优化，要么把 u 抬到「可用邻居最小标号 + 1」
    static void relabel(int u) {
        int h = dis[u];
        if (gap[h] == 1) {
            // 出现计数从1到0，必是向汇点推流的阶段
            // 触发gap优化，标号在[h, n-1]的所有点，改标号为n+1
            // 这些点一定包含u，但是一定不包含源点和汇点
            for (int i = 1; i <= n; i++) {
                if (dis[i] >= h && dis[i] < n) {
                    gap[dis[i]]--;
                    dis[i] = n + 1;
                    gap[dis[i]]++;
                    cur[i] = head[i];
                }
            }
        } else {
            // 没有出现旧标号层的计数从1变为0，那么提升u的标号即可
            // 新标号 = 可用邻居的最小标号 + 1
            int lowest = (n << 1) - 1;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (u != v && limit[e] > 0) {
                    lowest = min(lowest, dis[v]);
                }
            }
            gap[h]--;
            dis[u] = lowest + 1;
            gap[dis[u]]++;
            cur[u] = head[u];
        }
    }

    // 处理一个活跃节点，直到它的盈余归零
    static void discharge(int s, int t) {
        int u = bucket[highest];
        bucket[highest] = nextActive[u];
        int e = cur[u];
        while (excess[u] > 0) {
            cur[u] = e;
            if (e > 0) {
                // 有边可用继续尝试
                int v = to[e];
                int lim = limit[e];
                if (dis[u] == dis[v] + 1 && lim > 0) {
                    // v 本来不活跃，推过去之后就有盈余了，入桶
                    if (v != s && v != t && excess[v] == 0) {
                        addActive(v);
                    }
                    pushFlow(u, v, e, min(excess[u], (long long) lim));
                }
                e = nxt[e];
            } else {
                // 无边可用提高标号
                relabel(u);
                e = cur[u];
            }
        }
    }

    static long long maxflow(int s, int t) {
        bfs(t);
        // 汇点反向 bfs 都到不了源点，说明 s、t 不连通
        if (dis[s] == n + 1) {
            return 0;
        }
        // 源点高度固定为 n，比所有中间点都高
        dis[s] = n;
        for (int i = 1; i <= n; i++) {
            gap[dis[i]]++;
        }
        // 预流：源点的出边全部饱和推流
        for (int e = head[s]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dis[v] < n) {
                pushFlow(s, v, e, limit[e]);
            }
        }
        for (int i = 0; i <= (n << 1); i++) {
            bucket[i] = 0;
        }
        highest = -1;
        for (int i = 1; i <= n; i++) {
            if (i != s && i != t && excess[i] > 0) {
                addActive(i);
            }
        }
        while (highest >= 0) {
            if (bucket[highest] == 0) {
                highest--;
            } else {
                discharge(s, t);
            }
        }
        return excess[t];
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using HLPP = Code04_HLPP1;
    int s, t;
    cin >> HLPP::n >> HLPP::m >> s >> t;
    HLPP::cntg = 1;
    for (int i = 1, u, v, w; i <= HLPP::m; i++) {
        cin >> u >> v >> w;
        HLPP::addEdge(u, v, w);
        HLPP::addEdge(v, u, 0);
    }
    cout << HLPP::maxflow(s, t) << '\n';
    return 0;
}
#endif