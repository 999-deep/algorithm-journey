// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code02_Journeys2
// 题目：旅程（洛谷 P6348）—— 原作者给的 C++ 版
//   原 java 文件 Code02_Journeys2.java 里整段是注释掉的 C++，
//   这里原样整理成合法 cpp，逻辑与 Code02_Journeys1 一致，
//   差别只在 C++ 写法（deque 的 clear/push_front、cin 关同步）。
// 题目链接：https://www.luogu.com.cn/problem/P6348
// 原文件  ：src/class195/Code02_Journeys2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Journeys2.cpp -o Code02_2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500001;
const int MAXT = MAXN * 10;
const int MAXE = MAXN * 20;
const int INF = 1 << 30;
int n, m, p;

int head[MAXT];
int nxt[MAXE];
int to[MAXE];
int weight[MAXE];
int cntg;

int ls[MAXT];
int rs[MAXT];
int rootOut, rootIn;
int cntt;

int dist[MAXT];
deque<int> deq;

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

void xToRange(int jobx, int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(jobx, i, 0);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            xToRange(jobx, jobl, jobr, l, mid, ls[i]);
        }
        if (jobr > mid) {
            xToRange(jobx, jobl, jobr, mid + 1, r, rs[i]);
        }
    }
}

void rangeToX(int jobl, int jobr, int jobx, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobx, 0);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            rangeToX(jobl, jobr, jobx, l, mid, ls[i]);
        }
        if (jobr > mid) {
            rangeToX(jobl, jobr, jobx, mid + 1, r, rs[i]);
        }
    }
}

void rangeToRange(int a, int b, int c, int d) {
    int x = ++cntt;
    int y = ++cntt;
    rangeToX(a, b, x, 1, n, rootOut);
    xToRange(y, c, d, 1, n, rootIn);
    addEdge(x, y, 1);
}

void bfs01() {
    for (int i = 1; i <= cntt; i++) {
        dist[i] = INF;
    }
    dist[p] = 0;
    deq.clear();
    deq.push_front(p);
    while (!deq.empty()) {
        int u = deq.front();
        deq.pop_front();
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                if (w == 0) {
                    deq.push_front(v);
                } else {
                    deq.push_back(v);
                }
            }
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> p;
    cntt = n;
    rootOut = buildOut(1, n);
    rootIn = buildIn(1, n);
    for (int i = 1, a, b, c, d; i <= m; i++) {
        cin >> a >> b >> c >> d;
        rangeToRange(a, b, c, d);
        rangeToRange(c, d, a, b);
    }
    bfs01();
    for (int i = 1; i <= n; i++) {
        cout << dist[i] << "\n";
    }
    return 0;
}
#endif