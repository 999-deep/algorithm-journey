// ============================================================
// 第 199 集【必备】基环树 · Code03_Knight1
// 题目：骑士（洛谷 P2607 [ZJOI2008] 骑士）
//   图有 n 个点、n 条无向边，每个点有点权，每个连通块是一棵基环树。
//   相邻两点不能同时选，求最大点权累加和。1 <= n, 点权 <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P2607
// 原文件  ：src/class199/Code03_Knight1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Knight1.cpp -o Code03
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           dfs / dpOnTree 递归深度最坏 O(n)，本题 n 到 1e6，判题机上
//           长链会爆栈；按课程要求保留原递归写法，没有擅自改迭代。
//           自己跑大数据要加 -Wl,--stack=268435456。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Knight1 {

    static const int MAXN = 1000001;

    inline static int n;
    inline static int arr[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;

    // 找到的那条环边：x - y，skip 是它在无向边里的编号
    inline static int x, y, skip;

    inline static long long dp[MAXN][2];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 只找环边，不做 DP
    static void dfs(int u) {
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

    // 树形 DP：dp[u][0] 不选 u，dp[u][1] 选 u；环边 skip 不能走
    static void dpOnTree(int u, int fa) {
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

    static long long compute() {
        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            if (dfn[i] == 0) {
                x = y = 0;
                dfs(i);
                // 环边 x-y 二选一断掉，跑两遍树形 DP：
                // 断掉后以 x 为根（此时 y 可以选）和以 y 为根（x 可以选）
                dpOnTree(x, 0);
                long long cur = dp[x][0];
                dpOnTree(y, 0);
                cur = max(cur, dp[y][0]);
                ans += cur;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Knight1;
    cin >> C::n;
    for (int xx = 1, yy; xx <= C::n; xx++) {
        cin >> C::arr[xx];
        cin >> yy;
        C::addEdge(xx, yy);
        C::addEdge(yy, xx);
    }
    long long ans = C::compute();
    cout << ans << '\n';
    return 0;
}
#endif