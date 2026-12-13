// ============================================================
// 第 202 集【挺难】动态树LCT · Code01_DynamicAddMul1
// 题目：动态树的加和乘 · 洛谷 P1501 [国家集训队] Tree II
//   n 个点、n-1 条边连成一棵树，每个点点权初始为 1。q 条操作：
//     + x y z   路径 x~y 上点权全加 z      (z 非负)
//     * x y z   路径 x~y 上点权全乘 z      (z 非负)
//     - x y a b 删除边 (x,y)，加入边 (a,b)，操作后仍是树
//     / x y     查询路径 x~y 上点权和，对 51061 取模
// 题目链接：https://www.luogu.com.cn/problem/P1501
// 原文件  ：src/class202/Code01_DynamicAddMul1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DynamicAddMul1.cpp -o Code01
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_DynamicAddMul1 {

    static constexpr int MAXN = 100001;
    static constexpr int MOD = 51061;

    inline static int n, q;

    // 辅助 splay（每棵 splay 就是一条实链，中序即从上到下）
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    // splay 前要先把整条祖先链的标记从上往下推干净，sta 当临时栈用
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

    inline static int siz[MAXN];       // 辅助 splay 子树的节点个数
    inline static long long arr[MAXN]; // 单点的真实点权
    inline static long long sum[MAXN]; // 子树的点权和（mod MOD）
    inline static long long mulTag[MAXN];
    inline static long long addTag[MAXN];

    static void up(int x) {
        siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
        sum[x] = (sum[ls[x]] + sum[rs[x]] + arr[x]) % MOD;
    }

    // x 是否是自己所在 splay 的根（认父不认子的那条虚边）
    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    // 0 表示 x 是左儿子，1 表示右儿子
    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void reverse(int x) {
        if (x != 0) {
            int tmp = ls[x];
            ls[x] = rs[x];
            rs[x] = tmp;
            rev[x] = !rev[x];
        }
    }

    // 把 "先乘 mul 再加 add" 这个整体标记打到 x 上
    // 顺序不能反：加法和乘法混在一起时，乘法必须能作用到已有的加法标记上
    static void effect(int x, long long mul, long long add) {
        if (x != 0) {
            arr[x] = (arr[x] * mul + add) % MOD;
            // 子树里每个点都这样变，所以和变成 sum*mul + 点数*add
            sum[x] = (sum[x] * mul + siz[x] * add) % MOD;
            mulTag[x] = mulTag[x] * mul % MOD;
            addTag[x] = (addTag[x] * mul + add) % MOD;
        }
    }

    static void down(int x) {
        if (rev[x]) {
            reverse(ls[x]);
            reverse(rs[x]);
            rev[x] = false;
        }
        if (mulTag[x] != 1 || addTag[x] != 0) {
            effect(ls[x], mulTag[x], addTag[x]);
            effect(rs[x], mulTag[x], addTag[x]);
            mulTag[x] = 1;
            addTag[x] = 0;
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
        // 注意：这里的 siz 是局部变量（栈顶指针），和上面全局的 siz[] 同名不同物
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

    // 把 x~y 这条路径拧到 y 为根的这棵 splay 上，之后 y 的子树就是整条路径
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
    // 原 java 用手写 FastReader，这里换成关同步的 cin
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_DynamicAddMul1;
    cin >> C::n >> C::q;
    for (int i = 1; i <= C::n; i++) {
        C::siz[i] = 1;
        C::arr[i] = 1;
        C::sum[i] = 1;
        C::mulTag[i] = 1;
        C::addTag[i] = 0;
    }
    for (int i = 1, x, y; i < C::n; i++) {
        cin >> x >> y;
        C::link(x, y);
    }
    string op;
    int x, y, z, a, b;
    for (int i = 1; i <= C::q; i++) {
        cin >> op;
        if (op == "+") {
            cin >> x >> y >> z;
            z %= C::MOD;
            C::split(x, y);
            C::effect(y, 1, z);
        } else if (op == "*") {
            cin >> x >> y >> z;
            z %= C::MOD;
            C::split(x, y);
            C::effect(y, z, 0);
        } else if (op == "-") {
            cin >> x >> y >> a >> b;
            C::cut(x, y);
            C::link(a, b);
        } else {
            cin >> x >> y;
            C::split(x, y);
            cout << C::sum[y] << '\n';
        }
    }
    return 0;
}
#endif