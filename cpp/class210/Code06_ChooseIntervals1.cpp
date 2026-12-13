// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code06_ChooseIntervals1
// 题目：最长 k 可重区间集（洛谷 P3358）
// 题意：给 a 个开区间 (l[i], r[i])，长度 r[i]-l[i]；选出若干区间，使数轴上任意一点
//       最多被 k 个选中区间覆盖（端点相接不算重叠），求所选区间长度之和最大值。
// 题目链接：https://www.luogu.com.cn/problem/P3358
// 数据：1 <= a <= 500 / 1 <= k <= 3 / 1 <= l[i] < r[i] <= 10^5
// 原文件  ：src/class210/Code06_ChooseIntervals1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_ChooseIntervals1.cpp -o Code06
// 说明    ：ACM 模式，原样提交即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code06_ChooseIntervals1 {

    static const int MAXN = 2001;
    static const int MAXM = 2001;
    static const int INF = 1000000001;

    inline static int n;

    inline static int l[MAXN];
    inline static int r[MAXN];
    // 端点离散化：2*a 个端点排序去重后编号 1..cntv
    inline static int sortv[MAXN << 1];
    inline static int cntv;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cost[MAXM << 1];
    inline static int cntg;

    inline static int flow[MAXN];
    inline static int pre[MAXN];

    inline static queue<int> que;
    inline static int h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    using Node = pair<int, int>;
    inline static priority_queue<Node, vector<Node>, greater<Node>> heap;
    inline static int dist[MAXN];
    inline static bool vis[MAXN];

    inline static int maxflow, mincost;

    static void addEdge(int u, int v, int w, int c) {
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
                int v = to[e], w = weight[e], c = cost[e];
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
            int d = cur.first;
            int u = cur.second;
            if (vis[u]) {
                continue;
            }
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e], w = weight[e];
                int c = cost[e] + h[u] - h[v];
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

    // java: Arrays.sort(sortv, 1, cntv + 1)，只排下标 1..cntv 这一段
    static void build(int intervals) {
        for (int i = 1; i <= intervals; i++) {
            sortv[++cntv] = l[i];
            sortv[++cntv] = r[i];
        }
        sort(sortv + 1, sortv + cntv + 1);
        int siz = 1;
        for (int i = 2; i <= cntv; i++) {
            if (sortv[siz] != sortv[i]) {
                sortv[++siz] = sortv[i];
            }
        }
        cntv = siz;
    }

    // 离散化后二分找原始端点值对应的编号（下标从 1 开始，所以下面用 1..cntv）
    static int kth(int num) {
        int lo = 1, hi = cntv, mid;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (sortv[mid] == num) {
                return mid;
            } else if (sortv[mid] < num) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return -1;
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_ChooseIntervals1;
    int a, k;
    cin >> a >> k;
    for (int i = 1; i <= a; i++) {
        cin >> C::l[i] >> C::r[i];
    }
    C::build(a);
    C::n = C::cntv;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    // 最大流恰好为 k，每单位流对应一组互不重叠的区间
    C::addEdge(s, 1, k, 0);
    C::addEdge(1, s, 0, 0);
    C::addEdge(C::cntv, t, k, 0);
    C::addEdge(t, C::cntv, 0, 0);
    // 如果不选以当前端点为左端点的区间，就走到下一个端点，费用为 0
    for (int i = 1; i < C::cntv; i++) {
        C::addEdge(i, i + 1, k, 0);
        C::addEdge(i + 1, i, 0, 0);
    }
    // 从每个区间的左端点向右端点连边，每个区间只能使用 1 次
    // 费用为区间长度的相反数，求解长度累加和的最大值
    for (int i = 1, u, v, c; i <= a; i++) {
        u = C::kth(C::l[i]);
        v = C::kth(C::r[i]);
        c = C::r[i] - C::l[i];
        C::addEdge(u, v, 1, -c);
        C::addEdge(v, u, 0, c);
    }
    C::ssp(s, t);
    cout << -C::mincost << '\n';
    return 0;
}