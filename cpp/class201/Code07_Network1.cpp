// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code07_Network1
// 题目：网络 · 洛谷 P2173 [ZJOI2012] 网络
//   无向图 n 个点、点有点权，m 条边、边有颜色（颜色 0 ~ C-1），并且始终满足：
//     性质1：任意节点连出的边中，同色边不超过两条
//     性质2：图中不存在同色的环
//   q 次操作：
//     0 x y   : 点 x 的点权改成 y
//     1 x y c : 把 x-y 的直接边改色成 c，按优先级判定后打印
//               "Error 1." / "Error 2." / "No such edge." / "Success."
//     2 c x y : 在颜色 c 的子图里，打印 x 到 y 路径上的点权最大值，不连通打印 -1
//   1 <= n <= 1e4, C <= 10, 1 <= m、q <= 1e5
// 题目链接：https://www.luogu.com.cn/problem/P2173
// 原文件  ：src/class201/Code07_Network1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Network1.cpp -o Code07_Network1
// 说明    ：每种颜色开一张 LCT，第 c 种颜色的点 x 编号是 c*n+x，一共 C*n 个 LCT 节点。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_Network1 {

    static const int MAXN = 100001;

    inline static int n, m, C, q;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sta[MAXN];
    inline static bool rev[MAXN];

    inline static int arr[MAXN];
    inline static int maxv[MAXN];

    // 每个 (颜色, 点) 上的同色度数，用来判性质1
    inline static int nodeDegree[MAXN];

    // (min(x,y), max(x,y)) 打成 long long -> 颜色
    inline static unordered_map<long long, int> edgeColor;

    static void up(int x) {
        maxv[x] = max(max(maxv[ls[x]], maxv[rs[x]]), arr[x]);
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

    // 第 c 种颜色里的点 x
    static int node(int c, int x) {
        return c * n + x;
    }

    static long long edge(int x, int y) {
        int a = min(x, y);
        int b = max(x, y);
        return (1LL * a) << 32 | b;
    }

    static void connect(int c, int x, int y) {
        int u = node(c, x);
        int v = node(c, y);
        nodeDegree[u]++;
        nodeDegree[v]++;
        link(u, v);
        edgeColor[edge(x, y)] = c;
    }

    static void disconnect(int c, int x, int y) {
        int u = node(c, x);
        int v = node(c, y);
        nodeDegree[u]--;
        nodeDegree[v]--;
        cut(u, v);
        edgeColor.erase(edge(x, y));
    }

    static void updateNode(int x, int v) {
        for (int c = 0; c < C; c++) {
            int cur = node(c, x);
            splay(cur);
            arr[cur] = v;
            up(cur);
        }
    }

    // 1 -> Error 1.  2 -> Error 2.  3 -> No such edge.  4 -> Success.
    static int updateEdge(int x, int y, int c) {
        auto it = edgeColor.find(edge(x, y));
        if (it == edgeColor.end()) {
            return 3;
        }
        int p = it->second;
        if (p == c) {
            return 4;
        }
        if (nodeDegree[node(c, x)] >= 2 || nodeDegree[node(c, y)] >= 2) {
            return 1;
        }
        if (findroot(node(c, x)) == findroot(node(c, y))) {
            return 2;
        }
        disconnect(p, x, y);
        connect(c, x, y);
        return 4;
    }

    static int query(int c, int x, int y) {
        int u = node(c, x);
        int v = node(c, y);
        if (findroot(u) != findroot(v)) {
            return -1;
        }
        split(u, v);
        return maxv[v];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Network1;
    cin >> C::n >> C::m >> C::C >> C::q;
    for (int i = 1, v; i <= C::n; i++) {
        cin >> v;
        for (int c = 0; c < C::C; c++) {
            int cur = C::node(c, i);
            C::arr[cur] = v;
            C::maxv[cur] = v;
        }
    }
    for (int i = 1, x, y, c; i <= C::m; i++) {
        cin >> x >> y >> c;
        C::connect(c, x, y);
    }
    for (int i = 1, op, x, y, c; i <= C::q; i++) {
        cin >> op;
        if (op == 0) {
            cin >> x >> y;
            C::updateNode(x, y);
        } else if (op == 1) {
            cin >> x >> y >> c;
            int ans = C::updateEdge(x, y, c);
            if (ans == 1) {
                cout << "Error 1." << '\n';
            }
            if (ans == 2) {
                cout << "Error 2." << '\n';
            }
            if (ans == 3) {
                cout << "No such edge." << '\n';
            }
            if (ans == 4) {
                cout << "Success." << '\n';
            }
        } else {
            cin >> c >> x >> y;
            cout << C::query(c, x, y) << '\n';
        }
    }
    return 0;
}
#endif