// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code04_BertownRoads1
// 题目：贝尔敦道路 · 洛谷 CF118E / Codeforces 118E
//   n 个点、m 条边的连通无向图，给每条边定一个方向变成有向边，
//   要求任意两点互相可达。无解输出 0，有解输出 m 条有向边（任意顺序、任意一种方案）。
// 题目链接：https://www.luogu.com.cn/problem/CF118E
//           https://codeforces.com/problemset/problem/118/E
// 原文件  ：src/class191/Code04_BertownRoads1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_BertownRoads1.cpp -o Code04
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 贝尔敦道路
// 结论：整张图能定向成强连通 <==> 图中没有割边
// 定向方案：dfs 树边朝下（u -> v），回边朝上（深 -> 浅）
struct Code04_BertownRoads1 {

    static const int MAXN = 100001;
    static const int MAXM = 300001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    // check 为 false 表示存在割边、无解
    inline static bool check;
    inline static int ans1[MAXM];
    inline static int ans2[MAXM];
    inline static int cnta;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版：n <= 10^5，链上递归深度会到 10^5，本地会爆栈，评测机够用
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            // 树边和回边需要定向，弃边不要处理
            // 树边：dfn[v] == 0，定成 u -> v
            // 回边：dfn[v] < dfn[u]，定成 u -> v（由深指向浅）
            if (dfn[v] == 0 || dfn[v] < dfn[u]) {
                cnta++;
                ans1[cnta] = u;
                ans2[cnta] = v;
            }
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
                if (low[v] > dfn[u]) {
                    check = false; // 割边，定向后不可能强连通
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_BertownRoads1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::addEdge(a, b);
        C::addEdge(b, a);
    }
    C::check = true;
    C::tarjan(1, 0);
    if (!C::check) {
        cout << 0 << '\n';
    } else {
        for (int i = 1; i <= C::m; i++) {
            cout << C::ans1[i] << " " << C::ans2[i] << '\n';
        }
    }
    return 0;
}
#endif