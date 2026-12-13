// ============================================================
// 第 199 集【必备】基环树 · FollowUp2
// 题目：有向图的基环树找环（课上没讲，补充内容，无对应题库）
//   原文件是作者给的 C++ 版（整段注释），逻辑与 java 版完全一致，
//   这里原样放开、补齐头文件。
// 原文件  ：src/class199/FollowUp2.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp2.cpp -o FollowUp2
// 说明    ：原文件没有建边函数和 main，这里补 addEdge + 自测入口，
//           读 n m + m 条有向边，输出环上的点。递归深度 O(n)。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;

int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cntg;

int state[MAXN];
int from[MAXN];
bool cycle[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

bool dfs(int u) {
    state[u] = 1;
    bool find = false;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (state[v] == 0) {
            from[v] = u;
            if (dfs(v)) {
                find = true;
            }
        } else if (state[v] == 1) {
            cycle[v] = true;
            for (int i = u; i != v; i = from[i]) {
                cycle[i] = true;
            }
            find = true;
        }
        if (find) {
            break;
        }
    }
    state[u] = 2;
    return find;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge(u, v);
    }
    for (int i = 1; i <= n; i++) {
        if (state[i] == 0) {
            dfs(i);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (cycle[i]) {
            cout << i << " ";
        }
    }
    cout << "\n";
    return 0;
}
#endif