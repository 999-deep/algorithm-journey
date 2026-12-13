// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code04_Network
// 题目：边差分实战 —— 使图不连通的方法数  POJ 3417 Network
//   有n个节点，给定n-1条老边使其连接成一棵树，再给定m条新边额外加在树上
//   你可以切断两条边让这个图不连通，切断的两条边必须是一条老边和一条新边
//   返回方法数
// 题目链接：http://poj.org/problem?id=3417
// 原文件  ：src/class122/Code04_Network.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Network.cpp -o Code04_Network
// 说明    ：提交时请把类名改成 "Main"，可以通过所有用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Network {

    inline static int MAXN = 100001;

    inline static int LIMIT = 17;

    inline static int power;

    static int log2(int n) {
        int ans = 0;
        while ((1 << ans) <= (n >> 1)) {
            ans++;
        }
        return ans;
    }

    inline static int n, m;

    inline static int num[100001];

    inline static int head[100001];

    inline static int next[100001 << 1];

    inline static int to[100001 << 1];

    inline static int cnt;

    inline static int deep[100001];

    inline static int stjump[100001][17];

    // 原版这里是 int。原版有溢出问题：截断计数为 0 的老边最多有 n-1 条，
    // 每条都贡献 m 种切法，n 和 m 都到 1e5 时答案最坏约 1e10，超过 int。
    // 这里改成 long long，原因：题目要求的答案范围本来就超过 32 位，逻辑不变。
    inline static long long ans;

    static void build() {
        power = log2(n);
        fill(num + 1, num + n + 1, 0);
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        ans = 0;
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void dfs1(int u, int f) {
        deep[u] = deep[f] + 1;
        stjump[u][0] = f;
        for (int p = 1; p <= power; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e != 0; e = next[e]) {
            if (to[e] != f) {
                dfs1(to[e], u);
            }
        }
    }

    static int lca(int a, int b) {
        if (deep[a] < deep[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        for (int p = power; p >= 0; p--) {
            if (deep[stjump[a][p]] >= deep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = power; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs2(v, u);
            }
        }
        for (int e = head[u], v, w; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                w = 0 + num[v];
                if (w == 0) {
                    ans += m;
                } else if (w == 1) {
                    ans += 1;
                } else {
                    ans += 0;
                }
                num[u] += num[v];
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n;
    Code04_Network::n = n;
    Code04_Network::build();
    cin >> m;
    Code04_Network::m = m;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        Code04_Network::addEdge(u, v);
        Code04_Network::addEdge(v, u);
    }
    Code04_Network::dfs1(1, 0);
    for (int i = 1, u, v, lca; i <= m; i++) {
        cin >> u >> v;
        lca = Code04_Network::lca(u, v);
        Code04_Network::num[u]++;
        Code04_Network::num[v]++;
        Code04_Network::num[lca] -= 2;
    }
    Code04_Network::dfs2(1, 0);
    cout << Code04_Network::ans << '\n';
    return 0;
}
#endif