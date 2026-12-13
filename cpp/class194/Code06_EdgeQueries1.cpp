// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code06_EdgeQueries1
// 题目：边的查询 · CF1763F - Edge Queries
//   无向连通图，q 次询问 x y：在所有 x 到 y 的简单路径上出现过的边中，
//   有多少条边满足「删掉它之后 x 和 y 依然连通」。
//   1 <= n、m、q <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/CF1763F
//           https://codeforces.com/problemset/problem/1763/F
// 原文件  ：src/class194/Code06_EdgeQueries1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_EdgeQueries1.cpp -o Code06_EdgeQueries1
// 说明    ：答案 = x-y 圆方树路径上方点「代表的可删边数」之和，
//           用树上差分 edgeCnt 前缀和 + lca 一次查询。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code06_EdgeQueries1 {

    static const int MAXN = 200001;
    static const int MAXM = 200001;
    static const int MAXP = 20;

    inline static int n, m, q, cntn;
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head1[MAXN];
    inline static int next1[MAXM << 1];
    inline static int to1[MAXM << 1];
    inline static int cnt1;

    inline static int head2[MAXN << 1];
    inline static int next2[MAXM << 2];
    inline static int to2[MAXM << 2];
    inline static int cnt2;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int dep[MAXN << 1];
    inline static int stjump[MAXN << 1][MAXP];
    inline static int edgeCnt[MAXN << 1];

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        head2[u] = cnt2;
    }

    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    cntn++;
                    addEdge2(cntn, u);
                    addEdge2(u, cntn);
                    int pop_;
                    do {
                        pop_ = sta[top--];
                        addEdge2(cntn, pop_);
                        addEdge2(pop_, cntn);
                    } while (pop_ != v);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }

    static int getLca(int x, int y) {
        if (dep[x] < dep[y]) {
            swap(x, y);
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[x][p]] >= dep[y]) {
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return x;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        return stjump[x][0];
    }

    // 把 edgeCnt 变成「根到当前点」的前缀和
    static void dfsCnt(int u, int fa) {
        edgeCnt[u] += edgeCnt[fa];
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dfsCnt(v, u);
            }
        }
    }

    static void buildEdgeCnt() {
        // 每条原图的边，归到它所在点双的方点上
        for (int i = 1; i <= m; i++) {
            int fa = stjump[a[i]][0];
            int fb = stjump[b[i]][0];
            if (fa == fb || stjump[fa][0] == b[i]) {
                edgeCnt[fa]++;
            } else {
                edgeCnt[fb]++;
            }
        }
        // 只含一条边的点双（桥）不能删，删了就断
        for (int i = n + 1; i <= cntn; i++) {
            if (edgeCnt[i] == 1) {
                edgeCnt[i] = 0;
            }
        }
        dfsCnt(1, 0);
    }

    static int query(int x, int y) {
        int xylca = getLca(x, y);
        int lcafa = stjump[xylca][0];
        // 树上差分：x + y - lca - lca的父亲
        return edgeCnt[x] + edgeCnt[y] - edgeCnt[xylca] - edgeCnt[lcafa];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_EdgeQueries1;
    cin >> C::n >> C::m;
    C::cntn = C::n;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge1(C::a[i], C::b[i]);
        C::addEdge1(C::b[i], C::a[i]);
    }
    C::tarjan(1);
    C::dfs(1, 0);
    C::buildEdgeCnt();
    cin >> C::q;
    for (int i = 1, x, y; i <= C::q; i++) {
        cin >> x >> y;
        cout << C::query(x, y) << "\n";
    }
    return 0;
}
#endif