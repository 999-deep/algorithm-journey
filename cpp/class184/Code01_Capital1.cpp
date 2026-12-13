// ============================================================
// 第 184 集 静态点分治-下 · Code01_Capital1
// 题目：首都（找一个连通区，区内出现的每种颜色在区外不再出现，
//       求最少颜色数，输出 最少颜色数 - 1）
//   1 <= n、k <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P7215
// 原文件  ：src/class184/Code01_Capital1.java（java 版，dfs/getSize 递归改迭代）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Capital1.cpp -o Code01_Capital1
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

struct Code01_Capital1 {

    static const int MAXN = 200001;
    static const int INF = 1000000001;
    inline static int n, k;
    inline static int color[MAXN];

    // 建树的链式前向星
    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    // 颜色拥有的节点列表
    inline static int headc[MAXN];
    inline static int nextc[MAXN];
    inline static int toc[MAXN];
    inline static int cntc;

    // 点分治
    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // father[x] = y，表示x此时的父亲节点是y
    inline static int father[MAXN];
    // nodeRoot[x] = y，表示x此时的重心是y
    inline static int nodeRoot[MAXN];

    // 宽度优先遍历的队列
    inline static int que[MAXN];
    // 节点是否进过队列
    inline static bool nodeVis[MAXN];
    // 颜色是否讨论过
    inline static bool colorVis[MAXN];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stk[MAXN][4];
    inline static int u, f, rt, e;
    inline static int stacksize;

    static void push(int u, int f, int rt, int e) {
        stk[stacksize][0] = u;
        stk[stacksize][1] = f;
        stk[stacksize][2] = rt;
        stk[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stk[stacksize][0];
        f = stk[stacksize][1];
        rt = stk[stacksize][2];
        e = stk[stacksize][3];
    }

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

    // 得到子树大小递归版，java会爆栈，C++可以通过
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // 得到子树大小迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = headg[u];
            } else {
                e = nextg[e];
            }
            if (e != 0) {
                push(u, f, 0, e);
                int v = tog[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, -1);
                }
            } else {
                for (int ei = headg[u]; ei > 0; ei = nextg[ei]) {
                    int v = tog[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = headg[u]; e > 0; e = nextg[e]) {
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

    // 收集信息递归版，java会爆栈，C++可以通过
    static void dfs1(int u, int fa, int rt) {
        father[u] = fa;
        nodeRoot[u] = rt;
        nodeVis[u] = false;
        colorVis[color[u]] = false;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                dfs1(v, u, rt);
            }
        }
    }

    // 收集信息迭代版
    static void dfs2(int cur, int fa, int root) {
        stacksize = 0;
        push(cur, fa, root, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                father[u] = f;
                nodeRoot[u] = rt;
                nodeVis[u] = false;
                colorVis[color[u]] = false;
                e = headg[u];
            } else {
                e = nextg[e];
            }
            if (e != 0) {
                push(u, f, rt, e);
                int v = tog[e];
                if (v != f && !vis[v]) {
                    push(v, u, rt, -1);
                }
            }
        }
    }

    static int calc(int u) {
        // dfs1(u, 0, u);
        dfs2(u, 0, u);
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
                for (int e = headc[color[cur]]; e > 0; e = nextc[e]) {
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
        for (int e = headg[u]; e > 0; e = nextg[e]) {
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
    using C = Code01_Capital1;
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
