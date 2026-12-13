// ============================================================
// 第 199 集【必备】基环树 · Code04_RingRoad2
// 题目：城市环路（洛谷 P1453）
//   原文件是作者给的 C++ 版（整段注释），逻辑与 java 版完全一致，
//   这里原样放开、补齐头文件。注意这一版只有递归写法（dfs + dpOnTree），
//   java 版里的手写栈迭代版见 Code04_RingRoad1.cpp。
// 题目链接：https://www.luogu.com.cn/problem/P1453
// 原文件  ：src/class199/Code04_RingRoad2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_RingRoad2.cpp -o Code04b
// 说明    ：ACM 模式；递归深度最坏 O(n)，n=1e5 的链要加 -Wl,--stack。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 100001;
int n;
double k;
int arr[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int dfn[MAXN];
int cntd;

int x, y, skip;

int dp[MAXN][2];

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
    x = y = 0;
    dfs(1);
    dpOnTree(x, 0);
    ll ans = dp[x][0];
    dpOnTree(y, 0);
    ans = max(ans, 1LL * dp[y][0]);
    return ans;
}

#ifndef NO_MAIN
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
    }
    for (int i = 1, u, v; i <= n; i++) {
        scanf("%d%d", &u, &v);
        u++;
        v++;
        addEdge(u, v);
        addEdge(v, u);
    }
    scanf("%lf", &k);
    ll ans = compute();
    printf("%.1f\n", k * ans);
    return 0;
}
#endif