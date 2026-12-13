// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）
// Code01_EdmondsKarp1 · Edmonds-Karp（EK）算法
// 题目：网络最大流 · 洛谷 P3376
//   n 个点、m 条有向边，给定源点 s、汇点 t 和每条边的容量，
//   求 s 到 t 的最大流。1 <= n <= 200，1 <= m <= 5000，容量非负整数。
// 题目链接：https://www.luogu.com.cn/problem/P3376
// 原文件  ：src/class208/Code01_EdmondsKarp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_EdmondsKarp1.cpp -o Code01_EK
// 说明    ：ACM 模式，直接提交整个文件（C++ 不需要改类名）。
//           递归深度：无 dfs，BFS 迭代。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_EdmondsKarp1 {

    static constexpr int MAXN = 201;

    static constexpr int MAXM = 5001;

    // 1LL << 60，够大又不会加出溢出
    static constexpr long long INF = 1LL << 60;

    inline static int n, m;

    // 链式前向星：i 号边的反向边是 i ^ 1，所以 cntg 从 1 开始，
    // 2/3 一组、4/5 一组……0 号位置留空当哨兵
    inline static int head[MAXN];

    inline static int nxt[MAXM << 1];

    inline static int to[MAXM << 1];

    inline static int limit[MAXM << 1];

    inline static int cntg;

    // 源点到每个点的「这条增广路上能推的流量」，-1 表示还没访问
    inline static long long flow[MAXN];

    // pre[v] = 把 v 搜进来的那条边的编号，回溯增广路用
    inline static int pre[MAXN];

    inline static int que[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    // 一次 BFS 找一条边数最少的增广路，顺带把路径上最小剩余容量算好
    static void bfs(int s, int t) {
        // 原 java: Arrays.fill(flow, 1, n + 1, -1)，只清 1..n
        fill(flow + 1, flow + n + 1, -1LL);
        flow[s] = INF;
        int l = 1, r = 0;
        que[++r] = s;
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int lim = limit[e];
                if (lim > 0 && flow[v] == -1) {
                    flow[v] = min(flow[u], (long long) lim);
                    pre[v] = e;
                    // 找到汇点就能停了，EK 只增广一条路
                    if (v == t) {
                        return;
                    }
                    que[++r] = v;
                }
            }
        }
    }

    static long long maxflow(int s, int t) {
        long long ans = 0;
        bfs(s, t);
        while (flow[t] != -1) {
            ans += flow[t];
            // 沿着 pre 从 t 走回 s：u 跳到「pre[u] 的反向边的终点」，
            // 也就是 pre[u] 这条边的起点
            for (int u = t; u != s; u = to[pre[u] ^ 1]) {
                limit[pre[u]] -= (int) flow[t];
                limit[pre[u] ^ 1] += (int) flow[t];
            }
            bfs(s, t);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using EK = Code01_EdmondsKarp1;
    int s, t;
    cin >> EK::n >> EK::m >> s >> t;
    EK::cntg = 1;
    for (int i = 1, u, v, w; i <= EK::m; i++) {
        cin >> u >> v >> w;
        EK::addEdge(u, v, w);
        EK::addEdge(v, u, 0);
    }
    cout << EK::maxflow(s, t) << '\n';
    return 0;
}
#endif