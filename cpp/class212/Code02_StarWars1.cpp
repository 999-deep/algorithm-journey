// ============================================================
// 第 212 集【挺难】最大流的题目：秘密挤奶机、星际战争、银行家  ·  Code02_StarWars1
// 题目：星际战争 · 洛谷 P3324 [SDOI2015] 星际战争
//   一共有 k 个机甲，m 件武器，机甲 j 的初始装甲值为 a[j]，武器 i 的攻击力为 b[i]
//   攻击是连续进行的，武器伤害值 = 攻击力 * 攻击秒数
//   机甲受到的累计伤害 >= 初始装甲值，机甲就会被摧毁
//   给定矩阵 mat，mat[i][j] 表示武器 i 是否能攻击机甲 j
//   一件武器同一时刻只能攻击一个机甲，可以随时切换目标，不同武器可以同时攻击一个机甲
//   求摧毁所有机甲至少需要多少秒，答案允许的绝对误差为 0.001 秒，题目保证有解
//   1 <= k、m <= 50，1 <= a[j] <= 100000，1 <= b[i] <= 1000
// 题目链接：https://www.luogu.com.cn/problem/P3324
// 原文件  ：src/class212/Code02_StarWars1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_StarWars1.cpp -o Code02StarWars1
// 说明    ：ACM 模式，提交时把类名改成 Main；这题容量是 double，Dinic 全程用浮点。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_StarWars1 {

    static const int MAXK = 51;

    static const int MAXN = 201;

    static const int MAXM = 3001;

    static constexpr double INF = 1e18;

    inline static int k, m, n, s, t;

    inline static int a[MAXK];

    inline static int b[MAXK];

    inline static int mat[MAXK][MAXK];

    inline static int head[MAXN];

    inline static int nxt[MAXM << 1];

    inline static int to[MAXM << 1];

    // 容量是 double：x 秒内武器能造成的伤害是实数
    inline static double limit[MAXM << 1];

    inline static int cntg;

    inline static int dis[MAXN];

    inline static int que[MAXN];

    inline static int cur[MAXN];

    static void addEdge(int u, int v, double w) {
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
                double lim = limit[e];
                if (dis[v] == n && lim > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
    }

    static double dfs(int u, double rest, int t) {
        if (u == t) {
            return rest;
        }
        double flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            double lim = limit[e];
            if (dis[u] + 1 == dis[v] && lim > 0) {
                double k = dfs(v, min(rest, lim), t);
                flow += k;
                rest -= k;
                limit[e] -= k;
                limit[e ^ 1] += k;
            }
        }
        return flow;
    }

    static double maxflow(int s, int t) {
        double flow = 0;
        bfs(s);
        while (dis[t] != n) {
            flow += dfs(s, INF, t);
            bfs(s);
        }
        return flow;
    }

    // 检查能否在x秒内摧毁所有机甲，sum为所有机甲的初始装甲值之和
    static bool check(double x, double sum) {
        fill(head + 1, head + n + 1, 0);
        cntg = 1;
        for (int i = 1; i <= m; i++) {
            // 武器i在x秒内最多造成的伤害值为 x * b[i]
            addEdge(s, i + k, x * b[i]);
            addEdge(i + k, s, 0);
            for (int j = 1; j <= k; j++) {
                // 武器i可以攻击机甲j，那么a[j]点伤害就足够摧毁它
                if (mat[i][j] == 1) {
                    addEdge(i + k, j, a[j]);
                    addEdge(j, i + k, 0);
                }
            }
        }
        // 机甲j连向汇点，边的容量为a[j]，这条边满流表示机甲j被摧毁
        for (int j = 1; j <= k; j++) {
            addEdge(j, t, a[j]);
            addEdge(t, j, 0);
        }
        return maxflow(s, t) >= sum;
    }

    static double compute() {
        double sum = 0;
        for (int i = 1; i <= k; i++) {
            sum += a[i];
        }
        double l = 0, r = sum;
        // 二分60次，精度足够达标了
        for (int i = 1; i <= 60; i++) {
            double mid = (l + r) / 2;
            if (check(mid, sum)) {
                r = mid;
            } else {
                l = mid;
            }
        }
        return l;
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_StarWars1;
    cin >> C::k >> C::m;
    // 机甲j编号为j，武器i编号为i + k
    C::n = C::k + C::m;
    C::s = ++C::n;
    C::t = ++C::n;
    for (int j = 1; j <= C::k; j++) {
        cin >> C::a[j];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::b[i];
    }
    for (int i = 1; i <= C::m; i++) {
        for (int j = 1; j <= C::k; j++) {
            cin >> C::mat[i][j];
        }
    }
    cout << fixed << setprecision(4) << C::compute() << '\n';
    return 0;
}