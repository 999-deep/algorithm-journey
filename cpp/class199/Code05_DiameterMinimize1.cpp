// ============================================================
// 第 199 集【必备】基环树 · Code05_DiameterMinimize1
// 题目：树直径最小化 · 王国道路（CF835F）/ 快餐店（洛谷 P1399）
//   图有 n 个点、n 条无向边，带边权，是一棵基环树。
//   可以任意删掉环上的一条边让它变成树，希望剩下的树直径最小。
//   CF835F 直接输出这个最小直径；P1399 输出它 / 2，保留一位小数。
//   1 <= n <= 2*10^5，1 <= 边权 <= 10^9
// 题目链接：https://codeforces.com/problemset/problem/835/F
// 题目链接：https://www.luogu.com.cn/problem/P1399
// 原文件  ：src/class199/Code05_DiameterMinimize1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DiameterMinimize1.cpp -o Code05
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           找环 dfs 有递归版 dfs1 和手写栈版 dfs2 两份，compute() 调
//           迭代版；dpOnTree（求环上每个点往下伸的最大深度）仍是递归，
//           分树最坏 n 深，按课程要求保留原写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_DiameterMinimize1 {

    static const int MAXN = 200001;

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
    // 环上点按顺序排：arr[1..cnta]，val[i] 是 arr[i] -> arr[i+1] 的边权
    inline static int arr[MAXN];
    inline static int val[MAXN];
    inline static int cnta;

    inline static long long dist[MAXN];
    inline static long long diameter;

    // height[i] = 环上第 i 个点往下（不进环）伸出的最大深度
    inline static long long height[MAXN];

    inline static long long preMax[MAXN];
    inline static long long preDiameter[MAXN];

    inline static long long sufMax[MAXN];
    inline static long long sufDiameter[MAXN];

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

    // 递归版：找环，边权按环的顺序放进 val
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

    // 分树上的直径：dist[u] = u 往下伸出的最大距离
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

    // 环上的答案：断掉环上第 i 条边，直径要么在分树里(ans1)，要么跨环
    static long long dpOnCycle() {
        long long best = 0;
        long long sum = 0;
        for (int i = 1; i <= cnta; i++) {
            preMax[i] = max(preMax[i - 1], height[i] + sum);
            preDiameter[i] = max(preDiameter[i - 1], sum + height[i] + best);
            best = max(best, height[i] - sum);
            sum += val[i];
        }
        sufMax[cnta] = height[cnta] + val[cnta];
        sufDiameter[cnta] = height[cnta];
        best = height[cnta] - val[cnta];
        sum = val[cnta] + val[cnta - 1];
        for (int i = cnta - 1; i >= 1; i--) {
            sufMax[i] = max(sufMax[i + 1], height[i] + sum);
            sufDiameter[i] = max(sufDiameter[i + 1], sum + height[i] + best);
            best = max(best, height[i] - sum);
            sum += val[i - 1];
        }
        long long ans = LLONG_MAX;
        for (int i = 1; i < cnta; i++) {
            ans = min(ans, max(preMax[i] + sufMax[i + 1], max(preDiameter[i], sufDiameter[i + 1])));
        }
        ans = min(ans, preDiameter[cnta]);
        return ans;
    }

    static long long compute() {
        // dfs1(1);
        dfs2(1);
        long long ans1 = 0;
        for (int i = 1; i <= cnta; i++) {
            diameter = 0;
            dpOnTree(arr[i], 0);
            ans1 = max(ans1, diameter);
            height[i] = dist[arr[i]];
        }
        long long ans2 = dpOnCycle();
        return max(ans1, ans2);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_DiameterMinimize1;
    cin >> C::n;
    for (int i = 1, u, v, w; i <= C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    long long ans = C::compute();

    // 王国道路，CF835F，使用如下打印
    cout << ans << '\n';

    // 快餐店，洛谷P1399，使用如下打印
    // printf("%.1f\n", (double) ans / 2.0);
    return 0;
}
#endif