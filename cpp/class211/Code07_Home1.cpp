// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code07_Home1
// 题目：家园 · 洛谷 P2754 / CTSC1999
//   地球(0)、月球(-1)、p 个太空站(1~p)，m 艘飞船按环形航线每天前进一站；
//   k 个人初始都在地球，求全部送到月球的最短用时，无解输出 0。
// 题目链接：https://www.luogu.com.cn/problem/P2754
// 原文件  ：src/class211/Code07_Home1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Home1.cpp -o Code07
// 说明    ：ACM 模式，提交时把类名改成 Main。按时间分层建图，每天加一层并累加增量流。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 家园
// 1 <= p <= 13   1 <= m <= 20   1 <= k <= 50

struct Code07_Home1 {

    static const int MAXT = 31;
    static const int MAXN = 20001;
    static const int MAXM = 50001;
    static const int INF = 1 << 30;
    inline static int n;

    // 每艘飞船的数据
    inline static int cap[MAXT];
    inline static int siz[MAXT];
    inline static int route[MAXT][MAXT];

    // 并查集检查地球和月球是否连通
    inline static int fa[MAXT];
    // preNode[i] 表示站点 i 在上一时刻的状态节点编号
    inline static int preNode[MAXT];
    // curNode[i] 表示站点 i 在当前时刻的状态节点编号
    inline static int curNode[MAXT];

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

    static int find(int x) {
        if (x != fa[x]) {
            fa[x] = find(fa[x]);
        }
        return fa[x];
    }

    static bool check(int p, int m) {
        for (int i = 1; i <= p + 2; i++) {
            fa[i] = i;
        }
        for (int i = 1; i <= m; i++) {
            // 只关心载客上限 > 0 的航线
            if (cap[i] > 0) {
                for (int j = 2; j <= siz[i]; j++) {
                    fa[find(route[i][1])] = find(route[i][j]);
                }
            }
        }
        return find(p + 1) == find(p + 2);
    }

    static int compute(int p, int m, int k) {
        n = p + 2;
        cntg = 1;
        int s = ++n;
        int t = ++n;
        int earth = p + 1;
        int moon = p + 2;
        addEdge(s, earth, k);
        addEdge(earth, s, 0);
        addEdge(moon, t, k);
        addEdge(t, moon, 0);
        // 地球和月球，不需要建立不同状态，固定编号即可
        preNode[earth] = curNode[earth] = earth;
        preNode[moon] = curNode[moon] = moon;
        // 每个太空站，不同时刻需要建立不同状态，先分配初始状态
        for (int i = 1; i <= p; i++) {
            curNode[i] = i;
        }
        int flow = 0;
        int day = 0;
        while (flow != k) {
            day++;
            // 每过一天，当前状态变成之前状态
            for (int i = 1; i <= p; i++) {
                preNode[i] = curNode[i];
            }
            // 每个太空站获得新状态，在太空站等一天的人，从之前状态流入当前状态
            for (int i = 1; i <= p; i++) {
                curNode[i] = ++n;
                addEdge(preNode[i], curNode[i], INF);
                addEdge(curNode[i], preNode[i], 0);
            }
            // 枚举每艘飞船
            for (int i = 1; i <= m; i++) {
                // 第 day 天，站点 source，飞到，站点 target
                int source = route[i][(day - 1) % siz[i] + 1];
                int target = route[i][day % siz[i] + 1];
                // 之前时刻的出发站，连向，当前时刻的到达站
                addEdge(preNode[source], curNode[target], cap[i]);
                addEdge(curNode[target], preNode[source], 0);
            }
            // 保留之前的残量网络，调用 maxflow 求新增的到达人数
            flow += maxflow(s, t);
        }
        return day;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Home1;
    int p, m, k;
    if (!(cin >> p >> m >> k)) {
        return 0;
    }
    for (int i = 1; i <= m; i++) {
        cin >> C::cap[i] >> C::siz[i];
        for (int j = 1; j <= C::siz[i]; j++) {
            cin >> C::route[i][j];
            // 地球站点编号 0，改为 p + 1
            if (C::route[i][j] == 0) {
                C::route[i][j] = p + 1;
            }
            // 月球站点编号 -1，改为 p + 2
            if (C::route[i][j] == -1) {
                C::route[i][j] = p + 2;
            }
        }
    }
    if (C::check(p, m)) {
        cout << C::compute(p, m, k) << '\n';
    } else {
        cout << 0 << '\n';
    }
    return 0;
}
#endif