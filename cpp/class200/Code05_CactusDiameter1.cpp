// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code05_CactusDiameter1
// 题目：仙人掌直径 · 洛谷 P4244
//   给定 n 个点、m 条路径（相邻两点之间有边）表示的仙人掌，
//   两点距离 = 最短路径上的边数，求任意两点距离的最大值。
//   1 <= n <= 5*10^4，边总数 <= 10^6。
// 题目链接：https://www.luogu.com.cn/problem/P4244
// 原文件  ：src/class200/Code05_CactusDiameter1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_CactusDiameter1.cpp -o Code05_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           本文件是迭代版 tarjan2；环上直径用「断环成链 + 单调队列」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_CactusDiameter1 {

    static const int MAXN = 50001;
    static const int MAXM = 1000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    // dist[u] : 以 u 为头的子仙人掌中，u 到任意点的最短路距离的最大值
    inline static int dist[MAXN];
    // 收集环中每个点的 dist，然后复制一份（断环成链）
    inline static int arr[MAXN << 1];
    // 单调队列
    inline static int que[MAXN << 1];
    // 答案
    inline static int diameter;

    // 递归改迭代需要的栈
    inline static int stau[MAXN];
    inline static int stap[MAXN];
    inline static int stas[MAXN];
    inline static int stae[MAXN];
    inline static int u, preEdge, status, e;
    inline static int stacksiz;

    static void push(int u, int preEdge, int status, int e) {
        stau[stacksiz] = u;
        stap[stacksiz] = preEdge;
        stas[stacksiz] = status;
        stae[stacksiz] = e;
        stacksiz++;
    }

    static void pop() {
        stacksiz--;
        u = stau[stacksiz];
        preEdge = stap[stacksiz];
        status = stas[stacksiz];
        e = stae[stacksiz];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 环顶 u + 栈里 u..v 这一段点：arr[1] = dist[u]，后面依次是环上的点
    static void dpOnCycle(int u, int v) {
        int siz = 0;
        arr[++siz] = dist[u];
        int pop;
        do {
            pop = sta[top--];
            arr[++siz] = dist[pop];
        } while (pop != v);
        // 复制一份接在后面，把「环」变成「长度 2*siz 的链」
        for (int i = 1; i <= siz; i++) {
            arr[i + siz] = arr[i];
        }
        int l = 1, r = 0;
        que[++r] = 1;
        for (int i = 2; i <= siz << 1; i++) {
            // 队列里只留「沿环走的距离不超过半圈」的点，保证走的是最短路
            while (l <= r && (i - que[l]) * 2 > siz) {
                l++;
            }
            diameter = max(diameter, arr[i] + i + arr[que[l]] - que[l]);
            while (l <= r && arr[que[r]] - que[r] <= arr[i] - i) {
                r--;
            }
            que[++r] = i;
        }
        // 环顶往下走的最大距离：两边取近的那一侧
        for (int i = 2; i <= siz; i++) {
            dist[u] = max(dist[u], arr[i] + min(i - 1, siz - (i - 1)));
        }
    }

    // 递归版
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v, e);
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                } else if (low[v] > dfn[u]) {
                    // 割边：跨过这条边的两条链，可以拼成一条经过 u 的路径
                    top--;
                    diameter = max(diameter, dist[u] + dist[v] + 1);
                    dist[u] = max(dist[u], dist[v] + 1);
                } else {
                    dpOnCycle(u, v);
                }
            } else if (dfn[v] < dfn[u]) {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版
    static void tarjan2(int node, int pree) {
        stacksiz = 0;
        push(node, pree, -1, -1);
        int v;
        while (stacksiz > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    if (low[v] < dfn[u]) {
                        low[u] = min(low[u], low[v]);
                    } else if (low[v] > dfn[u]) {
                        top--;
                        diameter = max(diameter, dist[u] + dist[v] + 1);
                        dist[u] = max(dist[u], dist[v] + 1);
                    } else {
                        dpOnCycle(u, v);
                    }
                } else {
                    if (dfn[v] < dfn[u]) {
                        low[u] = min(low[u], dfn[v]);
                    }
                }
                e = nxt[e];
            }
            if ((e ^ 1) == preEdge) {
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, preEdge, 0, e);
                    push(v, e, -1, -1);
                } else {
                    push(u, preEdge, 1, e);
                }
            }
        }
    }

    static void solve() {
        cin >> n >> m;
        cntg = 1;
        for (int i = 1, k, x, y; i <= m; i++) {
            cin >> k >> x;
            for (int j = 2; j <= k; j++) {
                cin >> y;
                addEdge(x, y);
                addEdge(y, x);
                x = y;
            }
        }
        tarjan2(1, 0);
        cout << diameter << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code05_CactusDiameter1::solve();
    return 0;
}