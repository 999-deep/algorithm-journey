// ============================================================
// 第 199 集【必备】基环树 · Code06_Island1
// 题目：岛屿（洛谷 P4381 [IOI2008] Island）
//   图有 n 个点、n 条无向边，带边权，可能有多个连通块，
//   每个连通块是一棵基环树。对每块求「点不重复、边权和最大」的路径
//   （也就是基环树直径），把所有块的直径加起来输出。
//   2 <= n <= 10^6，1 <= 边权 <= 10^8
// 题目链接：https://www.luogu.com.cn/problem/P4381
// 原文件  ：src/class199/Code06_Island1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Island1.cpp -o Code06
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           找环有 dfs1(递归) / dfs2(手写栈) 两份，compute 调 dfs2；
//           dpOnTree 仍是递归，分树最坏 n 深，按课程要求保留原写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_Island1 {

    static const int MAXN = 1000001;

    inline static int n;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;

    inline static int fromNode[MAXN];
    inline static int fromWeight[MAXN];
    inline static bool cycle[MAXN];
    inline static int arr[MAXN];
    inline static int val[MAXN];
    inline static int cnta;

    inline static long long dist[MAXN];
    inline static long long diameter;

    // 环拆成二倍长，sum 是环上的前缀边权和
    inline static long long sum[MAXN << 1];
    inline static long long height[MAXN << 1];
    inline static int que[MAXN << 1];

    // 递归改迭代需要的栈
    inline static int stau[MAXN];
    inline static int stas[MAXN];
    inline static int stae[MAXN];
    inline static int stacksize, u, status, e;

    static void push(int u, int status, int e) {
        stau[stacksize] = u;
        stas[stacksize] = status;
        stae[stacksize] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stau[stacksize];
        status = stas[stacksize];
        e = stae[stacksize];
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 递归版：找环
    static void dfs1(int u) {
        dfn[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                fromNode[v] = u;
                fromWeight[v] = weight[e];
                dfs1(v);
            } else if (dfn[u] < dfn[v]) {
                cycle[u] = true;
                arr[++cnta] = u;
                val[cnta] = weight[e];
                for (int i = v; i != u; i = fromNode[i]) {
                    cycle[i] = true;
                    arr[++cnta] = i;
                    val[cnta] = fromWeight[i];
                }
            }
        }
    }

    // 迭代版：和 dfs1 完全等价
    static void dfs2(int cur) {
        stacksize = 0;
        push(cur, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = ++cntd;
                e = head[u];
            } else {
                v = to[e];
                if (status == 1 && dfn[u] < dfn[v]) {
                    cycle[u] = true;
                    arr[++cnta] = u;
                    val[cnta] = weight[e];
                    for (int i = v; i != u; i = fromNode[i]) {
                        cycle[i] = true;
                        arr[++cnta] = i;
                        val[cnta] = fromWeight[i];
                    }
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    fromNode[v] = u;
                    fromWeight[v] = weight[e];
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            }
        }
    }

    // 分树内部直径
    static void dpOnTree(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa && !cycle[v]) {
                dpOnTree(v, u);
                diameter = max(diameter, dist[u] + dist[v] + w);
                dist[u] = max(dist[u], dist[v] + w);
            }
        }
    }

    static long long compute(int root) {
        cnta = 0;
        // dfs1(root);
        dfs2(root);
        // 把环上的边权排成前缀和：sum[i] = 从环第 1 个点走到第 i 个点的距离
        sum[1] = 0;
        for (int i = 2, j = 1; j <= cnta; i++, j++) {
            sum[i] = val[j];
        }
        for (int i = cnta + 2; i <= cnta * 2; i++) {
            sum[i] = sum[i - cnta];
        }
        for (int i = 1; i <= cnta * 2; i++) {
            sum[i] += sum[i - 1];
        }
        long long ans1 = 0;
        for (int i = 1; i <= cnta; i++) {
            diameter = 0;
            dpOnTree(arr[i], 0);
            ans1 = max(ans1, diameter);
            height[i] = dist[arr[i]];
            height[i + cnta] = height[i];
        }
        // 单调队列求「跨环」的最长路：height[i] + height[j] + sum[i] - sum[j]
        long long ans2 = 0;
        int ql = 1, qr = 0;
        for (int i = 1; i <= cnta * 2; i++) {
            while (ql <= qr && que[ql] <= i - cnta) {
                ql++;
            }
            if (ql <= qr) {
                ans2 = max(ans2, height[i] + height[que[ql]] + sum[i] - sum[que[ql]]);
            }
            while (ql <= qr && height[que[qr]] - sum[que[qr]] <= height[i] - sum[i]) {
                qr--;
            }
            que[++qr] = i;
        }
        return max(ans1, ans2);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_Island1;
    cin >> C::n;
    for (int u = 1, v, w; u <= C::n; u++) {
        cin >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    long long ans = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            ans += C::compute(i);
        }
    }
    cout << ans << '\n';
    return 0;
}
#endif