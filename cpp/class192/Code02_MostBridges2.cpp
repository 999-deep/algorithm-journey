// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code02_MostBridges2
// 题目：最多的桥（C++ 版）· 洛谷 CF1000E / Codeforces 1000E
//   无向图 n 点 m 边，边走一次，问一条路径最多能经过多少条割边。
// 题目链接：https://www.luogu.com.cn/problem/CF1000E
//          https://codeforces.com/problemset/problem/1000/E
// 原文件  ：src/class192/Code02_MostBridges2.java
//          （原 java 里这份 C++ 是整体注释掉的，这里整理成可直接编译的 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MostBridges2.cpp -o Code02_2
// 说明    ：和 Code02_MostBridges1 逻辑完全一样，只是写法是全局数组。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最多的桥，C++版
// 给定一张无向图，一共n个点、m条边，保证所有点连通
// 沿途的边只能经过一次，找到能通过最多割边的路径，打印割边的数量
// 1 <= n、m <= 3 * 10^5

const int MAXN = 300001;
const int MAXM = 300001;
int n, m;
int a[MAXM];
int b[MAXM];

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int ebccCnt;

int dist[MAXN];
int diameter;

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

// 递归深度最坏 3*10^5（一条链），本地跑大数据请加 -Wl,--stack=268435456
void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            low[u] = min(low[u], low[v]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ebccCnt++;
        int pop;
        do {
            pop = sta[top--];
            belong[pop] = ebccCnt;
        } while (pop != u);
    }
}

void condense() {
    cntg = 0;
    for (int i = 1; i <= ebccCnt; i++) {
        head[i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        int ebcc1 = belong[a[i]];
        int ebcc2 = belong[b[i]];
        if (ebcc1 != ebcc2) {
            addEdge(ebcc1, ebcc2);
            addEdge(ebcc2, ebcc1);
        }
    }
}

void dpOnTree(int u, int fa) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            dpOnTree(v, u);
            diameter = max(diameter, dist[u] + dist[v] + 1);
            dist[u] = max(dist[u], dist[v] + 1);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cntg = 1;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
        addEdge(b[i], a[i]);
    }
    tarjan(1, 0);
    condense();
    dpOnTree(1, 0);
    cout << diameter << "\n";
    return 0;
}