// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code04_CactusIndependentSet1
// 题目：仙人掌最大独立集 · 洛谷 P4410（带点权）/ P10779（点权全 1）
//   给定仙人掌，选一些点，要求相邻两点不能同时选，求点权最大和。
//   1 <= n <= 10^5，1 <= m <= 2*10^5。
// 题目链接：https://www.luogu.com.cn/problem/P4410
//           https://www.luogu.com.cn/problem/P10779
// 原文件  ：src/class200/Code04_CactusIndependentSet1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CactusIndependentSet1.cpp -o Code04_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           本文件是迭代版 tarjan2；环上用「两条 DP 链」分别处理选 u / 不选 u。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_CactusIndependentSet1 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;
    static const int INF = 1000000000;

    inline static int n, m;
    inline static int arr[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    // 收集环上的节点，不包含环顶
    inline static int cycle[MAXN];

    // dp[u][0] : 以 u 为头的子仙人掌中，不选 u 的最大收益
    // dp[u][1] : 以 u 为头的子仙人掌中，选 u 的最大收益
    inline static int dp[MAXN][2];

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

    // 环顶 u + 栈里 u..v 这一段，做两条链 DP
    static void dpOnCycle(int u, int v) {
        int siz = 0;
        int pop;
        do {
            pop = sta[top--];
            cycle[++siz] = pop;
        } while (pop != v);
        // 不选 u：环上第一个点选不选都行，环是「链 + 一条边」的结构
        int pre0 = dp[cycle[1]][0];
        int pre1 = dp[cycle[1]][1];
        int cur0, cur1;
        for (int i = 2; i <= siz; i++) {
            int x = cycle[i];
            cur0 = max(pre0, pre1) + dp[x][0];
            cur1 = pre0 + dp[x][1];
            pre0 = cur0;
            pre1 = cur1;
        }
        dp[u][0] += max(pre0, pre1);
        // 选 u：强制第一个点不能选，用 -INF 封死 pre1 这条路
        pre0 = dp[cycle[1]][0];
        pre1 = -INF;
        for (int i = 2; i <= siz; i++) {
            int x = cycle[i];
            cur0 = max(pre0, pre1) + dp[x][0];
            cur1 = pre0 + dp[x][1];
            pre0 = cur0;
            pre1 = cur1;
        }
        dp[u][1] += pre0;
    }

    // 递归版
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        dp[u][0] = 0;
        dp[u][1] = arr[u];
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
                    dp[u][0] += max(dp[v][0], dp[v][1]);
                    dp[u][1] += dp[v][0];
                    top--;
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
                dp[u][0] = 0;
                dp[u][1] = arr[u];
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    if (low[v] < dfn[u]) {
                        low[u] = min(low[u], low[v]);
                    } else if (low[v] > dfn[u]) {
                        // 树边（割边）：子树的信息直接合上来
                        dp[u][0] += max(dp[v][0], dp[v][1]);
                        dp[u][1] += dp[v][0];
                        top--;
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
        for (int i = 1, u, v; i <= m; i++) {
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }

        // 洛谷 P4410：读点权
        for (int i = 1; i <= n; i++) {
            cin >> arr[i];
        }

        // 洛谷 P10779：点权全 1，把这行打开、上面那个循环注释掉
        // for (int i = 1; i <= n; i++) {
        //     arr[i] = 1;
        // }

        tarjan2(1, 0);
        cout << max(dp[1][0], dp[1][1]) << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code04_CactusIndependentSet1::solve();
    return 0;
}