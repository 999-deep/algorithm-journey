// ============================================================
// 第 202 集【挺难】动态树LCT · Code07_Flight1
// 题目：航线规划 · 洛谷 P2542 [AHOI2005] 航线规划
//   n 个点、m 条无向边，任何时刻图连通、无重边。q 条操作：
//     0 x y  删除边 (x,y)
//     1 x y  查询 x~y 之间有多少条「必经边」（删掉就断开的边，即桥）
// 题目链接：https://www.luogu.com.cn/problem/P2542
// 原文件  ：src/class202/Code07_Flight1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Flight1.cpp -o Code07
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
//            只删不加，倒着做就变成「只加边」：先读出所有被删的边，
//            用没被删的边建出森林（边双缩点），再倒序把边加回去，
//            每次加边成环就把环上的边双缩成一个点，查询 = 路径上边双个数-1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code07_Flight1 {

    static constexpr int MAXN = 30001;
    static constexpr int MAXM = 100001;
    static constexpr int MAXQ = 40001;

    inline static int n, m, q;

    inline static int ex[MAXM];
    inline static int ey[MAXM];

    inline static int qop[MAXQ];
    inline static int qx[MAXQ];
    inline static int qy[MAXQ];

    // 查询答案要倒着填，最后正序输出
    inline static int queryAns[MAXQ];
    inline static int queryCnt;

    inline static bool deleted[MAXM];

    // 用边两端点拼一个 long 当哈希键：key = (小端点 << 32) | 大端点
    inline static unordered_map<long long, int> edgeMap;

    // 并查集，维护每个点归属的边双连通分量
    inline static int father[MAXN];

    // 辅助 splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // ebcc[x]：以 x 为根的辅助 splay 里有多少个边双连通分量
    inline static int ebcc[MAXN];

    static int find(int x) {
        if (x != father[x]) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    static void up(int x) {
        ebcc[x] = ebcc[ls[x]] + ebcc[rs[x]] + 1;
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

    // 把 splay 里所有边双并到 root
    static void condense(int x, int root) {
        if (x != 0) {
            father[x] = root;
            condense(ls[x], root);
            condense(rs[x], root);
        }
    }

    // 不连通就连边，连通说明成环，环上边双全缩掉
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

    static long long key(int x, int y) {
        int a = min(x, y);
        int b = max(x, y);
        return (static_cast<long long>(a) << 32) | b;
    }

    // 离线预处理：标出被删边，用剩下的边建森林
    static void prepare() {
        for (int i = 1; i <= n; i++) {
            father[i] = i;
            ebcc[i] = 1;
        }
        for (int i = 1; i <= m; i++) {
            edgeMap[key(ex[i], ey[i])] = i;
        }
        for (int i = 1; i <= q; i++) {
            if (qop[i] == 0) {
                deleted[edgeMap[key(qx[i], qy[i])]] = true;
            } else {
                queryCnt++;
            }
        }
        for (int i = 1; i <= m; i++) {
            if (!deleted[i]) {
                link(ex[i], ey[i]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Flight1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i];
    }
    // 操作读到 -1 结束
    int op;
    cin >> op;
    while (op != -1) {
        C::qop[++C::q] = op;
        cin >> C::qx[C::q] >> C::qy[C::q];
        cin >> op;
    }
    C::prepare();
    // 倒序：删边变加边，查询答案从后往前填
    for (int i = C::q, j = C::queryCnt; i >= 1; i--) {
        int x = C::find(C::qx[i]);
        int y = C::find(C::qy[i]);
        if (C::qop[i] == 0) {
            C::link(x, y);
        } else {
            if (x == y) {
                C::queryAns[j--] = 0;
            } else {
                C::split(x, y);
                C::queryAns[j--] = C::ebcc[y] - 1;
            }
        }
    }
    for (int i = 1; i <= C::queryCnt; i++) {
        cout << C::queryAns[i] << '\n';
    }
    return 0;
}
#endif