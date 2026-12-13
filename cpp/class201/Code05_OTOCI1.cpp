// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code05_OTOCI1
// 题目：群岛 · 洛谷 P4312 [COCI2009] OTOCI
//   n 个点有点权，初始无边，m 次操作：
//     bridge x y    : 已连通打印 no；否则打印 yes 并加边
//     penguins x y  : 把 x 的点权改成 y
//     excursion x y : 不连通打印 impossible；否则打印 x 到 y 路径上的点权和
//   1 <= n <= 3e4, 1 <= m <= 3e5
// 题目链接：https://www.luogu.com.cn/problem/P4312
// 原文件  ：src/class201/Code05_OTOCI1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_OTOCI1.cpp -o Code05_OTOCI1
// 说明    ：路径信息是「和」，up 汇总 sum；主函数里没有删除操作，所以 cut 是备用的。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_OTOCI1 {

    static const int MAXN = 30001;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

    // 点权和
    inline static int sum[MAXN];

    // 汇总点权和
    static void up(int x) {
        sum[x] = sum[ls[x]] + sum[rs[x]] + arr[x];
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
    using C = Code05_OTOCI1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
        C::sum[i] = C::arr[i];
    }
    cin >> C::m;
    string op;
    int x, y;
    for (int i = 1; i <= C::m; i++) {
        cin >> op >> x >> y;
        if (op == "bridge") {
            if (C::findroot(x) == C::findroot(y)) {
                cout << "no" << '\n';
            } else {
                cout << "yes" << '\n';
                C::link(x, y);
            }
        } else if (op == "penguins") {
            C::splay(x);
            C::arr[x] = y;
            C::up(x);
        } else {
            if (C::findroot(x) != C::findroot(y)) {
                cout << "impossible" << '\n';
            } else {
                C::split(x, y);
                cout << C::sum[y] << '\n';
            }
        }
    }
    return 0;
}
#endif