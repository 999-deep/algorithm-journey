// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code06_NewBarns1
// 题目：New Barns · 洛谷 P4271
//   初始没有节点，q 条操作：
//     B p : 新建一个节点，与 p 相连；p = -1 表示新建独立节点
//     Q x : 打印 x 到所在连通块中最远节点的距离
// 题目链接：https://www.luogu.com.cn/problem/P4271
// 原文件  ：src/class204/Code06_NewBarns1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_NewBarns1.cpp -o Code06
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 查询最远距离：LCT 求树上距离 + 并查集维护连通块直径
// 某点最远点一定是直径两端之一（树的性质）

struct Code06_NewBarns1 {

    static const int MAXN = 100001;

    inline static int q, cntn;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // siz[x]表示以x为根的辅助splay的节点数量
    // 节点数量-1是实链的边的数量，方便查出距离
    inline static int siz[MAXN];

    // 并查集维护连通性，连通块先查代表节点root
    // diameter[root]就是连通块的直径长度
    // dl[root]和dr[root]就是连通块的直径端点
    inline static int father[MAXN];
    inline static int diameter[MAXN];
    inline static int dl[MAXN];
    inline static int dr[MAXN];

    static int find(int x) {
        if (father[x] != x) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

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
        int size = 0;
        sta[++size] = x;
        for (int y = x; !isroot(y); y = fa[y]) {
            sta[++size] = fa[y];
        }
        while (size != 0) {
            down(sta[size--]);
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
        up(x);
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

    // 节点数量-1就是边的数量
    static int getDist(int x, int y) {
        split(x, y);
        return siz[y] - 1;
    }

    static void build(int p) {
        // 初始时，新节点是独立的连通块
        int x = ++cntn;
        siz[x] = 1;
        father[x] = x;
        dl[x] = x;
        dr[x] = x;
        diameter[x] = 0;
        if (p != -1) {
            // 得到原连通块的直径端点和直径长度
            int root = find(p);
            int a = dl[root];
            int b = dr[root];
            int best = diameter[root];
            int bestl = a;
            int bestr = b;
            link(x, p);
            // 新的直径可能就是老的直径
            // 或者新节点x与旧直径的某个端点组成的路径
            int dista = getDist(x, a);
            if (dista > best) {
                best = dista;
                bestl = x;
                bestr = a;
            }
            int distb = getDist(x, b);
            if (distb > best) {
                best = distb;
                bestl = x;
                bestr = b;
            }
            father[x] = root;
            dl[root] = bestl;
            dr[root] = bestr;
            diameter[root] = best;
        }
    }

    // 某点在树中的最远点，一定是直径的两个端点的其中之一
    static int query(int x) {
        int fx = find(x);
        return max(getDist(x, dl[fx]), getDist(x, dr[fx]));
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_NewBarns1;
    cin >> C::q;
    string op;
    int x;
    for (int i = 1; i <= C::q; i++) {
        cin >> op >> x;
        if (op == "B") {
            C::build(x);
        } else {
            cout << C::query(x) << '\n';
        }
    }
    return 0;
}
#endif