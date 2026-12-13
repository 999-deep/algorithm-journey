// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code01_LCT1
// 题目：LCT 模版题 · 洛谷 P3690 【模板】动态树（LCT）
//   n 个点有点权，m 次操作：
//     0 x y : 查询 x 到 y 路径上点权的异或和（保证连通）
//     1 x y : 连边 x-y（已连通则忽略）
//     2 x y : 删边 x-y（不存在直接边则忽略）
//     3 x y : 把 x 的点权改成 y
//   1 <= n <= 1e5, 1 <= m <= 3e5
// 题目链接：https://www.luogu.com.cn/problem/P3690
// 原文件  ：src/class201/Code01_LCT1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LCT1.cpp -o Code01_LCT1
// 说明    ：ACM 模式，整份文件直接交；原 java 要求把主类名改成 Main，C++ 无此要求。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（java 版：数组 + 静态方法）
struct Code01_LCT1 {

    static const int MAXN = 100001;

    inline static int n, m;

    inline static int arr[MAXN];

    // 既保存辅助 splay 内的父节点
    // 也保存沿虚边向上跳到的原树父节点，认父不认子
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    // 翻转操作的懒更新标记
    inline static bool rev[MAXN];

    // 提根之前，先处理沿途的翻转标记，准备一个栈记录沿途节点
    inline static int sta[MAXN];

    // 本题需要异或和
    inline static int xorsum[MAXN];

    // 不同题目实现不同的 up 方法
    static void up(int x) {
        xorsum[x] = xorsum[ls[x]] ^ xorsum[rs[x]] ^ arr[x];
    }

    // 判断节点 x 是不是辅助 splay 的顶部节点
    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    // x 不是辅助 splay 的顶部节点才能调用，返回 x 是其父的哪侧儿子
    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    // 翻转以 x 为根的辅助 splay，交换左右儿子，打上翻转标记
    static void reverse(int x) {
        if (x != 0) {
            swap(ls[x], rs[x]);
            rev[x] = !rev[x];
        }
    }

    // 处理翻转懒更新
    static void down(int x) {
        if (rev[x]) {
            reverse(ls[x]);
            reverse(rs[x]);
            rev[x] = false;
        }
    }

    // x 向上旋转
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

    // x 提到辅助 splay 的顶部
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

    // 打通当前原树根到 x 的路径，使其成为一条实链
    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            rs[x] = y;
            up(x);
        }
    }

    // 让 x 变成原树的根，不改变连通方式
    static void makeroot(int x) {
        access(x);
        splay(x);
        reverse(x);
    }

    // 建立根到 x 的实链，根变成辅助 splay 的顶，返回 x 所在原树的根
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

    // 点 x 到点 y 的路径暴露出来，组成一棵以 y 为顶部的辅助 splay
    static void split(int x, int y) {
        makeroot(x);
        access(y);
        splay(y);
    }

    // 原树中连接 x 和 y，如果原本连通则忽略
    static void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) {
            fa[x] = y;
        }
    }

    // 原树中切断 x 和 y 之间的直接边，没有直接边则忽略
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
    using C = Code01_LCT1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
        C::xorsum[i] = C::arr[i];
    }
    for (int i = 1, op, x, y; i <= C::m; i++) {
        cin >> op >> x >> y;
        if (op == 0) {
            C::split(x, y);
            cout << C::xorsum[y] << '\n';
        } else if (op == 1) {
            C::link(x, y);
        } else if (op == 2) {
            C::cut(x, y);
        } else {
            C::splay(x);
            C::arr[x] = y;
            C::up(x);
        }
    }
    return 0;
}
#endif