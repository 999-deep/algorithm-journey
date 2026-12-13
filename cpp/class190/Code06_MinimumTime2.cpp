// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code06_MinimumTime2
// 题目：缩点最短路 · 洛谷 P2169 正则表达式
//   同属一个强连通分量的两点互相到达代价为 0，求 1 到 n 的最小边权和。
// 题目链接：https://www.luogu.com.cn/problem/P2169
// 原文件  ：src/class190/Code06_MinimumTime2.java
// 说明    ：原 java 文件正文是整段注释的 C++ 代码（左老师 C++ 版），
//          这里还原成可编译文件，逻辑与 Java 版一致。
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MinimumTime2.cpp -o Code06b
// 注意    ：递归 tarjan，n 到 2*10^5，Windows 默认 1MB 栈上长链会爆栈，
//          本地跑深链加 '-Wl,--stack,67108864'。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int x, cost;
    bool operator<(const Node &other) const {
        return cost > other.cost;
    }
};

const int MAXN = 200001;
const int MAXM = 1000001;
const int INF = 1000000001;
int n, m;

int a[MAXM];
int b[MAXM];
int val[MAXM];

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
int weight[MAXM];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sccCnt;

int dist[MAXN];
bool vis[MAXN];
priority_queue<Node> heap;

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

void tarjan(int u) {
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
        int popv;
        do {
            popv = sta[top--];
            belong[popv] = sccCnt;
        } while (popv != u);
    }
}

void condense() {
    cntg = 0;
    for (int i = 1; i <= sccCnt; i++) {
        head[i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]];
        int scc2 = belong[b[i]];
        if (scc1 > 0 && scc2 > 0 && scc1 != scc2) {
            addEdge(scc1, scc2, val[i]);
        }
    }
}

int dijkstra() {
    for (int i = 1; i <= sccCnt; i++) {
        dist[i] = INF;
        vis[i] = false;
    }
    dist[belong[1]] = 0;
    heap.push(Node{belong[1], 0});
    while (!heap.empty()) {
        Node cur = heap.top();
        heap.pop();
        int u = cur.x;
        int d = cur.cost;
        if (!vis[u]) {
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                if (!vis[v] && dist[v] > d + w) {
                    dist[v] = d + w;
                    heap.push(Node{v, dist[v]});
                }
            }
        }
    }
    return dist[belong[n]];
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i] >> val[i];
        addEdge(a[i], b[i], val[i]);
    }
    tarjan(1);
    if (belong[n] == 0) {
        cout << -1 << "\n";
    } else {
        condense();
        int ans = dijkstra();
        cout << ans << "\n";
    }
    return 0;
}
#endif