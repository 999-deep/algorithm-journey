// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code04_QTREE5_1
// 题目：QTREE5 - Query on a tree V · 洛谷 SP2939 / SPOJ QTREE5
//   一棵 n 个点的树，每个点有黑白两色，初始全黑。
//     操作 0 x : 翻转 x 的颜色
//     操作 1 x : 打印 x 到最近白点的距离，没有白点输出 -1
// 题目链接：https://www.luogu.com.cn/problem/SP2939
//           https://www.spoj.com/problems/QTREE5/
// 原文件  ：src/class204/Code04_QTREE5_1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_QTREE5_1.cpp -o Code04
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           原题卡常数，原 java 实现过不去，本 C++ 版可过（和 _2 同一逻辑）。
// 注意    ：dfs 递归深度 = 树高，链状数据约 1e5 层，本机测试用小 n。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// QTREE5：LCT 维护「实链顶点/底点到最近白点的距离」
// lm[x] 从实链深度最小端（左端）出发，rm[x] 从深度最大端（右端）出发

struct Code04_QTREE5_1 {

    static const int MAXN = 100001;

    static const int INF = 1000000001;

    inline static int n, q;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    // 节点颜色
    inline static int color[MAXN];

    // siz[x]表示以x为根的辅助splay节点数量，也就是实链节点数，不包括虚子树节点
    inline static int siz[MAXN];

    // lm[x]表示以x为根的辅助splay中，从深度最小的节点出发，也就是实链顶点，到最近白色节点的距离
    inline static int lm[MAXN];

    // rm[x]表示以x为根的辅助splay中，从深度最大的节点出发，也就是实链底点，到最近白色节点的距离
    inline static int rm[MAXN];

    // 节点x的有序表，记录每个虚儿子，各自去往下方，最近白点的距离和次数
    // 表中最小值+1，就是从x进入虚子树后，到最近白点的距离
    // java 版是 HashMap<节点, TreeMap<距离, 次数>>，这里用 multiset 等价实现
    inline static multiset<int> vir[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void insert(int x, int v) {
        vir[x].insert(v);
    }

    static void remove(int x, int v) {
        multiset<int>::iterator it = vir[x].find(v);
        if (it != vir[x].end()) {
            vir[x].erase(it);
        }
    }

    static int getmin(int x) {
        if (vir[x].empty()) {
            return INF;
        }
        return *vir[x].begin();
    }

    // 课上重点图解了决策过程
    static void up(int x) {
        siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
        int l1 = lm[ls[x]];
        int l2 = siz[ls[x]] + (color[x] == 1 ? 0 : getmin(x) + 1);
        int l3 = siz[ls[x]] + 1 + lm[rs[x]];
        lm[x] = min(l1, min(l2, l3));
        int r1 = rm[rs[x]];
        int r2 = siz[rs[x]] + (color[x] == 1 ? 0 : getmin(x) + 1);
        int r3 = siz[rs[x]] + 1 + rm[ls[x]];
        rm[x] = min(r1, min(r2, r3));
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

    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            if (rs[x] != 0) {
                insert(x, lm[rs[x]]);
            }
            if (y != 0) {
                remove(x, lm[y]);
            }
            rs[x] = y;
            up(x);
        }
    }

    static void reverseColor(int x) {
        access(x);
        splay(x);
        color[x] ^= 1;
        up(x);
    }

    static int query(int x) {
        access(x);
        splay(x);
        // access(x)之后，x是当前辅助splay中，深度最大的节点
        // 所以rm[x]就是x到最近白点的距离
        return rm[x] == INF ? -1 : rm[x];
    }

    static void dfs(int u, int f) {
        fa[u] = f;
        siz[u] = 1;
        lm[u] = rm[u] = INF;
        for (int e = head[u]; e != 0; e = nxt[e]) {
            int v = to[e];
            if (v != f) {
                dfs(v, u);
                // 初始认为不存在实链，每个v都是u的虚儿子
                insert(u, lm[v]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_QTREE5_1;
    cin >> C::n;
    C::lm[0] = C::rm[0] = C::INF;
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
            C::reverseColor(x);
        } else {
            cout << C::query(x) << '\n';
        }
    }
    return 0;
}
#endif