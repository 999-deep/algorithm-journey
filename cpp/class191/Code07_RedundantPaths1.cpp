// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code07_RedundantPaths1
// 题目：冗余路径 · 洛谷 P2860 [USACO06JAN] Redundant Paths G
//   n 个点、m 条边的连通无向图，问至少加几条边，能让整张图变成一个边双连通分量。
// 题目链接：https://www.luogu.com.cn/problem/P2860
// 原文件  ：src/class191/Code07_RedundantPaths1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_RedundantPaths1.cpp -o Code07
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 冗余路径
// 结论：缩点成树后，答案是 (叶子数 + 1) / 2
// 每加一条边可以把两个叶子连起来，一条边最多消灭两个叶子
struct Code07_RedundantPaths1 {

    static const int MAXN = 5001;
    static const int MAXM = 10001;

    inline static int n, m;
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int ebccCnt;

    inline static int degree[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版：n <= 5000，深度最多 5000，不会爆栈，直接递归没问题
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = ebccCnt;
            } while (pop != u);
        }
    }

    // 统计缩点树的叶子：跨分量的边让两个分量各 +1 度，度为 1 的就是叶子
    static int getLeaf() {
        for (int i = 1; i <= m; i++) {
            int ebcc1 = belong[a[i]];
            int ebcc2 = belong[b[i]];
            if (ebcc1 != ebcc2) {
                degree[ebcc1]++;
                degree[ebcc2]++;
            }
        }
        int ans = 0;
        for (int i = 1; i <= ebccCnt; i++) {
            if (degree[i] == 1) {
                ans++;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_RedundantPaths1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
        C::addEdge(C::b[i], C::a[i]);
    }
    C::tarjan(1, 0);
    int leafCnt = C::getLeaf();
    // 树只有一个点（原图本身就是一个边双）时叶子数是 0，答案 0
    cout << (leafCnt + 1) / 2 << '\n';
    return 0;
}
#endif