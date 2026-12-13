// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code03_PathProblem1
// 题目：路径问题 · ABC318 G - Typical Path Problem
//   无向连通图，无重边无自环，给三个不同的点 a、b、c，
//   问是否存在一条 a 到 b 再到 c 的路径，途中不出现重复的点。
//   1 <= n、m <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/AT_abc318_g
//           https://atcoder.jp/contests/abc318/tasks/abc318_g
// 原文件  ：src/class194/Code03_PathProblem1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PathProblem1.cpp -o Code03_PathProblem1
// 说明    ：建圆方树后只需要父指针，用 check() 把 a 到 c 的树上路径往上爬，
//           看是否踩到 b 的邻居。踩到就说明 b 能插进这条路里。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_PathProblem1 {

    static const int MAXN = 200001;
    static const int MAXM = 200001;

    inline static int n, m, a, b, c, cntn;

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
    inline static int fa[MAXN << 1];
    inline static bool flag[MAXN << 1];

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

    // 递归版 tarjan 建圆方树，n = 2e5 时递归约 2e5 层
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

    // 圆方树上只要深度和父亲，不需要倍增
    static void dfs(int u, int f) {
        dep[u] = dep[f] + 1;
        fa[u] = f;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != f) {
                dfs(v, u);
            }
        }
    }

    static bool check() {
        // 把 b 的所有邻居（圆方树上）打上标记
        for (int e = head2[b]; e > 0; e = next2[e]) {
            int v = to2[e];
            flag[v] = true;
        }
        // a 和 c 一起往上爬到 lca，路上踩到 b 的邻居就成功
        while (a != c) {
            if (dep[a] < dep[c]) {
                swap(a, c);
            }
            a = fa[a];
            if (flag[a]) {
                return true;
            }
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_PathProblem1;
    cin >> C::n >> C::m >> C::a >> C::b >> C::c;
    C::cntn = C::n;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    C::tarjan(1);
    C::dfs(1, 0);
    cout << (C::check() ? "Yes" : "No") << "\n";
    return 0;
}
#endif