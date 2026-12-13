// ============================================================
// 第 199 集【必备】基环树 · Code01_DirectedRoads2
// 题目：定向道路（Codeforces 711D / 洛谷 CF711D）
//   原文件是作者给的 C++ 版（在 java 文件里整段注释），逻辑与 java 版
//   完全一致，这里原样放开、补齐头文件。
//   每个连通块是基环树，定向后不能有环，求方案数 mod 1e9+7。
// 题目链接：https://codeforces.com/problemset/problem/711/D
// 原文件  ：src/class199/Code01_DirectedRoads2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DirectedRoads2.cpp -o Code01b
// 说明    ：ACM 模式，提交时把主逻辑放进 Main；其余同 Code01 的递归说明。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 200001;
const int MOD = 1000000007;
int n, cntb;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int dfn[MAXN];
int cntd;

int from[MAXN];
int all[MAXN];
int cycle[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

ll power(ll x, ll p) {
    ll ans = 1;
    while (p > 0) {
        if ((p & 1) == 1) {
            ans = (ans * x) % MOD;
        }
        x = (x * x) % MOD;
        p >>= 1;
    }
    return ans;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    all[cntb]++;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            cycle[cntb]++;
            for (int i = v; i != u; i = from[i]) {
                cycle[cntb]++;
            }
        }
    }
}

ll compute() {
    ll ans = 1;
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0) {
            cntb++;
            dfs(i);
            ll a = power(2, all[cntb]);
            ll b = power(2, all[cntb] - cycle[cntb] + 1);
            ans = ans * ((a - b + MOD) % MOD) % MOD;
        }
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        addEdge(i, x);
        addEdge(x, i);
    }
    ll ans = compute();
    cout << ans << "\n";
    return 0;
}
#endif