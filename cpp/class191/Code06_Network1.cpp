// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code06_Network1
// 题目：网络 · 清华 HDU 2460 / POJ 3694 Network
//   连通无向图，n 个点、m 条边；q 次操作，每次在 x、y 之间加一条边，
//   每次操作后输出当前图中割边的数量。多组数据，以 "0 0" 结束。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=2460
//           http://poj.org/problem?id=3694
// 原文件  ：src/class191/Code06_Network1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Network1.cpp -o Code06
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           注意：java 的方法名是 union，C++ 里 union 是关键字，
//           这里按作者 C++ 版的写法改成 Union，其余名字不动。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 网络：缩点成树 + 并查集，加边就是把树上一段路径缩成一个点
// 测试链接 : http://poj.org/problem?id=3694
struct Code06_Network1 {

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

    // 缩点后树上每个点的父亲 up、深度 dep、并查集 fa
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

    // 第一步：tarjan 求边双，belong[i] 是点 i 所在分量编号
    // 递归版：n <= 10^5，链上会爆栈，评测机（Linux）够用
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

    // 第二步：按分量重新建图，得到一棵树（原图的割边就是这棵树上的边）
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

    // 第三步：在树上 dfs 求 dep 和父亲 up，顺便初始化并查集
    // 注意 dep[0] = 0，dfs(1, 0) 让根深度为 1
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

    // 原 java 方法名叫 union，C++ 里是关键字，只能改名
    static void Union(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            // 把深的那个并到浅的下面（depth 是树上的真实深度，不是并查集的高度）
            if (dep[x] < dep[y]) {
                fa[y] = x;
            } else {
                fa[x] = y;
            }
        }
    }

    // 加边 x-y：树上 x 到 y 的路径会变成一个边双，路径上每条割边都消失
    // 用并查集让每个点只被「消灭」一次，总复杂度 O(n α(n))
    static void link(int x, int y) {
        x = find(belong[x]);
        y = find(belong[y]);
        while (x != y) {
            // 让深度大的往上爬，爬一步就少一条割边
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
    using C = Code06_Network1;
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
        // 缩点后的树有 ebccCnt 个点，割边就是 ebccCnt - 1 条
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