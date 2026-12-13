// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code02_QTREE6_1
// 题目：QTREE6 - Query on a tree VI · 洛谷 SP16549 / SPOJ QTREE6
//   一棵 n 个点的树，每个点有黑白两色，初始全黑。
//     操作 0 x : 打印 x 所在的同色连通块大小
//     操作 1 x : 翻转 x 的颜色
// 题目链接：https://www.luogu.com.cn/problem/SP16549
//           https://www.spoj.com/problems/QTREE6/
// 原文件  ：src/class204/Code02_QTREE6_1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_QTREE6_1.cpp -o Code02
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// 注意    ：dfs 是递归，n 到 1e5 时链状数据递归约 1e5 层，本机测试请
//           用较小的 n（原 java 也是递归，这里不擅自改迭代）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// QTREE6：两套颜色森林共用一套 LCT 数组，各自独立
// 节点x的黑状态是x，白状态是x+n，同一个时刻只有一个状态有效
// 每个状态节点有固定父亲（parent），原树形态不变

struct Code02_QTREE6_1 {

    static const int MAXN = 200001;

    inline static int n, q;

    // 原树
    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    // 节点x有黑白两个状态，x是黑状态，x+n是白状态
    // 两套颜色的森林共用一套LCT，彼此独立
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    // 原树固定以1为根，每个状态节点都有同一颜色系统中的固定父亲
    // parent[x]表示黑色状态节点x的固定父亲
    // parent[x+n]表示白色状态节点x+n的固定父亲
    inline static int parent[MAXN];

    // 节点x有黑白两个状态，分别是x和x+n，有效状态只有一个
    inline static int val[MAXN];

    // vir[x]表示状态节点x的虚子树的点权累加和
    inline static int vir[MAXN];

    // sum[x]表示以x为根的辅助splay中，汇总所有点权累加和
    // 包括x自己的贡献、x的所有虚子树的贡献、左右儿子的贡献
    inline static int sum[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void up(int x) {
        sum[x] = sum[ls[x]] + sum[rs[x]] + vir[x] + val[x];
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void rotate(int x) {
        int f = fa[x], g = fa[f];
        if (lr(x) == 0) {
            ls[f] = rs[x];
            if (ls[f] != 0) {
                fa[ls[f]] = f;
            }
            rs[x] = f;
        } else {
            rs[f] = ls[x];
            if (rs[f] != 0) {
                fa[rs[f]] = f;
            }
            ls[x] = f;
        }
        if (!isroot(f)) {
            if (lr(f) == 0) {
                ls[g] = x;
            } else {
                rs[g] = x;
            }
        }
        fa[f] = x;
        fa[x] = g;
        up(f);
        up(x);
    }

    static void splay(int x) {
        while (!isroot(x)) {
            int f = fa[x];
            if (!isroot(f)) {
                if (lr(x) == lr(f)) {
                    rotate(f);
                } else {
                    rotate(x);
                }
            }
            rotate(x);
        }
        up(x);
    }

    // 注意修正虚子树贡献
    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            vir[x] += sum[rs[x]];
            vir[x] -= sum[y];
            rs[x] = y;
            up(x);
        }
    }

    static int findroot(int x) {
        access(x);
        splay(x);
        while (ls[x] != 0) {
            x = ls[x];
        }
        splay(x);
        return x;
    }

    // 原树形态固定，连接父边(x, f)，x是子，f是父
    // 连接后x作为f的虚儿子
    static void link(int x, int f) {
        if (f == 0) {
            return;
        }
        access(f);
        splay(f);
        splay(x);
        fa[x] = f;
        vir[f] += sum[x];
        up(f);
    }

    // 原树形态固定，删除父边(x, f)，x是子，f是父
    static void cut(int x, int f) {
        access(x);
        splay(x);
        if (f != 0) {
            int left = ls[x];
            fa[left] = 0;
            ls[x] = 0;
            up(x);
        }
    }

    static int query(int x) {
        // 得到x的状态xs，顶部节点的状态ys
        int xs = val[x] == 1 ? x : x + n;
        int ys = findroot(xs);
        // 如果顶部节点和x同色，返回整体sum，如果不同色，返回右儿子sum
        return val[ys] == 1 ? sum[ys] : sum[rs[ys]];
    }

    static void reverseColor(int x) {
        int pre = val[x] == 1 ? x : x + n;
        int cur = pre <= n ? pre + n : pre - n;
        // 老颜色的lct中要断边，新颜色的lct中要连边
        cut(pre, parent[pre]);
        val[pre] = 0;
        val[cur] = 1;
        link(cur, parent[cur]);
    }

    // 递归深度 = 树高，链状树会到 1e5 层
    static void dfs(int u, int f) {
        // 黑白的两个状态节点，各自记录父亲
        if (f != 0) {
            parent[u] = f;
            parent[u + n] = f + n;
        }
        // 节点初始都是黑色，黑色状态点才有贡献
        val[u] = sum[u] = 1;
        for (int e = head[u]; e != 0; e = nxt[e]) {
            int v = to[e];
            if (v != f) {
                dfs(v, u);
                link(v, u);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_QTREE6_1;
    cin >> C::n;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::dfs(1, 0);
    cin >> C::q;
    for (int i = 1, op, x; i <= C::q; i++) {
        cin >> op >> x;
        if (op == 0) {
            cout << C::query(x) << '\n';
        } else {
            C::reverseColor(x);
        }
    }
    return 0;
}
#endif