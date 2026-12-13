// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解（FF、EK、Dinic、ISAP、HLPP）
// Code02_Dinic1 · Dinic 算法
// 题目：网络最大流 · 洛谷 P3376
//   n 个点、m 条有向边，给定源点 s、汇点 t 和每条边的容量，求最大流。
// 题目链接：https://www.luogu.com.cn/problem/P3376
// 原文件  ：src/class208/Code02_Dinic1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Dinic1.cpp -o Code02_Dinic
// 说明    ：ACM 模式。dfs 递归深度 = 分层图长度 <= n <= 200，不会爆栈，
//           按原代码保留递归，不改成迭代。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_Dinic1 {

    static constexpr int MAXN = 201;

    static constexpr int MAXM = 5001;

    static constexpr long long INF = 1LL << 60;

    inline static int n, m;

    inline static int head[MAXN];

    inline static int nxt[MAXM << 1];

    inline static int to[MAXM << 1];

    inline static int limit[MAXM << 1];

    inline static int cntg;

    // 分层图：s 到每个点的最少边数；到不了的点记 n
    inline static int dis[MAXN];

    inline static int que[MAXN];

    // 当前弧：cur[u] 记住 u 已经试到了哪条边，不再从头扫
    inline static int cur[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    // 只看剩余容量 > 0 的边，从 s 分层；顺带重置当前弧
    static void bfs(int s) {
        for (int i = 1; i <= n; i++) {
            dis[i] = n;
            cur[i] = head[i];
        }
        dis[s] = 0;
        int l = 1, r = 0;
        que[++r] = s;
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int lim = limit[e];
                if (dis[v] == n && lim > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
    }

    // 在当前分层图上沿「深度 +1」的边走，尽量多推；rest 是上层给的上限
    static long long dfs(int u, long long rest, int t) {
        if (u == t) {
            return rest;
        }
        long long flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            int lim = limit[e];
            if (dis[u] + 1 == dis[v] && lim > 0) {
                long long k = dfs(v, min(rest, (long long) lim), t);
                flow += k;
                rest -= k;
                limit[e] -= (int) k;
                limit[e ^ 1] += (int) k;
            }
        }
        return flow;
    }

    static long long maxflow(int s, int t) {
        long long ans = 0;
        bfs(s);
        // dis[t] == n 表示这一轮分层里 t 不可达，阻塞流已经取完
        while (dis[t] != n) {
            ans += dfs(s, INF, t);
            bfs(s);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using Dinic = Code02_Dinic1;
    int s, t;
    cin >> Dinic::n >> Dinic::m >> s >> t;
    Dinic::cntg = 1;
    for (int i = 1, u, v, w; i <= Dinic::m; i++) {
        cin >> u >> v >> w;
        Dinic::addEdge(u, v, w);
        Dinic::addEdge(v, u, 0);
    }
    cout << Dinic::maxflow(s, t) << '\n';
    return 0;
}
#endif