// ============================================================
// 第 209 集【挺难】费用流算法和模版题目
// Code01_SSP_SPFA_2 · 费用流简单模版：SSP + SPFA（原文件里的 C++ 版）
// 题目：洛谷 P3381 【模板】最小费用最大流
//   共 n 个点、m 条有向边，给定源点 s、汇点 t；每条边给 u v w c，
//   w 是容量、c 是单位费用。求最大流 + 该最大流下的最小费用。
// 题目链接：https://www.luogu.com.cn/problem/P3381
// 原文件  ：src/class209/Code01_SSP_SPFA_2.java
//           该文件整个是注释掉的 C++ 实现，本文件取消注释、补头文件，
//           逻辑与原 java 版 Code01_SSP_SPFA_1 完全一致，区别只是全局变量风格。
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SSP_SPFA_2.cpp -o Code01_SSP_SPFA_2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5001;
const int MAXM = 50001;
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
int dist[MAXN];
int update[MAXN];
bool enter[MAXN];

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
        dist[i] = INF;
        update[i] = 0;
        enter[i] = false;
        flow[i] = -1;
    }
    dist[s] = 0;
    update[s] = 1;
    enter[s] = true;
    flow[s] = INF;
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
            if (w > 0 && dist[v] > dist[u] + c) {
                dist[v] = dist[u] + c;
                flow[v] = min(w, flow[u]);
                pre[v] = e;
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

bool ssp(int s, int t) {
    bool negCycle = spfa(s);
    if (negCycle) {
        return true;
    }
    maxflow = mincost = 0;
    while (flow[t] != -1) {
        maxflow += flow[t];
        for (int u = t; u != s; u = to[pre[u] ^ 1]) {
            weight[pre[u]] -= flow[t];
            weight[pre[u] ^ 1] += flow[t];
            mincost += flow[t] * cost[pre[u]];
        }
        spfa(s);
    }
    return false;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int s, t;
    cin >> n >> m >> s >> t;
    cntg = 1;
    for (int i = 1, u, v, w, c; i <= m; i++) {
        cin >> u >> v >> w >> c;
        addEdge(u, v, w, c);
        addEdge(v, u, 0, -c);
    }
    if (ssp(s, t)) {
        cout << -1 << '\n';
    } else {
        cout << maxflow << ' ' << mincost << '\n';
    }
    return 0;
}
#endif