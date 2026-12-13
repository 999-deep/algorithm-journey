// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code03_CaveSurvey1
// 题目：洞穴勘测 · 洛谷 P2147 [SDOI2008] 洞穴勘测
//   n 个点、初始无边、任意时刻图是森林，m 次操作：
//     Connect x y : 加边 x-y（保证原来没有这条边）
//     Destroy x y : 删边 x-y（保证原来有这条边）
//     Query x y   : 询问 x 和 y 是否连通，打印 Yes / No
//   1 <= n <= 1e4, 1 <= m <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/P2147
// 原文件  ：src/class201/Code03_CaveSurvey1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CaveSurvey1.cpp -o Code03_CaveSurvey1
// 说明    ：只有连通性，没有路径信息，所以 up 是空的，是最干净的「动态图连通性」LCT。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_CaveSurvey1 {

    static const int MAXN = 10001;

    inline static int n, m;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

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
    using C = Code03_CaveSurvey1;
    cin >> C::n >> C::m;
    for (int i = 1, x, y; i <= C::m; i++) {
        string op;
        cin >> op >> x >> y;
        if (op == "Connect") {
            C::link(x, y);
        } else if (op == "Destroy") {
            C::cut(x, y);
        } else {
            cout << (C::findroot(x) == C::findroot(y) ? "Yes" : "No") << '\n';
        }
    }
    return 0;
}
#endif