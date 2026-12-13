// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code03_Dining1
// 题目：晚餐（Dining） · 洛谷 P2891 / USACO07OPEN
//   k 头奶牛、f 种食物、d 种饮料，每种食物/饮料只有一份；
//   一头奶牛同时拿到喜欢的食物和饮料才算满足，求最多满足几头。
// 题目链接：https://www.luogu.com.cn/problem/P2891
// 原文件  ：src/class211/Code03_Dining1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Dining1.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 晚餐
// 1 <= k、f、d <= 100

struct Code03_Dining1 {

    static const int MAXN = 501;
    static const int MAXM = 30001;
    static const int INF = 1 << 30;
    inline static int n;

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
    using C = Code03_Dining1;
    int k, f, d;
    if (!(cin >> k >> f >> d)) {
        return 0;
    }
    // 奶牛 i 的入点编号为 i，出点编号为 k + i
    // 食物 i 的节点编号为 food + i，饮料 i 的节点编号为 drink + i
    int food = k << 1;
    int drink = food + f;
    C::n = k + k + f + d;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    // 每种食物只有一份
    for (int i = 1; i <= f; i++) {
        C::addEdge(s, food + i, 1);
        C::addEdge(food + i, s, 0);
    }
    // 每种饮料只有一份
    for (int i = 1; i <= d; i++) {
        C::addEdge(drink + i, t, 1);
        C::addEdge(t, drink + i, 0);
    }
    for (int i = 1, fsiz, dsiz, u, v; i <= k; i++) {
        // 读入喜欢食物的数量和喜欢饮料的数量
        cin >> fsiz >> dsiz;
        // 每头奶牛最多被满足一次，所以入点到出点的容量为 1
        C::addEdge(i, k + i, 1);
        C::addEdge(k + i, i, 0);
        // 喜欢的食物连向奶牛的入点
        for (int j = 1; j <= fsiz; j++) {
            cin >> u;
            C::addEdge(food + u, i, 1);
            C::addEdge(i, food + u, 0);
        }
        // 奶牛的出点连向喜欢的饮料
        for (int j = 1; j <= dsiz; j++) {
            cin >> v;
            C::addEdge(k + i, drink + v, 1);
            C::addEdge(drink + v, k + i, 0);
        }
    }
    cout << C::maxflow(s, t) << '\n';
    return 0;
}
#endif