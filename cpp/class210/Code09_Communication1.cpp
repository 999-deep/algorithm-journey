// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code09_Communication1
// 题目：通信（洛谷 P5331）
// 题意：k 个哨站从左到右编号 1..k，第 i 个频段 arr[i]；每个哨站必须二选一：
//       方式1 直连控制中心，花费 w；方式2 连到左侧某个哨站 j（j < i），花费 |arr[i]-arr[j]|。
//       控制中心可被多个哨站直连，但每个哨站最多接受一个右侧哨站的直连。求最小总花费。
// 题目链接：https://www.luogu.com.cn/problem/P5331
// 数据：1 <= k <= 1000 / 0 <= w、arr[i] <= 10^9
// 原文件  ：src/class210/Code09_Communication1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_Communication1.cpp -o Code09
// 说明    ：ACM 模式，原样提交即可。CDQ 分治 + 虚点优化建图，边数从 O(k^2) 降到 O(k log k)
//           注意：cdq() 递归深度 O(log k)，很浅，不用担爆栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code09_Communication1 {

    using ll = long long;

    static const int MAXN = 20001;
    static const int MAXM = 50001;
    static constexpr ll INF = 1LL << 60;

    inline static int k, n;

    inline static ll arr[MAXN];
    // 按频段排序的下标（CDQ 分治的载体）
    inline static int idx[MAXN];
    inline static int tmp[MAXN];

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

    static void merge(int l, int mid, int r) {
        // 只处理 左侧频段 <= 右侧频段 的连接
        ll preVal = 0;
        int preNode = ++n;
        ll curVal;
        int curNode;
        ll c;
        for (int p1 = l, p2 = mid + 1; p2 <= r; p2++) {
            // 左侧频段 <= 当前频段，左侧从左向右滑动，沿途生成虚点，优化建图
            while (p1 <= mid && arr[idx[p1]] <= arr[idx[p2]]) {
                curVal = arr[idx[p1]];
                curNode = ++n;
                c = curVal - preVal;
                addEdge(curNode, preNode, INF, c);
                addEdge(preNode, curNode, 0, -c);
                addEdge(curNode, idx[p1] + k, INF, 0);
                addEdge(idx[p1] + k, curNode, 0, 0);
                preVal = curVal;
                preNode = curNode;
                p1++;
            }
            // 左侧频段 <= 当前频段，真的存在这个部分，才去连边
            if (p1 > l) {
                c = arr[idx[p2]] - preVal;
                addEdge(idx[p2], preNode, INF, c);
                addEdge(preNode, idx[p2], 0, -c);
            }
        }
        // 只处理 左侧频段 > 右侧频段 的连接
        preVal = 0;
        preNode = ++n;
        for (int p1 = mid, p2 = r; p2 > mid; p2--) {
            // 左侧频段 > 当前频段，左侧从右向左滑动，沿途生成虚点，优化建图
            while (p1 >= l && arr[idx[p1]] > arr[idx[p2]]) {
                curVal = arr[idx[p1]];
                curNode = ++n;
                c = preVal - curVal;
                addEdge(curNode, preNode, INF, c);
                addEdge(preNode, curNode, 0, -c);
                addEdge(curNode, idx[p1] + k, INF, 0);
                addEdge(idx[p1] + k, curNode, 0, 0);
                preVal = curVal;
                preNode = curNode;
                p1--;
            }
            // 左侧频段 > 当前频段，真的存在这个部分，才去连边
            if (p1 < mid) {
                c = preVal - arr[idx[p2]];
                addEdge(idx[p2], preNode, INF, c);
                addEdge(preNode, idx[p2], 0, -c);
            }
        }
        // 归并
        int p1 = l, p2 = mid + 1, ti = 0;
        while (p1 <= mid && p2 <= r) {
            if (arr[idx[p1]] <= arr[idx[p2]]) {
                tmp[++ti] = idx[p1++];
            } else {
                tmp[++ti] = idx[p2++];
            }
        }
        while (p1 <= mid) {
            tmp[++ti] = idx[p1++];
        }
        while (p2 <= r) {
            tmp[++ti] = idx[p2++];
        }
        for (int i = l, j = 1; i <= r; i++, j++) {
            idx[i] = tmp[j];
        }
    }

    static void cdq(int l, int r) {
        if (l == r) {
            return;
        }
        int mid = (l + r) / 2;
        cdq(l, mid);
        cdq(mid + 1, r);
        merge(l, mid, r);
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code09_Communication1;
    int w;
    cin >> C::k >> w;
    C::n = C::k << 1;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    // 哨站 i 去连接的事件为 i，被连接的事件为 i + k
    for (int i = 1; i <= C::k; i++) {
        cin >> C::arr[i];
        C::idx[i] = i;
        // 最大流时，s 到 i 恰好流过 1 单位，表示哨站 i 恰好选择一个连接目标
        C::addEdge(s, i, 1, 0);
        C::addEdge(i, s, 0, 0);
        // 哨站 i 可以做出直接连控制中心的选择，费用为 w
        C::addEdge(i, t, 1, w);
        C::addEdge(t, i, 0, -w);
        // i + k 到 t 的容量为 1，表示最多有一个右侧哨站能直接连接到哨站 i
        C::addEdge(i + C::k, t, 1, 0);
        C::addEdge(t, i + C::k, 0, 0);
    }
    C::cdq(1, C::k);
    C::ssp(s, t);
    cout << C::mincost << '\n';
    return 0;
}