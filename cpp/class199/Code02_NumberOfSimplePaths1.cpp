// ============================================================
// 第 199 集【必备】基环树 · Code02_NumberOfSimplePaths1
// 题目：简单路径数量（Codeforces 1454E / 洛谷 CF1454E）
//   图有 n 个点、n 条无向边，是一棵基环树，无重边无自环。
//   统计简单路径条数：点不重复、边数 >= 1，(a,b,c) 与 (c,b,a) 算同一条。
//   t 组数据，3 <= n <= 2*10^5
// 题目链接：https://codeforces.com/problemset/problem/1454/E
// 原文件  ：src/class199/Code02_NumberOfSimplePaths1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NumberOfSimplePaths1.cpp -o Code02
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           dfs 与 dpOnTree 递归深度最坏 O(n)，按课程要求保留原写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_NumberOfSimplePaths1 {

    static const int MAXN = 200001;

    inline static int t, n;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;

    inline static int from[MAXN];
    inline static bool cycle[MAXN];

    inline static long long siz[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void dfs(int u) {
        dfn[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                from[v] = u;
                dfs(v);
            } else if (dfn[u] < dfn[v]) {
                // 无向图判回边的经典写法：只在 dfn 小的一端认一次
                cycle[u] = true;
                for (int i = v; i != u; i = from[i]) {
                    cycle[i] = true;
                }
            }
        }
    }

    // 把环上每个点当成根，往它的分树里跑一遍，求分树大小
    static void dpOnTree(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !cycle[v]) {
                dpOnTree(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static long long compute() {
        dfs(1);
        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            if (cycle[i]) {
                dpOnTree(i, 0);
                // 两端都在同一棵分树里：C(siz, 2)
                // 一端在这棵分树、另一端在外部：siz * (n - siz)
                ans += siz[i] * (siz[i] - 1) / 2 + siz[i] * (n - siz[i]);
            }
        }
        return ans;
    }

    static void prepare() {
        cntg = cntd = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = dfn[i] = 0;
            cycle[i] = false;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_NumberOfSimplePaths1;
    cin >> C::t;
    for (int c = 1; c <= C::t; c++) {
        cin >> C::n;
        C::prepare();
        for (int i = 1, u, v; i <= C::n; i++) {
            cin >> u >> v;
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        long long ans = C::compute();
        cout << ans << '\n';
    }
    return 0;
}
#endif