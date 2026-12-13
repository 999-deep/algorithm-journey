// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code06_DreamTeam1 · 费用流应用：梦之队（费用取反求最大费用，Java 直译）
// 题目：洛谷 AT_abc247_g / AtCoder ABC247 G "Dream Team"
//   共 k 个人，第 i 个人属于大学 a[i]、擅长领域 b[i]、实力 c[i]。
//   选出一些人组队，要求任意两人的大学不同、擅长领域也不同。
//   设最多能选 q 人，先打印 q，再对每个 i = 1..q 打印"恰好选 i 人"时的最大总实力。
// 题目链接：https://www.luogu.com.cn/problem/AT_abc247_g
// 题目链接：https://atcoder.jp/contests/abc247/tasks/abc247_g
// 原文件  ：src/class209/Code06_DreamTeam1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_DreamTeam1.cpp -o Code06_DreamTeam1
// 说明    ：大学做左部（S → 大学，容量 1），领域做右部（领域 → T，容量 1），
//           每对人连一条容量 1、费用 -c 的边；每增广一次流量加 1，
//           这一次的答案就是 -mincost，所以每轮都记进 ans[maxflow]。
//           费用绝对值能到 3e4 * 1e9，全程用 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 保留原 Java 类名
struct Code06_DreamTeam1 {

    static constexpr int MAXN = 401;

    static constexpr int MAXM = 40001;

    static constexpr int OFFSET = 150;

    static constexpr ll INF = 1LL << 60;

    inline static int n;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static ll weight[MAXM << 1];
    inline static ll cost[MAXM << 1];
    inline static int cntg;

    inline static ll flow[MAXN];
    inline static int pre[MAXN];

    inline static queue<int> que;
    inline static ll h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    // 原 java 是 long[]{dist, u}，堆元素用 ll 的距离
    struct HeapNode {
        ll dist;
        int u;

        bool operator<(const HeapNode &other) const {
            return dist > other.dist;
        }
    };

    inline static priority_queue<HeapNode> heap;
    inline static ll dist[MAXN];
    inline static bool vis[MAXN];

    inline static ll maxflow, mincost;
    inline static ll ans[MAXN];

    static void addEdge(int u, int v, ll w, ll c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        cost[cntg] = c;
        head[u] = cntg;
    }

    static bool spfa(int s) {
        for (int i = 1; i <= n; i++) {
            h[i] = INF;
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
                ll c = cost[e];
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
            dist[i] = INF;
            flow[i] = -1;
            vis[i] = false;
        }
        flow[s] = INF;
        dist[s] = 0;
        heap = priority_queue<HeapNode>();
        heap.push({0, s});
        while (!heap.empty()) {
            HeapNode cur = heap.top();
            heap.pop();
            ll d = cur.dist;
            int u = cur.u;
            if (!vis[u]) {
                vis[u] = true;
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    ll w = weight[e];
                    ll c = cost[e] + h[u] - h[v];
                    if (w > 0 && !vis[v] && dist[v] > d + c) {
                        dist[v] = dist[u] + c;
                        flow[v] = min(w, flow[u]);
                        pre[v] = e;
                        heap.push({dist[v], v});
                    }
                }
            }
        }
    }

    static bool ssp(int s, int t) {
        bool negCycle = spfa(s);
        if (negCycle) {
            return true;
        }
        maxflow = mincost = 0;
        dijkstra(s);
        while (flow[t] != -1) {
            maxflow += flow[t];
            for (int u = t; u != s; u = to[pre[u] ^ 1]) {
                weight[pre[u]] -= flow[t];
                weight[pre[u] ^ 1] += flow[t];
                mincost += flow[t] * cost[pre[u]];
            }
            // 每次增广，流量稳定加 1，记录对应的最大总实力
            ans[(int) maxflow] = -mincost;
            for (int i = 1; i <= n; i++) {
                if (dist[i] != INF) {
                    h[i] += dist[i];
                }
            }
            dijkstra(s);
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_DreamTeam1;
    // 大学 1..OFFSET 是左部，领域 1..OFFSET 映射成 OFFSET+1..2*OFFSET 是右部
    C::n = C::OFFSET << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    for (int i = 1; i <= C::OFFSET; i++) {
        C::addEdge(s, i, 1, 0);
        C::addEdge(i, s, 0, 0);
        C::addEdge(i + C::OFFSET, t, 1, 0);
        C::addEdge(t, i + C::OFFSET, 0, 0);
    }
    int k;
    cin >> k;
    for (int i = 1, u, v, c; i <= k; i++) {
        cin >> u >> v >> c;
        // 单位费用设置成相反数，转化成求解最大费用
        C::addEdge(u, v + C::OFFSET, 1, -c);
        C::addEdge(v + C::OFFSET, u, 0, c);
    }
    C::ssp(s, t);
    cout << C::maxflow << '\n';
    for (int i = 1; i <= C::maxflow; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif