// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code05_NapkinPlan1
// 题目：餐巾计划（洛谷 P1251）
// 题意：连续营业 openDays 天，第 i 天需要 need[i] 条干净餐巾；每天可买新餐巾（buyCost）；
//       当天用完变脏，可以留到以后，也可以快洗（fastDays 天后可用，fastCost）或
//       慢洗（slowDays 天后可用，slowCost）；求满足需求的最小总花费。
// 题目链接：https://www.luogu.com.cn/problem/P1251
// 数据：1 <= openDays <= 2000 / 1 <= need[i] <= 10^7
//       1 <= buyCost、slowCost、fastCost <= 10^4 / slowCost < fastCost，fastDays < slowDays
// 原文件  ：src/class210/Code05_NapkinPlan1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NapkinPlan1.cpp -o Code05
// 说明    ：ACM 模式，原样提交即可。容量/费用都是 64 位，Java 的 long 在 C++ 用 long long
//           （MinGW 下 long 只有 32 位，1L << 60 会溢出）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code05_NapkinPlan1 {

    using ll = long long;

    static const int MAXN = 5001;
    static const int MAXM = 12001;
    // java: public static long INF = 1L << 60;
    static constexpr ll INF = 1LL << 60;

    inline static int n;

    inline static int need[MAXN];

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

    // 小根堆 {dist, 节点}
    using Node = pair<ll, int>;
    inline static priority_queue<Node, vector<Node>, greater<Node>> heap;
    inline static ll dist[MAXN];
    inline static bool vis[MAXN];

    inline static ll maxflow, mincost;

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
        heap = decltype(heap)();
        heap.push({0, s});
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            ll d = cur.first;
            int u = cur.second;
            if (vis[u]) {
                continue;
            }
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_NapkinPlan1;
    int openDays;
    cin >> openDays;
    for (int i = 1; i <= openDays; i++) {
        cin >> C::need[i];
    }
    int buyCost, fastDays, fastCost, slowDays, slowCost;
    cin >> buyCost >> fastDays >> fastCost >> slowDays >> slowCost;
    C::n = openDays << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    for (int i = 1; i <= openDays; i++) {
        // clean 和 dirty 是最重要的概念，表示 干净餐巾拿取点 和 脏餐巾处理点
        // clean 是第 i 天的干净餐巾拿取点，当天新买的和洗好的，都在这里供当天使用
        // dirty 是第 i 天的脏餐巾处理点，当天用脏的和以前留下的，都可以从这里送洗或继续留存
        int clean = i;
        int dirty = i + openDays;
        // 第 i 天餐巾的需求量，可以由购买来满足
        C::addEdge(s, clean, C::need[i], buyCost);
        C::addEdge(clean, s, 0, -buyCost);
        // 第 i 天用完后产生 need[i] 条脏餐巾
        C::addEdge(s, dirty, C::need[i], 0);
        C::addEdge(dirty, s, 0, 0);
        // 最大流时，这条边的流量恰好为 need[i]，表示第 i 天的餐巾需求全部得到满足
        C::addEdge(clean, t, C::need[i], 0);
        C::addEdge(t, clean, 0, 0);
        // 当天结束时，可以把之前留下的、任意数量的脏餐巾留到明天
        if (i < openDays) {
            C::addEdge(dirty, dirty + 1, C::INF, 0);
            C::addEdge(dirty + 1, dirty, 0, 0);
        }
        // 第 i 天可以之前留下的、任意数量的脏餐巾送去快洗
        int nextClean = i + fastDays;
        if (nextClean <= openDays) {
            C::addEdge(dirty, nextClean, C::INF, fastCost);
            C::addEdge(nextClean, dirty, 0, -fastCost);
        }
        // 第 i 天可以之前留下的、任意数量的脏餐巾送去慢洗
        nextClean = i + slowDays;
        if (nextClean <= openDays) {
            C::addEdge(dirty, nextClean, C::INF, slowCost);
            C::addEdge(nextClean, dirty, 0, -slowCost);
        }
    }
    C::ssp(s, t);
    cout << C::mincost << '\n';
    return 0;
}
