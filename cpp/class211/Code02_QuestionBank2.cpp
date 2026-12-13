// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code02_QuestionBank2
// 题目：试题库 · 洛谷 P2763
//   原 java 目录里这一份的正文是注释掉的 C++ 版，这里整理成合法、可编译的 cpp。
// 题目链接：https://www.luogu.com.cn/problem/P2763
// 原文件  ：src/class211/Code02_QuestionBank2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_QuestionBank2.cpp -o bin
// 说明    ：与 Code0X 同名 Java 版逻辑完全一样，保留原 C++ 版的全局数组写法。
// ============================================================

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 2001;
const int MAXM = 30001;
int INF = 1 << 30;
int n;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int limit[MAXM << 1];
int cntg;

int dis[MAXN];
int que[MAXN];
int cur[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    limit[cntg] = w;
    head[u] = cntg;
}

void bfs(int s) {
    for (int i = 1; i <= n; i++) {
        dis[i] = n;
        cur[i] = head[i];
    }
    dis[s] = 0;
    int l = 1, r = 0;
    que[++r] = s;
    while (l <= r) {
        int u = que[l++];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (dis[v] == n && lim > 0) {
                dis[v] = dis[u] + 1;
                que[++r] = v;
            }
        }
    }
}

int dfs(int u, int rest, int t) {
    if (u == t) {
        return rest;
    }
    int flow = 0;
    for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            int k = dfs(v, min(rest, lim), t);
            flow += k;
            rest -= k;
            limit[e] -= k;
            limit[e ^ 1] += k;
        }
    }
    return flow;
}

int maxflow(int s, int t) {
    int flow = 0;
    bfs(s);
    while (dis[t] != n) {
        flow += dfs(s, INF, t);
        bfs(s);
    }
    return flow;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, q;
    cin >> k >> q;
    n = k + q;
    int s = ++n;
    int t = ++n;
    cntg = 1;
    int sum = 0;
    for (int i = 1, need; i <= k; i++) {
        cin >> need;
        sum += need;
        addEdge(s, i, need);
        addEdge(i, s, 0);
    }
    for (int i = 1, p; i <= q; i++) {
        addEdge(i + k, t, 1);
        addEdge(t, i + k, 0);
        cin >> p;
        for (int j = 1, u; j <= p; j++) {
            cin >> u;
            addEdge(u, i + k, 1);
            addEdge(i + k, u, 0);
        }
    }
    if (maxflow(s, t) != sum) {
        cout << "No Solution!" << '\n';
    } else {
        for (int i = 1; i <= k; i++) {
            cout << i << ": ";
            for (int e = head[i]; e > 0; e = nxt[e]) {
                int v = to[e];
                int problem = v - k;
                if (problem >= 1 && problem <= q && limit[e ^ 1] > 0) {
                    cout << problem << ' ';
                }
            }
            cout << '\n';
        }
    }
    return 0;
}
