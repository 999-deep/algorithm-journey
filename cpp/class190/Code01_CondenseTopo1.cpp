// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code01_CondenseTopo1
// 题目：缩点结合动态规划模版题 · 洛谷 P3387 【模板】缩点
//   给定 n 个点、m 条边的有向图，每个点有非负点权；
//   重复经过一个点，点权只获得一次；
//   找到一条路径，使点权累加和最大，打印这个值。
// 题目链接：https://www.luogu.com.cn/problem/P3387
// 原文件  ：src/class190/Code01_CondenseTopo1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CondenseTopo1.cpp -o Code01
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          本文件保留 java 版的两份 DP：topo() 拓扑排序版、dpOnDAG() 直接转移版，
//          main 里默认用 dpOnDAG()，topo() 注释保留，方便对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（C++ 用同名 struct 承载静态成员）
struct Code01_CondenseTopo1 {

    static const int MAXN = 10001;
    static const int MAXM = 100001;
    inline static int n, m;

    // 点权
    inline static int arr[MAXN];
    // 原图的边表：a[i] -> b[i]
    inline static int a[MAXM];
    inline static int b[MAXM];

    // 链式前向星
    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    // tarjan
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    // tarjan 的栈
    inline static int sta[MAXN];
    inline static int top;

    // 缩点结果
    inline static int belong[MAXN];
    inline static int sum[MAXN];
    inline static int sccCnt;

    // DAG 上的拓扑排序 + dp
    inline static int indegree[MAXN];
    inline static int que[MAXN];
    inline static int dp[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // tarjan 求强连通分量，顺便把点权累加到 sum[scc] 上
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
            } else {
                // v 在栈里（belong[v] == 0）时才能用 dfn[v] 更新
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                sum[sccCnt] += arr[pop];
            } while (pop != u);
        }
    }

    // 缩点：把原图的边改成 SCC 之间的边，忽略同一 SCC 内部的边
    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 != scc2) {
                indegree[scc2]++;
                addEdge(scc1, scc2);
            }
        }
    }

    // 拓扑排序的写法：入度为 0 的 SCC 当起点，边拓扑边转移
    static int topo() {
        int l = 1, r = 0;
        for (int i = 1; i <= sccCnt; i++) {
            if (indegree[i] == 0) {
                dp[i] = sum[i];
                que[++r] = i;
            }
        }
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                dp[v] = max(dp[v], dp[u] + sum[v]);
                if (--indegree[v] == 0) {
                    que[++r] = v;
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= sccCnt; i++) {
            ans = max(ans, dp[i]);
        }
        return ans;
    }

    // 直接转移的写法：tarjan 的 SCC 编号本身就是反拓扑序，
    // 所以 sccCnt -> 1 枚举一遍就是 DAG 上的正确顺序。
    static int dpOnDAG() {
        for (int u = sccCnt; u > 0; u--) {
            if (indegree[u] == 0) {
                dp[u] = sum[u];
            }
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                dp[v] = max(dp[v], dp[u] + sum[v]);
            }
        }
        int ans = 0;
        for (int u = 1; u <= sccCnt; u++) {
            ans = max(ans, dp[u]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_CondenseTopo1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    C::condense();
    // 两种写法二选一，答案一样
    // int ans = C::topo();
    int ans = C::dpOnDAG();
    cout << ans << '\n';
    return 0;
}
#endif