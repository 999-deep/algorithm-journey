// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code06_DreamTeam2 · 费用流应用：梦之队（原文件里的 C++ 版）
// 题目：洛谷 AT_abc247_g / AtCoder ABC247 G "Dream Team"
//   k 个人，每人有大学 a[i]、领域 b[i]、实力 c[i]；选出的人两两大学不同、领域不同。
//   打印最多能选几人 q，再打印恰好选 1..q 人时的最大总实力。
// 题目链接：https://www.luogu.com.cn/problem/AT_abc247_g
// 题目链接：https://atcoder.jp/contests/abc247/tasks/abc247_g
// 原文件  ：src/class209/Code06_DreamTeam2.java
//           该文件整个是注释掉的 C++ 实现，本文件取消注释、补头文件，
//           逻辑与原 java 版 Code06_DreamTeam1 完全一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_DreamTeam2.cpp -o Code06_DreamTeam2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 401;
const int MAXM = 40001;
const int OFFSET = 150;
const ll INF = 1LL << 60;
int n;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
ll weight[MAXM << 1];
ll cost[MAXM << 1];
int cntg;

ll flow[MAXN];
int pre[MAXN];

queue<int> que;
ll h[MAXN];
int update[MAXN];
bool enter[MAXN];

struct HeapNode {
    ll dist;
    int u;

    bool operator<(const HeapNode &other) const {
        return dist > other.dist;
    }
};

priority_queue<HeapNode> heap;
ll dist[MAXN];
bool vis[MAXN];

ll maxflow, mincost;
ll ans[MAXN];

void addEdge(int u, int v, ll w, ll c) {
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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    n = OFFSET << 1;
    int s = ++n;
    int t = ++n;
    cntg = 1;
    for (int i = 1; i <= OFFSET; i++) {
        addEdge(s, i, 1, 0);
        addEdge(i, s, 0, 0);
        addEdge(i + OFFSET, t, 1, 0);
        addEdge(t, i + OFFSET, 0, 0);
    }
    int k;
    cin >> k;
    for (int i = 1, u, v, c; i <= k; i++) {
        cin >> u >> v >> c;
        addEdge(u, v + OFFSET, 1, -c);
        addEdge(v + OFFSET, u, 0, c);
    }
    ssp(s, t);
    cout << maxflow << '\n';
    for (int i = 1; i <= maxflow; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
#endif