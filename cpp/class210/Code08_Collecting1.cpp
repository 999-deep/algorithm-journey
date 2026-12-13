// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code08_Collecting1
// 题目：收集（洛谷 AT_abc214_h · AtCoder ABC214 H）
// 题意：n 个点 m 条有向边（无自环无重边），第 i 点有 arr[i] 件物品；k 个人依次从 1 号点
//       出发沿有向边前进、可随时停下；点位可反复访问，第一个访问的人拿走全部物品。
//       求 k 个人最多收集多少件物品。
// 题目链接：https://atcoder.jp/contests/abc214/tasks/abc214_h
// 数据：1 <= n、m <= 2 * 10^5 / 1 <= k <= 10 / 1 <= arr[i] <= 10^9
// 原文件  ：src/class210/Code08_Collecting1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Collecting1.cpp -o Code08
// 说明    ：ACM 模式，原样提交即可。
//           注意：tarjan() 是递归实现，最坏是一条长链，递归深度可达 n = 2 * 10^5。
//           java 版同样递归，这里保留递归不改成迭代（改迭代要手写栈，逻辑易错）。
//           在 linux 上提交没问题；本地 Windows 跑大链数据可能爆栈，属正常现象。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code08_Collecting1 {

    using ll = long long;

    static const int MAXN = 500001;
    static const int MAXM = 1000001;
    static constexpr ll INF = 1LL << 60;

    inline static int n, m, k;

    inline static int arr[MAXN];
    inline static int a[MAXN];
    inline static int b[MAXN];

    // tarjan 算法求解强连通分量和缩点
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;
    inline static int belong[MAXN];
    // 强连通分量的点权和
    inline static ll sum[MAXN];
    inline static int sccCnt;

    // 原图和费用流图，使用同一套链式前向星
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

    using Node = pair<ll, int>;
    inline static priority_queue<Node, vector<Node>, greater<Node>> heap;
    inline static ll dist[MAXN];
    inline static bool vis[MAXN];

    inline static ll maxflow, mincost;

    // 建 tarjan 用的原图：只有 to/nxt，没有容量费用
    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void addEdge(int u, int v, ll w, ll c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        cost[cntg] = c;
        head[u] = cntg;
    }

    // 递归 tarjan，最坏递归深度 O(n)
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                sum[sccCnt] += arr[pop];
            } while (pop != u);
        }
    }

    static void condense(int s, int t) {
        // 原图清空，复用链式前向星，建立费用流的图
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
        }
        cntg = 1;
        addEdge(s, belong[1], k, 0);
        addEdge(belong[1], s, 0, 0);
        for (int i = 1, out = i + sccCnt; i <= sccCnt; i++, out++) {
            // 第一个经过的人，拿走所有物品，收益为 sum[i]
            addEdge(i, out, 1, -sum[i]);
            addEdge(out, i, 0, sum[i]);
            // 后续的人也可以经过，但是收益为 0
            addEdge(i, out, k - 1, 0);
            addEdge(out, i, 0, 0);
            // 每个人都可以在当前分量，选择结束行程
            addEdge(out, t, k, 0);
            addEdge(t, out, 0, 0);
        }
        for (int i = 1; i <= m; i++) {
            int u = belong[a[i]];
            int v = belong[b[i]];
            if (u != v) {
                // 从分量 u 的出点走到分量 v 的入点，费用为 0
                addEdge(u + sccCnt, v, k, 0);
                addEdge(v, u + sccCnt, 0, 0);
            }
        }
    }

    // 缩点之后转成 DAG，利用拓扑序求最短距离作为初始势能，替代 spfa
    static void init(int s) {
        for (int i = 1; i <= n; i++) {
            h[i] = INF;
        }
        h[s] = h[belong[1]] = 0;
        // 分量编号从大到小，对应拓扑序从前到后，讲解 190 讲了
        for (int i = sccCnt, out = i + sccCnt; i >= 1; i--, out--) {
            if (h[i] != INF) {
                // 建图时费用已经转化，从入点到出点，收集物品的那条边，费用为 -sum[i]
                h[out] = h[i] - sum[i];
                for (int e = head[out]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    if (weight[e] > 0) {
                        h[v] = min(h[v], h[out]);
                    }
                }
            }
        }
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

    // 初始时只看剩余容量大于 0 的边，整张图是 DAG，可以利用拓扑序求出初始势能
    // 不要使用 spfa，因为本题的数据量大，spfa 会超时
    static bool ssp(int s, int t) {
        maxflow = mincost = 0;
        init(s);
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
    using C = Code08_Collecting1;
    cin >> C::n >> C::m >> C::k;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    C::n = C::sccCnt << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::condense(s, t);
    C::ssp(s, t);
    cout << -C::mincost << '\n';
    return 0;
}