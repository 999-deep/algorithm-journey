// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code06_Bounce1
// 题目：弹飞绵羊 · 洛谷 P3203 [HNOI2010] 弹飞绵羊
//   n 个装置编号 0~n-1 排成一行，每个装置有弹力 f：
//     从 i 号装置会跳到 i+f[i]，若下标 >= n 则被弹飞。
//   m 次操作：
//     1 x   : 查询从 x 出发跳几次被弹飞
//     2 x y : 把 x 的弹力改成 y
//   1 <= n <= 2e5, 1 <= m <= 1e5
// 题目链接：https://www.luogu.com.cn/problem/P3203
// 原文件  ：src/class201/Code06_Bounce1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Bounce1.cpp -o Code06_Bounce1
// 说明    ：造一个虚拟点 n+1 表示「被弹飞」，路径上点数 - 1 就是跳的次数；
//           up 维护的是辅助 splay 的节点个数 siz。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_Bounce1 {

    static const int MAXN = 200002;

    inline static int n, m;

    inline static int force[MAXN];

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

    // 节点数量
    inline static int siz[MAXN];

    static void up(int x) {
        siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
    }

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
        up(f);
        up(x);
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
            up(x);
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

    static void split(int x, int y) {
        makeroot(x);
        access(y);
        splay(y);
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
            up(x);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_Bounce1;
    cin >> C::n;
    for (int x = 1; x <= C::n + 1; x++) {
        C::siz[x] = 1;
    }
    for (int x = 1; x <= C::n; x++) {
        cin >> C::force[x];
        C::link(x, min(x + C::force[x], C::n + 1));
    }
    cin >> C::m;
    for (int i = 1, op, x, y; i <= C::m; i++) {
        cin >> op >> x;
        x++;
        if (op == 1) {
            C::split(x, C::n + 1);
            cout << C::siz[C::n + 1] - 1 << '\n';
        } else {
            cin >> y;
            C::cut(x, min(x + C::force[x], C::n + 1));
            C::force[x] = y;
            C::link(x, min(x + C::force[x], C::n + 1));
        }
    }
    return 0;
}
#endif