// ============================================================
// 第 199 集【必备】基环树 · Code01_DirectedRoads1
// 题目：定向道路（Codeforces 711D / 洛谷 CF711D）
//   图有 n 个点、n 条无向边，每个连通块保证是一棵基环树。
//   给每条边定一个方向，要求得到的有向图里没有环，
//   求定向方案数，答案对 1000000007 取模。2 <= n <= 2*10^5
// 题目链接：https://codeforces.com/problemset/problem/711/D
// 原文件  ：src/class199/Code01_DirectedRoads1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DirectedRoads1.cpp -o Code01
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           dfs 深度最坏 O(n)（链状基环树 n=2e5），按课程要求保留原
//           递归写法，没有擅自改迭代；实测小/中数据正常，若判题机上
//           2e5 的链爆栈，需要 -Wl,--stack 或换 Code04 那种手写栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_DirectedRoads1 {

    static const int MAXN = 200001;

    static const int MOD = 1000000007;

    inline static int n, cntb;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;

    inline static int from[MAXN];
    // all[x] = 第x棵基环树的节点总数 = 第x棵基环树的边总数
    inline static int all[MAXN];
    // cycle[x] = 第x棵基环树的环上节点数 = 第x棵基环树的环上边数
    inline static int cycle[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static long long power(long long x, long long p) {
        long long ans = 1;
        while (p > 0) {
            if ((p & 1) == 1) {
                ans = (ans * x) % MOD;
            }
            x = (x * x) % MOD;
            p >>= 1;
        }
        return ans;
    }

    static void dfs(int u) {
        dfn[u] = ++cntd;
        all[cntb]++;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                from[v] = u;
                dfs(v);
            } else if (dfn[u] < dfn[v]) {
                // 无向边：只在一端认这条回边，v 是环的末尾（先访问），u 是入口
                cycle[cntb]++;
                for (int i = v; i != u; i = from[i]) {
                    cycle[cntb]++;
                }
            }
        }
    }

    static long long compute() {
        long long ans = 1;
        for (int i = 1; i <= n; i++) {
            if (dfn[i] == 0) {
                cntb++;
                dfs(i);
                // 整棵树随便定向：2^all 种
                long long a = power(2, all[cntb]);
                // 环上每一条边都顺着同一方向绕圈时才会成环，环的定向方案
                // 只有 2 种（顺时针 / 逆时针），其余挂在环上的边随便定
                long long b = power(2, all[cntb] - cycle[cntb] + 1);
                ans = ans * ((a - b + MOD) % MOD) % MOD;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_DirectedRoads1;
    cin >> C::n;
    for (int i = 1, x; i <= C::n; i++) {
        cin >> x;
        C::addEdge(i, x);
        C::addEdge(x, i);
    }
    long long ans = C::compute();
    cout << ans << '\n';
    return 0;
}
#endif