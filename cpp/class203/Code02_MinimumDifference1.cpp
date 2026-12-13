// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code02_MinimumDifference1
// 题目：最小差值生成树（洛谷 P4234）
//   n 个点 m 条无向边，选一棵生成树，让「树中最大边权 - 最小边权」最小，输出该差值。
//   图保证连通，可能有自环。
// 题目链接：https://www.luogu.com.cn/problem/P4234
// 原文件  ：src/class203/Code02_MinimumDifference1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MinimumDifference1.cpp -o Code02_MinimumDifference1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 最小差值生成树，java版
// 一共n个点、m条无向边，给定每条边的两个端点和边权
// 题目保证图连通，图中可能存在自环，选择一棵生成树
// 希望树中最大边权减去最小边权的值尽量小，打印该值
// 1 <= n <= 5 * 10^4
// 1 <= m <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4234
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例


// 保留原 Java 类名
struct Code02_MinimumDifference1 {

    static const int MAXN = 300001;
    inline static int n, m;

    inline static int ex[MAXN];
    inline static int ey[MAXN];
    inline static int ew[MAXN];

    // removed[i]表示第i条边是否被淘汰
    inline static bool removed[MAXN];

    // 辅助splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // minEdge[x]表示以x为根的辅助splay中，编号最小的边
    // 因为按照权值从小到大排序，所以编号最小就是边权最小
    inline static int minEdge[MAXN];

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
        int cur = x <= n ? 0 : x - n;
        int l = minEdge[ls[x]];
        int r = minEdge[rs[x]];
        if (cur == 0 || (l != 0 && l < cur)) {
            cur = l;
        }
        if (cur == 0 || (r != 0 && r < cur)) {
            cur = r;
        }
        minEdge[x] = cur;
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

    static int compute() {
        sort(1, m);
        int edgeCnt = 0;
        int first = 1;
        int ans = INT_MAX;
        for (int i = 1; i <= m; i++) {
            int x = ex[i];
            int y = ey[i];
            if (x == y) {
                removed[i] = true;
            } else {
                makeroot(x);
                if (findroot(y) != x) {
                    link(x, n + i);
                    link(y, n + i);
                    edgeCnt++;
                } else {
                    split(x, y);
                    int pre = minEdge[y];
                    cut(ex[pre], n + pre);
                    cut(ey[pre], n + pre);
                    link(x, n + i);
                    link(y, n + i);
                    removed[pre] = true;
                }
            }
            while (removed[first]) {
                first++;
            }
            if (edgeCnt == n - 1) {
                ans = min(ans, ew[i] - ew[first]);
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_MinimumDifference1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
