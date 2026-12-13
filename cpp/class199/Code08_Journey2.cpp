// ============================================================
// 第 199 集【必备】基环树 · Code08_Journey2
// 题目：旅行（洛谷 P5022 普通版 / P5049 加强版）
//   原文件是作者给的 C++ 版（整段注释），逻辑与 java 版完全一致，
//   这里原样放开、补齐头文件。这一版就是能过加强版 P5049 的那份。
// 题目链接：https://www.luogu.com.cn/problem/P5049
// 原文件  ：src/class199/Code08_Journey2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Journey2.cpp -o Code08b
// 说明    ：ACM 模式；path() 递归深度最大 n=5e5，要加 -Wl,--stack。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

struct Edge {
    int u, v;
};

bool EdgeCmp(Edge a, Edge b) {
    if (a.u != b.u) {
        return a.u < b.u;
    }
    return a.v > b.v;
}

const int MAXN = 500001;
int n, m;

Edge arr[MAXN << 1];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int dfn[MAXN];
int cntd;

int from[MAXN];
bool cycle[MAXN];

bool turn;
bool vis[MAXN];
int ans[MAXN];
int cnta;

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            cycle[u] = true;
            for (int i = v; i != u; i = from[i]) {
                cycle[i] = true;
            }
        }
    }
}

void path(int u, int back) {
    vis[u] = true;
    ans[++cnta] = u;
    if (!cycle[u] || turn) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                path(v, n + 1);
            }
        }
        return;
    }
    int end = 0;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (!vis[v]) {
            end = v;
        }
    }
    turn = cycle[end] && end > back;
    if (turn) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v] && v != end) {
                path(v, n + 1);
            }
        }
        return;
    }
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (!vis[v]) {
            if (!cycle[v]) {
                path(v, n + 1);
            } else {
                int next = back;
                for (int ne = nxt[e]; ne > 0; ne = nxt[ne]) {
                    int nv = to[ne];
                    if (!vis[nv]) {
                        next = nv;
                        break;
                    }
                }
                path(v, next);
            }
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        arr[i] = {u, v};
        arr[i + m] = {v, u};
    }
    sort(arr + 1, arr + m * 2 + 1, EdgeCmp);
    for (int i = 1; i <= m * 2; i++) {
        addEdge(arr[i].u, arr[i].v);
    }
    dfs(1);
    path(1, n + 1);
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " ";
    }
    return 0;
}
#endif