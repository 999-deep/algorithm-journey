// ============================================================
// 第 202 集【挺难】动态树LCT · Code06_Running1
// 题目：长跑 · 洛谷 P10658 [国家集训队] 长跑
//   初始 n 个孤立点，每点有点权。m 条操作：
//     1 x y  加无向边 (x,y)
//     2 x y  把点 x 的点权改成 y
//     3 x y  给每条边临时定方向，问 x 走到 y 最多能收集多少点权
//            （重复经过只算一次），不连通输出 -1；方向只影响本次询问
// 题目链接：https://www.luogu.com.cn/problem/P10658
// 原文件  ：src/class202/Code06_Running1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Running1.cpp -o Code06
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
//            边双内的点一定可以全部收齐（环上怎么定方向都走得通），
//            所以先边双缩点，缩完是一片森林，答案就是两点路径上的点权和。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code06_Running1 {

    static constexpr int MAXN = 200001;

    inline static int n, m;

    // 边双缩点并查集
    inline static int father[MAXN];

    // 辅助 splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // 单点的点权
    inline static long long arr[MAXN];

    // sum[x]：x 代表的边双连通分量里，所有点的点权和
    inline static long long sum[MAXN];

    // sumOfSum[x]：以 x 为根的辅助 splay 的点权和，也就是整条实链的点权和
    inline static long long sumOfSum[MAXN];

    static int find(int x) {
        if (x != father[x]) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    static void up(int x) {
        sumOfSum[x] = sumOfSum[ls[x]] + sumOfSum[rs[x]] + sum[x];
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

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
        x = find(x);
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            rs[x] = y;
            up(x);
            fa[x] = find(fa[x]);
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

    // 把 splay 里所有点缩到 root，点权累加过去
    static void condense(int x, int root) {
        if (x != 0) {
            father[x] = root;
            sum[root] += sum[x];
            condense(ls[x], root);
            condense(rs[x], root);
        }
    }

    // 不连通就连边，连通说明成环，缩成一个边双
    static void link(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) {
            return;
        }
        makeroot(x);
        if (findroot(y) != x) {
            fa[x] = y;
        } else {
            condense(rs[x], x);
            rs[x] = 0;
            up(x);
        }
    }

    // 修改点权：增量只作用在它所在的那个边双上
    static void update(int x, int y) {
        long long delta = y - arr[x];
        arr[x] = y;
        x = find(x);
        makeroot(x);
        sum[x] += delta;
        up(x);
    }

    // 查询两点路径上，所有边双连通分量的权值和
    static long long query(int x, int y) {
        x = find(x);
        y = find(y);
        if (findroot(x) != findroot(y)) {
            return -1;
        }
        split(x, y);
        return sumOfSum[y];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_Running1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        C::father[i] = i;
        cin >> C::arr[i];
        C::sum[i] = C::arr[i];
        C::sumOfSum[i] = C::arr[i];
    }
    for (int i = 1, op, x, y; i <= C::m; i++) {
        cin >> op >> x >> y;
        if (op == 1) {
            C::link(x, y);
        } else if (op == 2) {
            C::update(x, y);
        } else {
            cout << C::query(x, y) << '\n';
        }
    }
    return 0;
}
#endif