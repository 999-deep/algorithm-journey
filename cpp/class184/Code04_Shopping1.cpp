// ============================================================
// 第 184 集 静态点分治-下 · Code04_Shopping1
// 题目：树上购物（买过的商店必须在树上连通，m 元能拿到的最大价值）
//   1 <= n <= 500  1 <= m <= 4000  1 <= d[i] <= 2000
// 任意两家已购商店之间的每家店也必须至少购买一件。
// 题目链接：https://www.luogu.com.cn/problem/P6326
// 原文件  ：src/class184/Code04_Shopping1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Shopping1.cpp -o Code04_Shopping1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树上购物，C++版
// 一共有n个商店，有n-1条路构成一棵树，第i个商店只卖第i种物品
// 给定每种物品三个属性，价值v[i]、单价c[i]、数量d[i]
// 你逛商店可能会购买物品，要求所有买过东西的商店，在树上必须连通
// 你有m元，打印能获得的最大价值总和
// 1 <= n <= 500    1 <= m <= 4000    1 <= d[i] <= 2000
// 测试链接 : https://www.luogu.com.cn/problem/P6326

struct Code04_Shopping1 {

    static const int MAXN = 501;
    static const int MAXM = 4001;
    inline static int t, n, m;

    inline static int v[MAXN];
    inline static int c[MAXN];
    inline static int d[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int nodeArr[MAXN];
    inline static int endDfn[MAXN];
    inline static int cntd;

    inline static int val[MAXN];
    inline static int cost[MAXN];
    inline static int dp[MAXN + 1][MAXM];

    static void prepare() {
        cntg = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
            vis[i] = false;
        }
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroid(int u, int fa) {
        getSize(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    static void dfs(int u, int fa) {
        nodeArr[++cntd] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u);
            }
        }
        endDfn[u] = cntd;
    }

    static int calc(int u) {
        cntd = 0;
        dfs(u, 0);
        for (int i = cntd; i > 0; i--) {
            int cur = nodeArr[i];
            // 二进制分组优化，注意物品量-1，然后二进制分组
            // 先必选一件，然后考虑更多件，课上解释了为什么
            int cnt = d[cur] - 1;
            int num = 0;
            for (int k = 1; k <= cnt; k <<= 1) {
                val[++num] = v[cur] * k;
                cost[num] = c[cur] * k;
                cnt -= k;
            }
            if (cnt > 0) {
                val[++num] = v[cur] * cnt;
                cost[num] = c[cur] * cnt;
            }
            // 必选cur的情况，先必选一件
            for (int j = m; j >= c[cur]; j--) {
                dp[i][j] = dp[i + 1][j - c[cur]] + v[cur];
            }
            // 然后用二进制分组，拼出可能的更多件
            for (int k = 1; k <= num; k++) {
                for (int j = m; j >= cost[k]; j--) {
                    dp[i][j] = max(dp[i][j], dp[i][j - cost[k]] + val[k]);
                }
            }
            // 不选cur的情况，那么cur的子树都跳过，直接跳到endDfn[cur] + 1
            for (int j = 0; j <= m; j++) {
                dp[i][j] = max(dp[i][j], dp[endDfn[cur] + 1][j]);
            }
        }
        int ans = dp[1][m];
        // 返回之前清空
        for (int i = 1; i <= cntd; i++) {
            for (int j = 0; j <= m; j++) {
                dp[i][j] = 0;
            }
        }
        return ans;
    }

    static int solve(int u) {
        vis[u] = true;
        int ans = calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans = max(ans, solve(getCentroid(v, u)));
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Shopping1;
    cin >> C::t;
    for (int k = 1; k <= C::t; k++) {
        cin >> C::n >> C::m;
        for (int i = 1; i <= C::n; i++) {
            cin >> C::v[i];
        }
        for (int i = 1; i <= C::n; i++) {
            cin >> C::c[i];
        }
        for (int i = 1; i <= C::n; i++) {
            cin >> C::d[i];
        }
        C::prepare();
        for (int i = 1, u, v; i < C::n; i++) {
            cin >> u >> v;
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        cout << C::solve(C::getCentroid(1, 0)) << '\n';
    }
    return 0;
}
#endif
