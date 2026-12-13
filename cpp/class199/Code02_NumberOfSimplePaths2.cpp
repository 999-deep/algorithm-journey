// ============================================================
// 第 199 集【必备】基环树 · Code02_NumberOfSimplePaths2
// 题目：简单路径数量（Codeforces 1454E / 洛谷 CF1454E）
//   原文件是作者给的 C++ 版（整段注释），逻辑与 java 版完全一致，
//   这里原样放开、补齐头文件。
// 题目链接：https://codeforces.com/problemset/problem/1454/E
// 原文件  ：src/class199/Code02_NumberOfSimplePaths2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NumberOfSimplePaths2.cpp -o Code02b
// 说明    ：ACM 模式；递归深度说明同 Code01。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 200001;
int t, n;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int dfn[MAXN];
int cntd;

int from[MAXN];
bool cycle[MAXN];

ll siz[MAXN];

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

void dpOnTree(int u, int fa) {
    siz[u] = 1;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && !cycle[v]) {
            dpOnTree(v, u);
            siz[u] += siz[v];
        }
    }
}

ll compute() {
    dfs(1);
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        if (cycle[i]) {
            dpOnTree(i, 0);
            ans += siz[i] * (siz[i] - 1) / 2 + siz[i] * (n - siz[i]);
        }
    }
    return ans;
}

void prepare() {
    cntg = cntd = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = dfn[i] = 0;
        cycle[i] = false;
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t;
    for (int c = 1; c <= t; c++) {
        cin >> n;
        prepare();
        for (int i = 1, u, v; i <= n; i++) {
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }
        ll ans = compute();
        cout << ans << "\n";
    }
    return 0;
}
#endif