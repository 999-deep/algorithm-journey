// ============================================================
// 第 199 集【必备】基环树 · Code03_Knight2
// 题目：骑士（洛谷 P2607 [ZJOI2008] 骑士）
//   原文件是作者给的 C++ 版（整段注释），逻辑与 java 版完全一致，
//   这里原样放开、补齐头文件。
// 题目链接：https://www.luogu.com.cn/problem/P2607
// 原文件  ：src/class199/Code03_Knight2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Knight2.cpp -o Code03b
// 说明    ：ACM 模式；递归深度说明同 Code03。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 1000001;
int n;
int arr[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int dfn[MAXN];
int cntd;

int x, y, skip;

ll dp[MAXN][2];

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
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            x = u;
            y = v;
            skip = (e + 1) >> 1;
        }
    }
}

void dpOnTree(int u, int fa) {
    dp[u][0] = 0;
    dp[u][1] = arr[u];
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && (e + 1) >> 1 != skip) {
            dpOnTree(v, u);
            dp[u][0] += max(dp[v][0], dp[v][1]);
            dp[u][1] += dp[v][0];
        }
    }
}

ll compute() {
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0) {
            x = y = 0;
            dfs(i);
            dpOnTree(x, 0);
            ll cur = dp[x][0];
            dpOnTree(y, 0);
            cur = max(cur, dp[y][0]);
            ans += cur;
        }
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int xx = 1, yy; xx <= n; xx++) {
        cin >> arr[xx];
        cin >> yy;
        addEdge(xx, yy);
        addEdge(yy, xx);
    }
    ll ans = compute();
    cout << ans << "\n";
    return 0;
}
#endif