// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code01_SSP_SPFA_1 · 费用流简单模版：SSP + SPFA（单路增广）
// 题目：洛谷 P3381 【模板】最小费用最大流
//   共 n 个点、m 条有向边，给定源点 s、汇点 t；每条边给 u v w c，
//   w 是容量、c 是单位费用（每通过 1 单位流量花 c）。
//   求从 s 到 t 的最大流，并在流量最大的前提下使总费用最小。
//   输出 "最大流 最小费用"；若初始残量网络里存在 s 可达的负费用环，输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P3381
// 原文件  ：src/class209/Code01_SSP_SPFA_1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SSP_SPFA_1.cpp -o Code01_SSP_SPFA_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main 即可（原 java 注释也这么写）。
//           每一轮都用 SPFA 求"当前残量网络里单位费用最短路"当增广路，
//           所以复杂度是 O(F * n * m)，F 是最大流数值。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SSP_SPFA_1 {

    static constexpr int MAXN = 5001;

    static constexpr int MAXM = 50001;

    static constexpr int INF = 1000000001;

    inline static int n, m;

    // weight 代表剩余容量、cost 代表单位费用
    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cost[MAXM << 1];
    inline static int cntg;

    // ssp 算法，单路增广，所需的瓶颈流量和前驱边
    inline static int flow[MAXN];
    inline static int pre[MAXN];

    // ssp 算法，计算费用最小的增广路，spfa 算法
    inline static queue<int> que;
    inline static int dist[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    inline static int maxflow, mincost;

    // 建边：正向边和反向边成对出现，下标 i 与 i ^ 1 互为反向边
    static void addEdge(int u, int v, int w, int c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        cost[cntg] = c;
        head[u] = cntg;
    }

    // 返回是否发现从 s 可达的负费用环
    static bool spfa(int s) {
        for (int i = 1; i <= n; i++) {
            dist[i] = INF;
            update[i] = 0;
            enter[i] = false;
            flow[i] = -1;
        }
        dist[s] = 0;
        update[s] = 1;
        enter[s] = true;
        flow[s] = INF;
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
                // 只走还有剩余容量的边
                if (w > 0 && dist[v] > dist[u] + c) {
                    dist[v] = dist[u] + c;
                    // 瓶颈流量沿着前驱链取 min
                    flow[v] = min(w, flow[u]);
                    pre[v] = e;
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

    // 返回是否发现从 s 可达的负费用环
    // 如果初始时没有负费用环，那么后续每次增广都没有，课上解释了
    static bool ssp(int s, int t) {
        bool negCycle = spfa(s);
        if (negCycle) {
            return true;
        }
        maxflow = mincost = 0;
        while (flow[t] != -1) {
            maxflow += flow[t];
            // 沿着 pre 链回退到 s，正边减流量、反边加流量、累加费用
            for (int u = t; u != s; u = to[pre[u] ^ 1]) {
                weight[pre[u]] -= flow[t];
                weight[pre[u] ^ 1] += flow[t];
                mincost += flow[t] * cost[pre[u]];
            }
            spfa(s);
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 FastReader（1 << 16 的 buffer）自己读，C++ 这边关同步的 cin 已足够快
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_SSP_SPFA_1;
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