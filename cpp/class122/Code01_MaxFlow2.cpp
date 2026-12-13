// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code01_MaxFlow2
// 题目：树上点差分模版(迭代版)  P3128 [USACO17DEC] Max Flow
//   有n个节点形成一棵树，一开始所有点权都是0
//   给定很多操作，每个操作(a,b)表示从a到b路径上所有点的点权增加1
//   所有操作完成后，返回树上的最大点权
// 题目链接：https://www.luogu.com.cn/problem/P3128
// 原文件  ：src/class122/Code01_MaxFlow2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaxFlow2.cpp -o Code01_MaxFlow2
// 说明    ：提交洛谷时请把类名改成 "Main"，可以通过所有用例
//           和 Code01_MaxFlow1 逻辑完全相同，只把两个 dfs 改成迭代版
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MaxFlow2 {

    inline static int MAXN = 50001;

    inline static int LIMIT = 16;

    inline static int power;

    static int log2(int n) {
        int ans = 0;
        while ((1 << ans) <= (n >> 1)) {
            ans++;
        }
        return ans;
    }

    inline static int num[50001];

    inline static int head[50001];

    inline static int next[50001 << 1];

    inline static int to[50001 << 1];

    inline static int cnt;

    inline static int deep[50001];

    inline static int stjump[50001][16];

    static void build(int n) {
        power = log2(n);
        fill(num + 1, num + n + 1, 0);
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    // dfs1方法的递归版改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    inline static int ufe[50001][3];

    inline static int stackSize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stackSize][0] = u;
        ufe[stackSize][1] = f;
        ufe[stackSize][2] = e;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufe[stackSize][0];
        f = ufe[stackSize][1];
        e = ufe[stackSize][2];
    }

    static void dfs1(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                deep[u] = deep[f] + 1;
                stjump[u][0] = f;
                for (int p = 1; p <= power; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            }
        }
    }

    static int lca(int a, int b) {
        if (deep[a] < deep[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        for (int p = power; p >= 0; p--) {
            if (deep[stjump[a][p]] >= deep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = power; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    // dfs2方法的递归版改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static void dfs2(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            } else {
                for (int e = head[u], v; e != 0; e = next[e]) {
                    v = to[e];
                    if (v != f) {
                        num[u] += num[v];
                    }
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n;
    Code01_MaxFlow2::build(n);
    cin >> m;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        Code01_MaxFlow2::addEdge(u, v);
        Code01_MaxFlow2::addEdge(v, u);
    }
    Code01_MaxFlow2::dfs1(1);
    for (int i = 1, u, v, lca, lcafather; i <= m; i++) {
        cin >> u >> v;
        lca = Code01_MaxFlow2::lca(u, v);
        lcafather = Code01_MaxFlow2::stjump[lca][0];
        Code01_MaxFlow2::num[u]++;
        Code01_MaxFlow2::num[v]++;
        Code01_MaxFlow2::num[lca]--;
        Code01_MaxFlow2::num[lcafather]--;
    }
    Code01_MaxFlow2::dfs2(1);
    int max = 0;
    for (int i = 1; i <= n; i++) {
        max = std::max(max, Code01_MaxFlow2::num[i]);
    }
    cout << max << '\n';
    return 0;
}
#endif