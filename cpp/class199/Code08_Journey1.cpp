// ============================================================
// 第 199 集【必备】基环树 · Code08_Journey1
// 题目：旅行（洛谷 P5022 普通版 / P5049 加强版）
//   图有 n 个点、m 条无向边，编号 1..n，是普通树或者基环树。
//   普通树：从 1 号点出发选不同的遍历顺序，取字典序最小的 dfs 序列。
//   基环树：可以删掉环上任意一条边变成普通树，在众多普通树的答案里
//   取字典序最小的那个。1 <= n <= 5*10^5
// 题目链接：https://www.luogu.com.cn/problem/P5022
// 题目链接：https://www.luogu.com.cn/problem/P5049
// 原文件  ：src/class199/Code08_Journey1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Journey1.cpp -o Code08
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           原 java 注释里写了：加强版卡常数，java 过不了，所以递归函数
//           也没改迭代；这里同样保留递归 path()，n=5e5 的链要加
//           -Wl,--stack=268435456。能过 P5022，P5049 请用 Code08_Journey2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code08_Journey1 {

    static const int MAXN = 500001;

    struct Edge {
        int u, v;
    };

    // 边表：先按 u 升序、同 u 再按 v 降序排，然后头插建图，
    // 这样邻接表里的出边就是 v 升序，dfs 天然走字典序最小
    static bool edgeCmp(const Edge &a, const Edge &b) {
        if (a.u != b.u) {
            return a.u < b.u;
        }
        return a.v > b.v;
    }

    inline static int n, m;
    inline static Edge arr[MAXN << 1];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;

    inline static int from[MAXN];
    inline static bool cycle[MAXN];

    inline static bool turn;
    inline static bool vis[MAXN];
    inline static int ans[MAXN];
    inline static int cnta;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void dfs(int u) {
        dfn[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                from[v] = u;
                dfs(v);
            } else if (dfn[u] < dfn[v]) {
                cycle[u] = true;
                for (int i = v; i != u; i = from[i]) {
                    cycle[i] = true;
                }
            }
        }
    }

    static void path(int u, int back) {
        vis[u] = true;
        ans[++cnta] = u;
        if (!cycle[u] || turn) {
            // u不在环上 或者 已经回过头了
            // 那么像在树上遍历即可
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (!vis[v]) {
                    path(v, n + 1);
                }
            }
            return;
        }
        // u在环上 并且 还没回过头
        // 考察最后一个儿子是否符合回头需要
        int end = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                end = v;
            }
        }
        turn = cycle[end] && end > back;
        if (turn) {
            // 回头成功：无视最后一个儿子，因为会从环的另一侧到达
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (!vis[v] && v != end) {
                    path(v, n + 1);
                }
            }
            return;
        }
        // 回头不成功
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                if (!cycle[v]) {
                    // 当前儿子v不在环上，像在树上遍历即可
                    path(v, n + 1);
                } else {
                    // 当前儿子v在环上，设置好后续的back
                    // 因为节点u最多两个环上的孩子，这个 for 最多走两次
                    int next = back;
                    for (int ne = nxt[e]; ne > 0; ne = nxt[ne]) {
                        int nv = to[ne];
                        if (!vis[nv]) {
                            next = nv;
                            break;
                        }
                    }
                    path(v, next);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_Journey1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::arr[i].u = u;
        C::arr[i].v = v;
        C::arr[i + C::m].u = v;
        C::arr[i + C::m].v = u;
    }
    sort(C::arr + 1, C::arr + C::m * 2 + 1, C::edgeCmp);
    for (int i = 1; i <= C::m * 2; i++) {
        C::addEdge(C::arr[i].u, C::arr[i].v);
    }
    C::dfs(1);
    C::path(1, C::n + 1);
    for (int i = 1; i <= C::n; i++) {
        cout << C::ans[i] << " ";
    }
    cout << '\n';
    return 0;
}
#endif