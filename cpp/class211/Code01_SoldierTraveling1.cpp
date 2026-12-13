// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code01_SoldierTraveling1
// 题目：士兵旅行（Soldier and Traveling） · Codeforces 546E
//   每名士兵最多移动一次，求一种移动方案，使移动后每个城市恰好有 b[i] 人。
// 题目链接：https://codeforces.com/problemset/problem/546/E
// 原文件  ：src/class211/Code01_SoldierTraveling1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SoldierTraveling1.cpp -o Code01
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 士兵旅行
// 一共 k 个城市，m 条双向道路，没有自环和重边，给定城市 i 初始士兵数 a[i]
// 每名士兵可以留在原城市，也可以沿一条道路走到相邻城市，最多移动一次
// 希望移动结束后，每个城市 i 都恰好有 b[i] 个士兵，如果无解打印 "NO"
// 如果有解打印 "YES"，然后打印 k * k 的矩阵 ans，代表任意一个合法方案
// 1 <= k <= 100   0 <= m <= 200   0 <= a[i]、b[i] <= 100

struct Code01_SoldierTraveling1 {

    static const int MAXN = 501;
    static const int MAXM = 1001;
    static const int INF = 1 << 30;
    inline static int n;

    inline static int arr[MAXN];
    inline static int ans[MAXN][MAXN];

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

    static void getAns(int k) {
        for (int source = 1; source <= k; source++) {
            for (int e = head[source]; e > 0; e = nxt[e]) {
                int v = to[e];
                int target = v - k;
                if (target >= 1 && target <= k) {
                    // 如果条件成立，说明 v 是城市 target 移动后的状态节点
                    // 反向边的剩余容量等于正向边的实际流量，即移动人数
                    ans[source][target] = limit[e ^ 1];
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_SoldierTraveling1;
    int k, m;
    if (!(cin >> k >> m)) {
        return 0;
    }
    // 城市 i 移动前的状态节点为 i，移动后的状态节点为 i + k
    C::n = k << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    int suma = 0;
    for (int i = 1; i <= k; i++) {
        cin >> C::arr[i];
        suma += C::arr[i];
        // 源点连向移动前，代表初始人数
        C::addEdge(s, i, C::arr[i]);
        C::addEdge(i, s, 0);
        // 移动前连向移动后，代表士兵不移动
        C::addEdge(i, i + k, C::arr[i]);
        C::addEdge(i + k, i, 0);
    }
    int sumb = 0;
    for (int i = 1, b; i <= k; i++) {
        cin >> b;
        sumb += b;
        // 移动后连向汇点，代表最终目标
        C::addEdge(i + k, t, b);
        C::addEdge(t, i + k, 0);
    }
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        // 城市 u 移动前连向城市 v 移动后，代表士兵从 u 到 v 移动
        C::addEdge(u, v + k, C::arr[u]);
        C::addEdge(v + k, u, 0);
        // 城市 v 移动前连向城市 u 移动后，代表士兵从 v 到 u 移动
        C::addEdge(v, u + k, C::arr[v]);
        C::addEdge(u + k, v, 0);
    }
    // 源点到汇点每通过 1 的流量，代表某个城市的最终状态，成功获得了一个士兵
    if (suma != sumb || C::maxflow(s, t) != suma) {
        cout << "NO" << '\n';
    } else {
        C::getAns(k);
        cout << "YES" << '\n';
        for (int i = 1; i <= k; i++) {
            for (int j = 1; j <= k; j++) {
                cout << C::ans[i][j] << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}
#endif
