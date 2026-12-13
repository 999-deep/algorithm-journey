// ============================================================
// 第 202 集【挺难】动态树LCT · Code05_Alliance1
// 题目：星球联盟 · 洛谷 P10657 [国家集训队] 星球联盟
//   n 个点、m 条无向边，再依次加入 p 条无向边。
//   两点属同一联盟 <=> 存在经过两点的环 <=> 同属一个边双连通分量。
//   每加一条边 (x,y)：不同联盟输出 No，同联盟输出该联盟的节点数。
// 题目链接：https://www.luogu.com.cn/problem/P10657
// 原文件  ：src/class202/Code05_Alliance1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Alliance1.cpp -o Code05
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
//            边双缩点：LCT 只存森林，并查集把整个边双压成一个代表点。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_Alliance1 {

    static constexpr int MAXN = 200001;

    inline static int n, m, p;

    // 边双缩点的并查集，father[x] 指向 x 所属边双的代表点
    inline static int father[MAXN];

    // 辅助 splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // nodeCnt[x]：x 代表的边双连通分量里有多少个原图节点
    inline static int nodeCnt[MAXN];

    static int find(int x) {
        if (x != father[x]) {
            father[x] = find(father[x]);
        }
        return father[x];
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
            // 父指针也要跳过已经被缩掉的点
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

    // 把 x 这棵 splay 里的所有点并到 root 这个代表点上
    // 递归深度 = 当前 splay 的树高，摊还下来是 O(log n) 级
    static void condense(int x, int root) {
        if (x != 0) {
            father[x] = root;
            nodeCnt[root] += nodeCnt[x];
            condense(ls[x], root);
            condense(rs[x], root);
        }
    }

    // 不连通就连边，返回 -1；连通说明成环，缩成一个边双，返回节点数
    static int link(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) {
            return nodeCnt[x];
        }
        makeroot(x);
        if (findroot(y) != x) {
            fa[x] = y;
            return -1;
        } else {
            // y 已经是 x 的路径，整条路径上的点全在环里
            condense(rs[x], x);
            rs[x] = 0;
            return nodeCnt[x];
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Alliance1;
    cin >> C::n >> C::m >> C::p;
    for (int i = 1; i <= C::n; i++) {
        C::father[i] = i;
        C::nodeCnt[i] = 1;
    }
    for (int i = 1, x, y; i <= C::m; i++) {
        cin >> x >> y;
        C::link(x, y);
    }
    for (int i = 1, x, y; i <= C::p; i++) {
        cin >> x >> y;
        int ans = C::link(x, y);
        if (ans == -1) {
            cout << "No" << '\n';
        } else {
            cout << ans << '\n';
        }
    }
    return 0;
}
#endif