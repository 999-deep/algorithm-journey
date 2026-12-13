// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code05_MorningRun2 · 费用流应用：晨跑（原文件里的 C++ 版）
// 题目：洛谷 P2153 [SCOI2007] 晨跑
//   n 个点、m 条有向边，源点 1、汇点 n；每条边给 u v c，容量都是 1，c 是费用。
//   除源汇外，每个点最多允许 1 单位流量通过。求最大流 + 最小费用。
// 题目链接：https://www.luogu.com.cn/problem/P2153
// 原文件  ：src/class209/Code05_MorningRun2.java
//           该文件整个是注释掉的 C++ 实现，本文件取消注释、补头文件，
//           逻辑与原 java 版 Code05_MorningRun1 完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MorningRun2.cpp -o Code05_MorningRun2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 401;
const int MAXM = 30001;
const int INF = 1000000001;
int n, m;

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
    cin >> n >> m;
    cntg = 1;
    addEdge(1, 1 + n, INF, 0);
    addEdge(1 + n, 1, 0, 0);
    addEdge(n, n + n, INF, 0);
    addEdge(n + n, n, 0, 0);
    for (int i = 2; i < n; i++) {
        addEdge(i, i + n, 1, 0);
        addEdge(i + n, i, 0, 0);
    }
    for (int i = 1, u, v, c; i <= m; i++) {
        cin >> u >> v >> c;
        addEdge(u + n, v, 1, c);
        addEdge(v, u + n, 0, -c);
    }
    n <<= 1;
    ssp(1, n);
    cout << maxflow << ' ' << mincost << '\n';
    return 0;
}
#endif