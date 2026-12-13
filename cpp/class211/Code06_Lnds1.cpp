// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code06_Lnds1
// 题目：最长不下降子序列问题（LNDS） · 洛谷 P2766
//   三问：① LNDS 长度 x；② 每个位置最多用一次，最多取多少个长度为 x 的 LNDS；
//   ③ 位置 1 和 k 可被不同子序列重复使用，其他位置仍最多一次，答案是多少。
// 题目链接：https://www.luogu.com.cn/problem/P2766
// 原文件  ：src/class211/Code06_Lnds1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Lnds1.cpp -o Code06
// 说明    ：ACM 模式，提交时把类名改成 Main。第二问在建好的分层图上求最大流，
//           第三问复用残量网络、放开首尾拆点边后再求一次增量。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长不下降子序列问题
// 1 <= k <= 500

struct Code06_Lnds1 {

    static const int MAXK = 501;
    static const int MAXN = 2001;
    static const int MAXM = 100001;
    static const int INF = 1 << 30;
    inline static int n;

    inline static int arr[MAXK];
    inline static int dp[MAXK];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int limit[MAXM << 1];
    inline static int cntg;

    inline static int dis[MAXN];
    inline static int que[MAXN];
    inline static int cur[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    static void bfs(int s) {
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

    static int dfs(int u, int rest, int t) {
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

    static int maxflow(int s, int t) {
        int flow = 0;
        bfs(s);
        while (dis[t] != n) {
            flow += dfs(s, INF, t);
            bfs(s);
        }
        return flow;
    }

    // 第一问，特别简单的动态规划
    static int compute1(int k) {
        int ans = 0;
        for (int i = 1; i <= k; i++) {
            dp[i] = 1;
            for (int j = 1; j < i; j++) {
                if (arr[j] <= arr[i]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }

    // 第二问，最佳转移指引建图，点的限制变成拆点边的限制，求解最大流即可
    static int compute2(int x, int k, int s, int t) {
        for (int i = 1; i <= k; i++) {
            // 每个位置最多使用一次，通过拆点边进行设置
            addEdge(i, k + i, 1);
            addEdge(k + i, i, 0);
            // 源点连向起点的入点，没有容量限制
            if (dp[i] == 1) {
                addEdge(s, i, INF);
                addEdge(i, s, 0);
            }
            // 终点的出点连向汇点，没有容量限制
            if (dp[i] == x) {
                addEdge(k + i, t, INF);
                addEdge(t, k + i, 0);
            }
            // 之前位置的出点，连向当前位置的入点，没有容量限制
            for (int j = 1; j < i; j++) {
                if (arr[j] <= arr[i] && dp[j] + 1 == dp[i]) {
                    addEdge(k + j, i, INF);
                    addEdge(i, k + j, 0);
                }
            }
        }
        return (int) maxflow(s, t);
    }

    // 第三问
    // 保留第二问的残量网络，位置 1 和位置 k 不再有限制，所以拆点边增加容量
    // 再次调用 maxflow 得到新增流量，加上第二问的答案，得到第三问的答案
    // 注意一种情况，最大长度等于 2，并且 arr[1] <= arr[k]
    static int compute3(int x, int ans2, int k, int s, int t) {
        if (x == 2 && arr[1] <= arr[k]) {
            // 注意这种情况，不要让首尾多算答案
            // 任意中间位置 i，如果有，arr[1] <= arr[i] <= arr[k]
            // 那么下标 (1, i, k) 就构成了长度为 3 的子序列
            // 所以每个中间数字，只可能是如下两种情况
            // 情况 1，arr[i] < arr[1] 时，取 (i, k) 构成答案，中间位置 i 就用掉了
            // 情况 2，arr[i] > arr[k] 时，取 (1, i) 构成答案，中间位置 i 也用掉了
            // 所有中间位置，能产生 k-2 个答案，每个中间位置的次数都已经用完，这是最优配对方式
            // 答案 (1, k) 只能统计一次，所以总数量为 k - 1，不会有更多答案了
            return k - 1;
        }
        // 剩下的情况，子序列一定使用中间位置
        // 比如，最大长度 >= 3，或者，最大长度 == 2 并且 arr[1] > arr[k]
        // 位置 1 和位置 k，放开拆点边的限制，中间位置的限制，拆点边容量还是残量网络中的值
        // 直接计算增量最大流即可
        addEdge(1, k + 1, INF);
        addEdge(k + 1, 1, 0);
        addEdge(k, k + k, INF);
        addEdge(k + k, k, 0);
        return ans2 + maxflow(s, t);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_Lnds1;
    int k;
    if (!(cin >> k)) {
        return 0;
    }
    for (int i = 1; i <= k; i++) {
        cin >> C::arr[i];
    }
    int ans1, ans2, ans3;
    ans1 = C::compute1(k);
    if (ans1 == 1) {
        ans2 = ans3 = k;
    } else {
        C::n = k << 1;
        int s = ++C::n;
        int t = ++C::n;
        C::cntg = 1;
        ans2 = C::compute2(ans1, k, s, t);
        ans3 = C::compute3(ans1, ans2, k, s, t);
    }
    cout << ans1 << '\n';
    cout << ans2 << '\n';
    cout << ans3 << '\n';
    return 0;
}
#endif