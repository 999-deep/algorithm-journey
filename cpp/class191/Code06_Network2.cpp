// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code06_Network2
// 题目：网络（作者给出的 C++ 版）· 清华 HDU 2460 / POJ 3694
//   连通无向图，q 次加边，每次输出当前割边数量。多组数据，以 "0 0" 结束。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=2460
//           http://poj.org/problem?id=3694
// 原文件  ：src/class191/Code06_Network2.java（原文件内容就是注释着的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Network2.cpp -o Code06_2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           作者 C++ 版里把 java 的 union 方法改名为 Union（union 是 C++ 关键字）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 网络，作者 C++ 版
struct Code06_Network2 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;

    inline static int t, n, m, q;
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

    inline static int up[MAXN];
    inline static int dep[MAXN];
    inline static int fa[MAXN];

    static void prepare() {
        cntg = 1;
        cntd = top = ebccCnt = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = dfn[i] = low[i] = 0;
        }
    }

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

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= ebccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int ebcc1 = belong[a[i]];
            int ebcc2 = belong[b[i]];
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2);
                addEdge(ebcc2, ebcc1);
            }
        }
    }

    static void dfs(int u, int f) {
        dep[u] = dep[f] + 1;
        up[u] = f;
        fa[u] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != f) {
                dfs(v, u);
            }
        }
    }

    static int find(int i) {
        if (i != fa[i]) {
            fa[i] = find(fa[i]);
        }
        return fa[i];
    }

    static void Union(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            if (dep[x] < dep[y]) {
                fa[y] = x;
            } else {
                fa[x] = y;
            }
        }
    }

    static void link(int x, int y) {
        x = find(belong[x]);
        y = find(belong[y]);
        while (x != y) {
            if (dep[x] >= dep[y]) {
                Union(x, up[x]);
                x = find(x);
            } else {
                Union(y, up[y]);
                y = find(y);
            }
            ebccCnt--;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_Network2;
    C::t = 0;
    cin >> C::n >> C::m;
    while (C::n != 0 || C::m != 0) {
        C::prepare();
        for (int i = 1; i <= C::m; i++) {
            cin >> C::a[i] >> C::b[i];
            C::addEdge(C::a[i], C::b[i]);
            C::addEdge(C::b[i], C::a[i]);
        }
        C::tarjan(1, 0);
        C::condense();
        C::dfs(1, 0);
        cout << "Case " << (++C::t) << ":\n";
        cin >> C::q;
        for (int i = 1, x, y; i <= C::q; i++) {
            cin >> x >> y;
            C::link(x, y);
            cout << C::ebccCnt - 1 << '\n';
        }
        cout << '\n';
        cin >> C::n >> C::m;
    }
    return 0;
}
#endif