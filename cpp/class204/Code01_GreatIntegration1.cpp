// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code01_GreatIntegration1
// 题目：大融合 · 洛谷 P4219
//   初始 n 个孤立点，q 条操作：
//     A x y : 在 x、y 之间连一条边（保证此前 x、y 不连通）
//     Q x y : 打印 x、y 之间这条边的负载 = 两侧连通块大小之积
// 题目链接：https://www.luogu.com.cn/problem/P4219
// 原文件  ：src/class204/Code01_GreatIntegration1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GreatIntegration1.cpp -o Code01
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 大融合：LCT 维护虚子树大小
// 一共有n个点，一共有q条操作，每条操作是如下两种类型中的一种
// 操作 A x y : 点x和点y之间连一条边，保证之前x和y是不连通的
// 操作 Q x y : 打印点x和点y之间这条边的负载，保证x和y之间有一条边
// 边负载定义为，这条边两侧端点各自连通区大小的乘积
// 1 <= n、q <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4219
// 保留原 Java 类名（C++ 用同名 struct）

struct Code01_GreatIntegration1 {

    static const int MAXN = 100001;

    inline static int n, q;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // vir[x]表示x所有虚子树的大小总和
    inline static int vir[MAXN];

    // sum[x]表示以x为根的辅助splay中，汇总所有节点的数量
    // 包括x自己、x的所有虚子树大小、左右儿子的贡献
    inline static int sum[MAXN];

    // 汇总贡献
    static void up(int x) {
        sum[x] = sum[ls[x]] + sum[rs[x]] + vir[x] + 1;
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    // 原 java 里的 reverse，C++ 侧保留同名（结构体内不会和 std::reverse 打架）
    static void reverse(int x) {
        if (x != 0) {
            int tmp = ls[x];
            ls[x] = rs[x];
            rs[x] = tmp;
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

    // 原右儿子由实儿子变成虚儿子，加入贡献
    // 新右儿子由虚儿子变成实儿子，删除贡献
    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            vir[x] += sum[rs[x]];
            vir[x] -= sum[y];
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

    // 连接x和y，x和y成为各自树的头，然后x作为y的虚儿子
    static void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) {
            access(y);
            splay(y);
            fa[x] = y;
            vir[y] += sum[x];
            up(y);
        }
    }

    // cut方法和lct模版代码完全一样，但是注意
    // 判断x和y之间是否存在直接边，如果判定成立
    // 此时x和y之间的边已经是实边，所以删除该边不需要修改vir
    static void cut(int x, int y) {
        makeroot(x);
        if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
            fa[y] = rs[x] = 0;
            up(x);
        }
    }

    // 临时删除询问边
    // 将两个端点分别作为各自原树的根，得到各自连通块的大小
    // 然后恢复询问边
    static long long query(int x, int y) {
        cut(x, y);
        makeroot(x);
        int sizx = sum[x];
        makeroot(y);
        int sizy = sum[y];
        link(x, y);
        return 1LL * sizx * sizy;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_GreatIntegration1;
    cin >> C::n >> C::q;
    for (int i = 1; i <= C::n; i++) {
        C::sum[i] = 1;
    }
    for (int i = 1; i <= C::q; i++) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'A') {
            C::link(x, y);
        } else {
            cout << C::query(x, y) << '\n';
        }
    }
    return 0;
}
#endif