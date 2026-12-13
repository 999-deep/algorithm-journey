// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code04_Conflict1
// 题目：部落冲突 · 洛谷 P3950
//   给定一棵 n 个点的树，m 次操作：
//     C x y : x、y 相邻且未开战，现在开战，这条边不可通行（战争事件从 1 开始编号）
//     U x   : 第 x 号战争事件结束，对应边恢复可通行（保证不会重复结束）
//     Q x y : 查询 x 和 y 是否连通，打印 Yes / No
//   1 <= n、m <= 3e5
// 题目链接：https://www.luogu.com.cn/problem/P3950
// 原文件  ：src/class201/Code04_Conflict1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Conflict1.cpp -o Code04_Conflict1
// 说明    ：LCT 只维护「边在不在」，所以 up 空着；cutc 是战争编号，也是 cutx/cuty 的下标。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Conflict1 {

    static const int MAXN = 300001;

    inline static int n, m;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

    // 每个战争事件断的是哪条边
    inline static int cutx[MAXN];
    inline static int cuty[MAXN];
    inline static int cutc;

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void reverse(int x) {
        if (x != 0) {
            swap(ls[x], rs[x]);
            rev[x] = !rev[x];
        }
    }

    static void down(int x) {
        if (rev[x]) {
            reverse(ls[x]);
            reverse(rs[x]);
            rev[x] = false;
        }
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
        int siz = 0;
        sta[++siz] = x;
        for (int y = x; !isroot(y); y = fa[y]) {
            sta[++siz] = fa[y];
        }
        while (siz != 0) {
            down(sta[siz--]);
        }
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

    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            rs[x] = y;
        }
    }

    static void makeroot(int x) {
        access(x);
        splay(x);
        reverse(x);
    }

    static int findroot(int x) {
        access(x);
        splay(x);
        down(x);
        while (ls[x] != 0) {
            x = ls[x];
            down(x);
        }
        splay(x);
        return x;
    }

    static void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) {
            fa[x] = y;
        }
    }

    static void cut(int x, int y) {
        makeroot(x);
        if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
            fa[y] = rs[x] = 0;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Conflict1;
    cin >> C::n >> C::m;
    for (int i = 1, x, y; i < C::n; i++) {
        cin >> x >> y;
        C::link(x, y);
    }
    for (int i = 1, x, y; i <= C::m; i++) {
        string op;
        cin >> op;
        if (op == "C") {
            cin >> x >> y;
            C::cut(x, y);
            C::cutx[++C::cutc] = x;
            C::cuty[C::cutc] = y;
        } else if (op == "U") {
            cin >> x;
            C::link(C::cutx[x], C::cuty[x]);
        } else {
            cin >> x >> y;
            cout << (C::findroot(x) == C::findroot(y) ? "Yes" : "No") << '\n';
        }
    }
    return 0;
}
#endif