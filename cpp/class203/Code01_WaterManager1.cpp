// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code01_WaterManager1
// 题目：水管局长（洛谷 P4172）
//   n 个点 m 条无向边，q 次操作：1 x y 查询 x→y 所有路径中「最大边权的最小值」，
//   2 x y 删除 x、y 之间的直接边；任意时刻图连通、无重边无自环。
// 题目链接：https://www.luogu.com.cn/problem/P4172
// 原文件  ：src/class203/Code01_WaterManager1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_WaterManager1.cpp -o Code01_WaterManager1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 水管局长，java版
// 一共n个点、m条无向边，给定每条边的两个端点和边权
// 接下来有q条操作，每条操作是如下两种类型中的一种
// 操作 1 x y : 打印点x到点y的所有路径中，最大边权的最小值
// 操作 2 x y : 删除点x和点y之间的直接边，该边一定存在
// 题目保证任何时刻图都连通，并且无重边无自环
// 1 <= n <= 10^3
// 1 <= m、q <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4172
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例


// 保留原 Java 类名
struct Code01_WaterManager1 {

    static const int MAXN = 200001;
    inline static int n, m, q;

    inline static int ex[MAXN];
    inline static int ey[MAXN];
    inline static int ew[MAXN];

    inline static int qop[MAXN];
    inline static int qx[MAXN];
    inline static int qy[MAXN];

    // 并查集
    inline static int father[MAXN];

    // 时光倒流加边
    inline static bool deleted[MAXN];
    inline static unordered_map<long long, int> edgeMap;

    // 辅助splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // maxEdge[x]表示以x为根的辅助splay中，权值最大的边的编号
    inline static int maxEdge[MAXN];
    inline static int ans[MAXN];

    static int find(int x) {
        if (x != father[x]) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    // 手撸双指针快排，根据边权从小到大排序
    static void sort(int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = ew[(l + r) >> 1], tmp;
        while (i <= j) {
            while (ew[i] < pivot) i++;
            while (ew[j] > pivot) j--;
            if (i <= j) {
                tmp = ex[i]; ex[i] = ex[j]; ex[j] = tmp;
                tmp = ey[i]; ey[i] = ey[j]; ey[j] = tmp;
                tmp = ew[i]; ew[i] = ew[j]; ew[j] = tmp;
                i++; j--;
            }
        }
        sort(l, j);
        sort(i, r);
    }

    static void up(int x) {
        maxEdge[x] = x <= n ? 0 : x - n;
        if (ew[maxEdge[ls[x]]] > ew[maxEdge[x]]) {
            maxEdge[x] = maxEdge[ls[x]];
        }
        if (ew[maxEdge[rs[x]]] > ew[maxEdge[x]]) {
            maxEdge[x] = maxEdge[rs[x]];
        }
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

    static long long key(int x, int y) {
        int a = min(x, y);
        int b = max(x, y);
        return ((long long) a << 32) | b;
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            father[i] = i;
        }
        sort(1, m);
        for (int i = 1; i <= m; i++) {
            edgeMap[key(ex[i], ey[i])] = i;
        }
        for (int i = 1; i <= q; i++) {
            if (qop[i] == 2) {
                deleted[edgeMap[key(qx[i], qy[i])]] = true;
            }
        }
        int edgeCnt = 0;
        for (int i = 1; i <= m && edgeCnt != n - 1; i++) {
            if (!deleted[i]) {
                int x = ex[i], y = ey[i], fx = find(x), fy = find(y);
                if (fx != fy) {
                    father[fx] = fy;
                    link(x, n + i);
                    link(y, n + i);
                    edgeCnt++;
                }
            }
        }
    }

    static void addEdge(int e) {
        split(ex[e], ey[e]);
        int maxe = maxEdge[ey[e]];
        if (ew[e] < ew[maxe]) {
            cut(ex[maxe], n + maxe);
            cut(ey[maxe], n + maxe);
            link(ex[e], n + e);
            link(ey[e], n + e);
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用自定义 FastReader，这里用关同步的 cin（读入量 3*10^5 级别，够快）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_WaterManager1;
    cin >> C::n >> C::m >> C::q;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 1; i <= C::q; i++) {
        cin >> C::qop[i] >> C::qx[i] >> C::qy[i];
    }
    C::prepare();
    for (int i = C::q; i >= 1; i--) {
        if (C::qop[i] == 1) {
            C::split(C::qx[i], C::qy[i]);
            C::ans[i] = C::ew[C::maxEdge[C::qy[i]]];
        } else {
            C::addEdge(C::edgeMap[C::key(C::qx[i], C::qy[i])]);
        }
    }
    for (int i = 1; i <= C::q; i++) {
        if (C::qop[i] == 1) {
            cout << C::ans[i] << '\n';
        }
    }
    return 0;
}
#endif
