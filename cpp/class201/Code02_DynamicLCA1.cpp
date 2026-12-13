// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code02_DynamicLCA1
// 题目：动态树 LCA · 洛谷 SP8791 / SPOJ DYNALCA
//   初始 n 个点各自是一棵单点有根树，m 次操作：
//     link x y : 让 x 成为 y 的儿子（保证 x 是所在树的根、x 与 y 不连通）
//     cut x    : 删掉 x 与它父亲之间的边（保证 x 不是根）
//     lca x y  : 查询 x 和 y 的最近公共祖先（保证同树）
//   1 <= n、m <= 1e5
// 题目链接：https://www.luogu.com.cn/problem/SP8791
// 原文件  ：src/class201/Code02_DynamicLCA1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DynamicLCA1.cpp -o Code02_DynamicLCA1
// 说明    ：这一题只 link / cut 到父亲，不 makeroot，所以全场没有翻转标记，是 LCT 最瘦的一版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DynamicLCA1 {

    static const int MAXN = 100001;

    inline static int n, m;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];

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
    }

    // 返回最后一次接上的点
    static int access(int x) {
        int ans = 0;
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            rs[x] = y;
            ans = x;
        }
        return ans;
    }

    // 让 x 成为 y 的孩子，保证 x 是所在树的根，并且 x 和 y 不连通
    static void makeson(int x, int y) {
        access(x);
        splay(x);
        fa[x] = y;
    }

    // 切断 x 和原树父亲之间的边，保证 x 不是根
    static void cutfa(int x) {
        access(x);
        splay(x);
        fa[ls[x]] = 0;
        ls[x] = 0;
    }

    // 第二次的返回值就是 lca
    static int lca(int x, int y) {
        if (x == y) {
            return x;
        }
        access(x);
        return access(y);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_DynamicLCA1;
    cin >> C::n >> C::m;
    for (int i = 1, x, y; i <= C::m; i++) {
        string op;
        cin >> op;
        if (op == "link") {
            cin >> x >> y;
            C::makeson(x, y);
        } else if (op == "cut") {
            cin >> x;
            C::cutfa(x);
        } else {
            cin >> x >> y;
            cout << C::lca(x, y) << '\n';
        }
    }
    return 0;
}
#endif