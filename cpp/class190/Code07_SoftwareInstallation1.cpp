// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code07_SoftwareInstallation1
// 题目：软件安装 · 洛谷 P2515 [HAOI2010] 软件安装
//   n 个物品，背包容量 m；每个物品有重量 w、收益 v、最多一个依赖 depend。
//   不装依赖就不能装当前物品；循环依赖的一批物品要么一起装、要么都不装。
//   求最大收益。0 <= n <= 100，0 <= m <= 500。
// 题目链接：https://www.luogu.com.cn/problem/P2515
// 原文件  ：src/class190/Code07_SoftwareInstallation1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_SoftwareInstallation1.cpp -o Code07
// 说明    ：依赖关系是「每个点最多一条出边（指向依赖）」，
//          先 tarjan 把循环依赖缩成一个物品，再连虚拟根 0 变成树，
//          跑讲解079 的「树上背包最优解」：按 dfs 序做，子树是一段连续区间。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code07_SoftwareInstallation1 {

    static const int MAXN = 301;
    static const int MAXM = 601;
    inline static int n, m;
    inline static int w[MAXN];
    inline static int v[MAXN];
    inline static int depend[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int wsum[MAXN];
    inline static int vsum[MAXN];
    inline static int sccCnt;

    inline static int indegree[MAXN];

    // 树上背包最优解，来自讲解079，题目5
    inline static int siz[MAXN];
    inline static int weight[MAXN];
    inline static int value[MAXN];
    inline static int dfnCnt;
    inline static int dp[MAXN][MAXM];

    static void addEdge(int aa, int bb) {
        nxt[++cntg] = head[aa];
        to[cntg] = bb;
        head[aa] = cntg;
    }

    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int vv = to[e];
            if (dfn[vv] == 0) {
                tarjan(vv);
                low[u] = min(low[u], low[vv]);
            } else {
                if (belong[vv] == 0) {
                    low[u] = min(low[u], dfn[vv]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                wsum[sccCnt] += w[pop];
                vsum[sccCnt] += v[pop];
            } while (pop != u);
        }
    }

    // 缩点后按「依赖 -> 被依赖」连边，入度为 0 的挂到虚拟根 0 上，形成一棵树
    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= n; i++) {
            if (depend[i] > 0) {
                int scc1 = belong[depend[i]];
                int scc2 = belong[i];
                if (scc1 != scc2) {
                    indegree[scc2]++;
                    addEdge(scc1, scc2);
                }
            }
        }
        for (int i = 1; i <= sccCnt; i++) {
            if (indegree[i] == 0) {
                addEdge(0, i);
            }
        }
    }

    // 缩点后的树，每个节点重新分配 dfn 序号（先根遍历，子树 = 连续区间）
    static int dfs(int u) {
        int i = ++dfnCnt;
        siz[i] = 1;
        weight[i] = wsum[u];
        value[i] = vsum[u];
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int vv = to[e];
            siz[i] += dfs(vv);
        }
        return siz[i];
    }

    // 树上 01 背包最优解：dp[i][j] = 考虑 dfs 序 i 号点开始的子树，容量 j 的最大收益
    static int knapsackOnTree() {
        dfs(0);
        for (int i = dfnCnt; i >= 2; i--) {
            for (int j = 1; j <= m; j++) {
                // 不选 i：整棵子树跳过
                dp[i][j] = dp[i + siz[i]][j];
                // 选 i：先扣掉 i 的重量，剩下的容量留给儿子
                if (j - weight[i] >= 0) {
                    dp[i][j] = max(dp[i][j], value[i] + dp[i + 1][j - weight[i]]);
                }
            }
        }
        return dp[2][m];
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_SoftwareInstallation1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::w[i];
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::v[i];
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::depend[i];
        if (C::depend[i] > 0) {
            C::addEdge(C::depend[i], i);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    C::condense();
    int ans = C::knapsackOnTree();
    cout << ans << '\n';
    return 0;
}
#endif