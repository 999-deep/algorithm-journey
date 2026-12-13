// ============================================================
// 第 184 集 静态点分治-下 · Code01_Capital2
// 题目：首都（同 Code01_Capital1，作者给的 C++ 版）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code01_Capital1 完全一样，差别只在 getSize / dfs / main 的写法。
//   1 <= n、k <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P7215
// 原文件  ：src/class184/Code01_Capital2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Capital2.cpp -o Code01_Capital2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 首都，C++版
// 一共有n个节点，给定n-1条边，所有节点组成一棵树
// 给定长度为n的数组color，color[i]表示i号节点的颜色，颜色有k种
// 你需要在树上找到一个连通区，连通区内出现的每种颜色，在连通区外不存在
// 这样的连通区可能有多个，希望包含的颜色数量尽量少，打印(最少颜色数 - 1)的结果
// 1 <= n、k <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P7215

struct Code01_Capital2 {

    static const int MAXN = 200001;
    static const int INF = 1000000001;
    inline static int n, k;
    inline static int color[MAXN];

    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    inline static int headc[MAXN];
    inline static int nextc[MAXN];
    inline static int toc[MAXN];
    inline static int cntc;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int father[MAXN];
    inline static int nodeRoot[MAXN];

    inline static int que[MAXN];
    inline static bool nodeVis[MAXN];
    inline static bool colorVis[MAXN];

    static void addEdge(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addNode(int color, int node) {
        nextc[++cntc] = headc[color];
        toc[cntc] = node;
        headc[color] = cntc;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = headg[u]; e; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroid(int u, int fa) {
        getSize(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = headg[u]; e; e = nextg[e]) {
                int v = tog[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    static void dfs(int u, int fa, int rt) {
        father[u] = fa;
        nodeRoot[u] = rt;
        nodeVis[u] = false;
        colorVis[color[u]] = false;
        for (int e = headg[u]; e; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, rt);
            }
        }
    }

    static int calc(int u) {
        dfs(u, 0, u);
        int l = 1, r = 0;
        que[++r] = u;
        nodeVis[u] = true;
        int ans = 0;
        while (l <= r) {
            int cur = que[l++];
            if (cur != u && !nodeVis[father[cur]]) {
                que[++r] = father[cur];
                nodeVis[father[cur]] = true;
            }
            if (!colorVis[color[cur]]) {
                colorVis[color[cur]] = true;
                ans++;
                for (int e = headc[color[cur]]; e; e = nextc[e]) {
                    int v = toc[e];
                    if (nodeRoot[v] != u) {
                        return INF;
                    }
                    if (!nodeVis[v]) {
                        que[++r] = v;
                        nodeVis[v] = true;
                    }
                }
            }
        }
        return ans;
    }

    static int solve(int u) {
        vis[u] = true;
        int ans = calc(u);
        for (int e = headg[u]; e; e = nextg[e]) {
            int v = tog[e];
            if (!vis[v]) {
                ans = min(ans, solve(getCentroid(v, u)));
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_Capital2;
    cin >> C::n >> C::k;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::color[i];
        C::addNode(C::color[i], i);
    }
    int ans = C::solve(C::getCentroid(1, 0));
    cout << (ans - 1) << '\n';
    return 0;
}
#endif
