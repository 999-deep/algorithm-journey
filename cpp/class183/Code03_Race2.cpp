// ============================================================
// 第 183 集 静态点分治-上 · Code03_Race2
// 题目：路径权值和为 k 的最少边数（洛谷 P4149）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code03_Race2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code03_Race2.cpp -o Code03_Race2
// 说明    ：ACM 模式，提交时把类名改成 Main。与 1 版逻辑一致，
//           区别是这里保留递归 getSize / dfs（C++ 靠大栈），cur 用结构体收。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 路径权值和为k的最少边数，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，要求找到路径权值和等于k的简单路径，并且边的数量最小
// 打印这个最小的边数，如果不存在路径权值和等于k的简单路径，那么打印-1
// 注意，本题给定的点的编号从0开始
// 1 <= n <= 2 * 10^5
// 0 <= 边权、k <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P4149

struct Code03_Race2 {

    static const int MAXN = 200001;
    static const int MAXK = 1000001;
    static const int INF = 1000000001;

    struct Node {
        int dis, edge;
    };

    inline static int n, k;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static Node cur[MAXN];
    inline static int cntc;

    inline static int allDis[MAXN];
    inline static int cnta;

    inline static int dp[MAXK];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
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

    static void dfs(int u, int fa, int dis, int edge) {
        if (dis > k) {
            return;
        }
        cur[++cntc] = {dis, edge};
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + weight[e], edge + 1);
            }
        }
    }

    static int calc(int u) {
        int ans = INF;
        cnta = 0;
        dp[0] = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                cntc = 0;
                dfs(v, u, weight[e], 1);
                for (int i = 1; i <= cntc; i++) {
                    ans = min(ans, dp[k - cur[i].dis] + cur[i].edge);
                }
                for (int i = 1; i <= cntc; i++) {
                    allDis[++cnta] = cur[i].dis;
                    dp[cur[i].dis] = min(dp[cur[i].dis], cur[i].edge);
                }
            }
        }
        for (int i = 1; i <= cnta; i++) {
            dp[allDis[i]] = INF;
        }
        return ans;
    }

    static int solve(int u) {
        vis[u] = true;
        int ans = calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans = min(ans, solve(getCentroid(v, u)));
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code03_Race2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::k;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        u++;
        v++;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    fill(C::dp, C::dp + C::MAXK, C::INF);
    int ans = C::solve(C::getCentroid(1, 0));
    if (ans == C::INF) {
        ans = -1;
    }
    cout << ans << '\n';
    return 0;
}
#endif
