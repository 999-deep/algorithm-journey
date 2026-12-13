// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code01_Legacy2
// 题目：遗产（Codeforces 786B Legacy）—— 原作者给的 C++ 版
//   原 java 文件 Code01_Legacy2.java 里整段是注释掉的 C++，
//   这里原样整理成合法 cpp：逻辑与 Code01_Legacy1 完全一致，
//   区别只是 C++ 写法（priority_queue + 重载小于号、cin 关同步、swap）。
// 题目链接：https://codeforces.com/problemset/problem/786/B
// 原文件  ：src/class195/Code01_Legacy2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Legacy2.cpp -o Code01_2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 100001;
const int MAXT = MAXN * 10;
const int MAXE = MAXN * 30;
const ll INF = 1LL << 60;
int n, q, s;

int head[MAXT];
int nxt[MAXE];
int to[MAXE];
int weight[MAXE];
int cntg;

int ls[MAXT];
int rs[MAXT];
int rootOut, rootIn;
int cntt;

ll dist[MAXT];
bool vis[MAXT];

struct Node {
    int u;
    ll d;

    bool operator<(const Node &other) const {
        return d > other.d;
    }
};

priority_queue<Node> heap;

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

int buildOut(int l, int r) {
    int rt;
    if (l == r) {
        rt = l;
    } else {
        rt = ++cntt;
        int mid = (l + r) >> 1;
        ls[rt] = buildOut(l, mid);
        rs[rt] = buildOut(mid + 1, r);
        addEdge(ls[rt], rt, 0);
        addEdge(rs[rt], rt, 0);
    }
    return rt;
}

int buildIn(int l, int r) {
    int rt;
    if (l == r) {
        rt = l;
    } else {
        rt = ++cntt;
        int mid = (l + r) >> 1;
        ls[rt] = buildIn(l, mid);
        rs[rt] = buildIn(mid + 1, r);
        addEdge(rt, ls[rt], 0);
        addEdge(rt, rs[rt], 0);
    }
    return rt;
}

void xToRange(int jobx, int jobl, int jobr, int jobw, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(jobx, i, jobw);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            xToRange(jobx, jobl, jobr, jobw, l, mid, ls[i]);
        }
        if (jobr > mid) {
            xToRange(jobx, jobl, jobr, jobw, mid + 1, r, rs[i]);
        }
    }
}

void rangeToX(int jobl, int jobr, int jobx, int jobw, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobx, jobw);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            rangeToX(jobl, jobr, jobx, jobw, l, mid, ls[i]);
        }
        if (jobr > mid) {
            rangeToX(jobl, jobr, jobx, jobw, mid + 1, r, rs[i]);
        }
    }
}

void dijkstra() {
    for (int i = 1; i <= cntt; i++) {
        dist[i] = INF;
    }
    dist[s] = 0;
    heap.push({s, 0});
    while (!heap.empty()) {
        Node cur = heap.top();
        heap.pop();
        int u = cur.u;
        ll d = cur.d;
        if (!vis[u]) {
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                if (!vis[v] && dist[v] > d + w) {
                    dist[v] = d + w;
                    heap.push({v, dist[v]});
                }
            }
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q >> s;
    cntt = n;
    rootOut = buildOut(1, n);
    rootIn = buildIn(1, n);
    for (int i = 1, op, x, y, l, r, w; i <= q; i++) {
        cin >> op;
        if (op == 1) {
            cin >> x >> y >> w;
            addEdge(x, y, w);
        } else if (op == 2) {
            cin >> x >> l >> r >> w;
            xToRange(x, l, r, w, 1, n, rootIn);
        } else {
            cin >> x >> l >> r >> w;
            rangeToX(l, r, x, w, 1, n, rootOut);
        }
    }
    dijkstra();
    for (int i = 1; i <= n; i++) {
        cout << (dist[i] == INF ? -1 : dist[i]) << " ";
    }
    cout << '\n';
    return 0;
}
#endif
