// ============================================================
// 第 202 集【挺难】动态树LCT · Code02_Coloring1
// 题目：染色 · 洛谷 P2486 [SDOI2011] 染色
//   n 个点连成树，每点有初始颜色；连续同色算一段。
//     C x y z  ：路径 x~y 全染成颜色 z
//     Q x y    ：问路径 x~y 上有几段颜色
// 题目链接：https://www.luogu.com.cn/problem/P2486
// 原文件  ：src/class202/Code02_Coloring1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Coloring1.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
//            LCT 上维护「颜色段」：每个 splay 子树记录左端色、右端色、段数，
//            合并时看接缝处两色是否相同。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_Coloring1 {

    static constexpr int MAXN = 100001;

    inline static int n, m;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

    inline static int arr[MAXN];      // 单点颜色
    inline static int colorAns[MAXN]; // 子树颜色段数
    inline static int lcolor[MAXN];   // 子树最左（最上）端点的颜色
    inline static int rcolor[MAXN];   // 子树最右（最下）端点的颜色

    // 整棵子树被染成同一色的懒标记，0 表示没有标记（颜色值 >= 1）
    inline static int colorTag[MAXN];

    static void up(int x) {
        lcolor[x] = ls[x] == 0 ? arr[x] : lcolor[ls[x]];
        rcolor[x] = rs[x] == 0 ? arr[x] : rcolor[rs[x]];
        colorAns[x] = colorAns[ls[x]] + colorAns[rs[x]] + 1;
        // 左子树右端和本点同色 -> 接缝并成一段
        if (ls[x] != 0 && rcolor[ls[x]] == arr[x]) {
            colorAns[x]--;
        }
        // 本点和右子树左端同色 -> 接缝并成一段
        if (rs[x] != 0 && arr[x] == lcolor[rs[x]]) {
            colorAns[x]--;
        }
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    // 翻转会让左右端点互换，所以左右端色也要一起换
    static void reverse(int x) {
        if (x != 0) {
            int tmp = ls[x];
            ls[x] = rs[x];
            rs[x] = tmp;
            tmp = lcolor[x];
            lcolor[x] = rcolor[x];
            rcolor[x] = tmp;
            rev[x] = !rev[x];
        }
    }

    static void effect(int x, int c) {
        if (x != 0) {
            arr[x] = c;
            lcolor[x] = c;
            rcolor[x] = c;
            colorAns[x] = 1;
            colorTag[x] = c;
        }
    }

    static void down(int x) {
        if (rev[x]) {
            reverse(ls[x]);
            reverse(rs[x]);
            rev[x] = false;
        }
        if (colorTag[x] != 0) {
            effect(ls[x], colorTag[x]);
            effect(rs[x], colorTag[x]);
            colorTag[x] = 0;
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
        // 局部 siz 当栈顶指针用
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

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Coloring1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
        C::lcolor[i] = C::arr[i];
        C::rcolor[i] = C::arr[i];
        C::colorAns[i] = 1;
    }
    for (int i = 1, x, y; i < C::n; i++) {
        cin >> x >> y;
        C::link(x, y);
    }
    for (int i = 1, x, y, c; i <= C::m; i++) {
        string op;
        cin >> op;
        if (op == "C") {
            cin >> x >> y >> c;
            C::split(x, y);
            C::effect(y, c);
        } else {
            cin >> x >> y;
            C::split(x, y);
            cout << C::colorAns[y] << '\n';
        }
    }
    return 0;
}
#endif