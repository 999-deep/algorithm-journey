// ============================================================
// 第 199 集【必备】基环树 · Code04_RingRoad1
// 题目：城市环路（洛谷 P1453）
//   图有 n 个点、n 条无向边，每个点点权，图是一棵基环树（单连通块）。
//   相邻两点不能同时选，求最大点权累加和，再乘给定的系数 k 输出。
//   1 <= n <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P1453
// 原文件  ：src/class199/Code04_RingRoad1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_RingRoad1.cpp -o Code04
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           这一版的重点：同一个 dfs / dpOnTree 各写了「递归版」和
//           「手写栈迭代版」两份，compute() 里调的是迭代版（P1453 的
//           链状基环树会把递归栈打爆）。两份都保留，方便对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_RingRoad1 {

    static const int MAXN = 100001;

    inline static int n;
    inline static double k;
    inline static int arr[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;

    inline static int x, y, skip;

    inline static int dp[MAXN][2];

    // 递归改迭代需要的栈
    inline static int stau[MAXN];
    inline static int stas[MAXN];
    inline static int staf[MAXN];
    inline static int stae[MAXN];
    inline static int stacksize, u, status, fa, e;

    static void push(int u, int status, int fa, int e) {
        stau[stacksize] = u;
        stas[stacksize] = status;
        staf[stacksize] = fa;
        stae[stacksize] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stau[stacksize];
        status = stas[stacksize];
        fa = staf[stacksize];
        e = stae[stacksize];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    static void dfs1(int u) {
        dfn[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                dfs1(v);
            } else if (dfn[u] < dfn[v]) {
                x = u;
                y = v;
                skip = (e + 1) >> 1;
            }
        }
    }

    // 迭代版：status == -1 表示刚进点，status == 0/1 表示从一条边回来
    static void dfs2(int cur) {
        stacksize = 0;
        push(cur, -1, 0, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = ++cntd;
                e = head[u];
            } else {
                v = to[e];
                if (status == 1 && dfn[u] < dfn[v]) {
                    x = u;
                    y = v;
                    skip = (e + 1) >> 1;
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, 0, e);
                    push(v, -1, 0, -1);
                } else {
                    push(u, 1, 0, e);
                }
            }
        }
    }

    // 递归版
    static void dpOnTree1(int u, int fa) {
        dp[u][0] = 0;
        dp[u][1] = arr[u];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && (e + 1) >> 1 != skip) {
                dpOnTree1(v, u);
                dp[u][0] += max(dp[v][0], dp[v][1]);
                dp[u][1] += dp[v][0];
            }
        }
    }

    // 迭代版：e == -1 是「第一次进点」，e == 0 是「儿子都处理完了，汇总」
    static void dpOnTree2(int cur, int father) {
        stacksize = 0;
        push(cur, 0, father, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dp[u][0] = 0;
                dp[u][1] = arr[u];
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, 0, fa, e);
                if (to[e] != fa && (e + 1) >> 1 != skip) {
                    push(to[e], 0, u, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != fa && (ei + 1) >> 1 != skip) {
                        dp[u][0] += max(dp[v][0], dp[v][1]);
                        dp[u][1] += dp[v][0];
                    }
                }
            }
        }
    }

    static long long compute() {
        x = y = 0;
        // dfs1(1);
        dfs2(1);
        // dpOnTree1(x, 0);
        dpOnTree2(x, 0);
        long long ans = dp[x][0];
        // dpOnTree1(y, 0);
        dpOnTree2(y, 0);
        ans = max(ans, 1LL * dp[y][0]);
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_RingRoad1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1, uu, vv; i <= C::n; i++) {
        cin >> uu >> vv;
        uu++;
        vv++;
        C::addEdge(uu, vv);
        C::addEdge(vv, uu);
    }
    cin >> C::k;
    long long ans = C::compute();
    printf("%.1f\n", C::k * ans);
    return 0;
}
#endif