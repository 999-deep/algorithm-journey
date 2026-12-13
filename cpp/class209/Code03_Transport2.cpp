// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code03_Transport2 · 费用流应用：运输问题（原文件里的 C++ 版）
// 题目：洛谷 P4015 运输问题
//   有 a 个仓库（给定库存量）、b 个商店（给定需求量），库存总和 = 需求总和；
//   c[i][j] 是仓库 i 向商店 j 运 1 单位货的费用。
//   求最小运输费用和最大运输费用。
// 题目链接：https://www.luogu.com.cn/problem/P4015
// 原文件  ：src/class209/Code03_Transport2.java
//           该文件整个是注释掉的 C++ 实现，本文件取消注释、补头文件，
//           逻辑与原 java 版 Code03_Transport1 完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Transport2.cpp -o Code03_Transport2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 301;
const int MAXM = 20001;
const int INF = 1000000001;
int n;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int weight[MAXM << 1];
int cost[MAXM << 1];
int cntg;

int flow[MAXN];
int pre[MAXN];

queue<int> que;
int h[MAXN];
int update[MAXN];
bool enter[MAXN];

struct HeapNode {
    int dist;
    int u;

    bool operator<(const HeapNode &other) const {
        return dist > other.dist;
    }
};

priority_queue<HeapNode> heap;
int dist[MAXN];
bool vis[MAXN];

int maxflow, mincost;

void addEdge(int u, int v, int w, int c) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    cost[cntg] = c;
    head[u] = cntg;
}

bool spfa(int s) {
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
            int w = weight[e];
            int c = cost[e];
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

void dijkstra(int s) {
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
        int d = cur.dist;
        int u = cur.u;
        if (!vis[u]) {
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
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
}

bool ssp(int s, int t) {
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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b;
    cin >> a >> b;
    n = a + b;
    int s = ++n;
    int t = ++n;
    cntg = 1;
    for (int i = 1, w; i <= a; i++) {
        cin >> w;
        addEdge(s, i, w, 0);
        addEdge(i, s, 0, 0);
    }
    for (int j = 1, w; j <= b; j++) {
        cin >> w;
        addEdge(a + j, t, w, 0);
        addEdge(t, a + j, 0, 0);
    }
    for (int i = 1, c; i <= a; i++) {
        for (int j = 1; j <= b; j++) {
            cin >> c;
            addEdge(i, a + j, INF, c);
            addEdge(a + j, i, 0, -c);
        }
    }
    ssp(s, t);
    int ans1 = mincost;
    for (int e = 2; e <= cntg; e += 2) {
        weight[e] += weight[e ^ 1];
        weight[e ^ 1] = 0;
        cost[e] = -cost[e];
        cost[e ^ 1] = -cost[e ^ 1];
    }
    ssp(s, t);
    int ans2 = -mincost;
    cout << ans1 << '\n';
    cout << ans2 << '\n';
    return 0;
}
#endif