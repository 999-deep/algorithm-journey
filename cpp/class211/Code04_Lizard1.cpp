// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code04_Lizard1
// 题目：蜥蜴 · 洛谷 P2472 / SCOI2007
//   r×c 地图，数字为石柱高度（0 表示没石柱）；蜥蜴每次跳到平面距离 <= d 的石柱，
//   起跳石柱高度减 1；能一步跳出地图即逃走。求最少几只逃不掉。
// 题目链接：https://www.luogu.com.cn/problem/P2472
// 原文件  ：src/class211/Code04_Lizard1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Lizard1.cpp -o Code04
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 蜥蜴
// 1 <= r、c <= 20   1 <= d <= 4   1 <= 石柱初始高度 <= 3

struct Code04_Lizard1 {

    static const int MAXG = 21;
    static const int MAXN = 1001;
    static const int MAXM = 20001;
    static const int INF = 1 << 30;
    inline static int n;

    inline static int height[MAXG][MAXG];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int limit[MAXM << 1];
    inline static int cntg;

    inline static int dis[MAXN];
    inline static int que[MAXN];
    inline static int cur[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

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

    static int dfs(int u, int rest, int t) {
        if (u == t) {
            return rest;
        }
        int flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            int lim = limit[e];
            if (dis[u] + 1 == dis[v] && lim > 0) {
                int k = dfs(v, min(rest, lim), t);
                flow += k;
                rest -= k;
                limit[e] -= k;
                limit[e ^ 1] += k;
            }
        }
        return flow;
    }

    static int maxflow(int s, int t) {
        int flow = 0;
        bfs(s);
        while (dis[t] != n) {
            flow += dfs(s, INF, t);
            bfs(s);
        }
        return flow;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Lizard1;
    int r, c, d;
    if (!(cin >> r >> c >> d)) {
        return 0;
    }
    // 格子 (i, j)，入点 = (i - 1) * c + j，出点 = k + 入点
    int k = r * c;
    C::n = k << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    // 第一张图给出石柱高度
    char cha;
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            int u = (i - 1) * c + j;
            cin >> cha;
            C::height[i][j] = cha - '0';
            if (C::height[i][j] > 0) {
                // 拆点边的容量等于石柱的初始高度，表示最多能从这根石柱起跳几次
                C::addEdge(u, k + u, C::height[i][j]);
                C::addEdge(k + u, u, 0);
                // 如果跳一步就能逃走，就连向汇点，边的容量给 INF
                if (i <= d || i + d > r || j <= d || j + d > c) {
                    C::addEdge(k + u, t, C::INF);
                    C::addEdge(t, k + u, 0);
                }
            }
        }
    }
    int total = 0;
    // 第二张图给出蜥蜴位置
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            int u = (i - 1) * c + j;
            cin >> cha;
            if (cha == 'L') {
                total++;
                C::addEdge(s, u, 1);
                C::addEdge(u, s, 0);
            }
        }
    }
    // 每个格子作为起点，枚举所有可能的落点
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            int u = (i - 1) * c + j;
            if (C::height[i][j] > 0) {
                for (int x = 1; x <= r; x++) {
                    for (int y = 1; y <= c; y++) {
                        int v = (x - 1) * c + y;
                        int dist = (x - i) * (x - i) + (y - j) * (y - j);
                        // 不能起跳后落回原地，去往的格子有石柱，距离在 d 以内
                        if (u != v && C::height[x][y] > 0 && dist <= d * d) {
                            C::addEdge(k + u, v, C::INF);
                            C::addEdge(v, k + u, 0);
                        }
                    }
                }
            }
        }
    }
    cout << total - C::maxflow(s, t) << '\n';
    return 0;
}
#endif