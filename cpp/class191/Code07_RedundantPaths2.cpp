// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code07_RedundantPaths2
// 题目：冗余路径（作者给出的 C++ 版）· 洛谷 P2860 [USACO06JAN]
//   n 个点、m 条边的连通无向图，问至少加几条边能让整张图变成边双连通。
// 题目链接：https://www.luogu.com.cn/problem/P2860
// 原文件  ：src/class191/Code07_RedundantPaths2.java（原文件内容就是注释着的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_RedundantPaths2.cpp -o Code07_2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 冗余路径，作者 C++ 版
struct Code07_RedundantPaths2 {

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
    using C = Code07_RedundantPaths2;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
        C::addEdge(C::b[i], C::a[i]);
    }
    C::tarjan(1, 0);
    int leafCnt = C::getLeaf();
    cout << (leafCnt + 1) / 2 << '\n';
    return 0;
}
#endif