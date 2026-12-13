// ============================================================
// 第 212 集【挺难】最大流的题目：秘密挤奶机、星际战争、银行家  ·  Code02_StarWars2
// 题目：星际战争 · 洛谷 P3324 [SDOI2015] 星际战争
//   与 Code02_StarWars1 同一道题、同一份逻辑：原文件给的是课程配套的 C++ 版本（整段被注释掉），
//   这里取消注释、补上文件头，整理成可编译的合法 C++17 程序。
// 题目链接：https://www.luogu.com.cn/problem/P3324
// 原文件  ：src/class212/Code02_StarWars2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_StarWars2.cpp -o Code02StarWars2
// 说明    ：ACM 模式，提交时把类名改成 Main；输入输出沿用原作者写的 scanf/printf。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（原 C++ 版是全局写法，这里收进同名 struct，避免多文件链接时重名）
struct Code02_StarWars2 {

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

    static bool check(double x, double sum) {
        fill(head + 1, head + n + 1, 0);
        cntg = 1;
        for (int i = 1; i <= m; i++) {
            addEdge(s, i + k, x * b[i]);
            addEdge(i + k, s, 0);
            for (int j = 1; j <= k; j++) {
                if (mat[i][j] == 1) {
                    addEdge(i + k, j, a[j]);
                    addEdge(j, i + k, 0);
                }
            }
        }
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
    using C = Code02_StarWars2;
    scanf("%d%d", &C::k, &C::m);
    C::n = C::k + C::m;
    C::s = ++C::n;
    C::t = ++C::n;
    for (int j = 1; j <= C::k; j++) {
        scanf("%d", &C::a[j]);
    }
    for (int i = 1; i <= C::m; i++) {
        scanf("%d", &C::b[i]);
    }
    for (int i = 1; i <= C::m; i++) {
        for (int j = 1; j <= C::k; j++) {
            scanf("%d", &C::mat[i][j]);
        }
    }
    printf("%.4f\n", C::compute());
    return 0;
}