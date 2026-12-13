// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code03_MagicForest1
// 题目：魔法森林（洛谷 P2387）
//   每条边有两种权 a、b，路径代价 = 路径上最大 a + 路径上最大 b，
//   求 1 号点到 n 号点的最小代价，不可达输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P2387
// 原文件  ：src/class203/Code03_MagicForest1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MagicForest1.cpp -o Code03_MagicForest1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 魔法森林，java版
// 无向图有n个点、m条边，每条边有a、b两种权值，可能存在重边和自环
// 定义路径的代价为，路径上最大的a + 路径上最大的b
// 选择1号点到n号点的路径，打印路径代价的最小值，无法到达打印-1
// 2 <= n <= 5 * 10^4
// 0 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2387
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例


// 保留原 Java 类名
struct Code03_MagicForest1 {

    static const int MAXN = 200001;
    static const int INF = 1000000001;
    inline static int n, m;

    inline static int ex[MAXN];
    inline static int ey[MAXN];
    inline static int ea[MAXN];
    inline static int eb[MAXN];

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // maxaEdge[x]表示以x为根的辅助splay中，最大a权值的边的编号
    inline static int maxaEdge[MAXN];

    // maxbEdge[x]表示以x为根的辅助splay中，最大b权值的边的编号
    inline static int maxbEdge[MAXN];

    // 手撸双指针快排，根据a权值从小到大排序
    static void sort(int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = ea[(l + r) >> 1], tmp;
        while (i <= j) {
            while (ea[i] < pivot) i++;
            while (ea[j] > pivot) j--;
            if (i <= j) {
                tmp = ex[i]; ex[i] = ex[j]; ex[j] = tmp;
                tmp = ey[i]; ey[i] = ey[j]; ey[j] = tmp;
                tmp = ea[i]; ea[i] = ea[j]; ea[j] = tmp;
                tmp = eb[i]; eb[i] = eb[j]; eb[j] = tmp;
                i++; j--;
            }
        }
        sort(l, j);
        sort(i, r);
    }

    static void up(int x) {
        maxaEdge[x] = x <= n ? 0 : x - n;
        if (ea[maxaEdge[ls[x]]] > ea[maxaEdge[x]]) {
            maxaEdge[x] = maxaEdge[ls[x]];
        }
        if (ea[maxaEdge[rs[x]]] > ea[maxaEdge[x]]) {
            maxaEdge[x] = maxaEdge[rs[x]];
        }
        maxbEdge[x] = x <= n ? 0 : x - n;
        if (eb[maxbEdge[ls[x]]] > eb[maxbEdge[x]]) {
            maxbEdge[x] = maxbEdge[ls[x]];
        }
        if (eb[maxbEdge[rs[x]]] > eb[maxbEdge[x]]) {
            maxbEdge[x] = maxbEdge[rs[x]];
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

    static int compute() {
        sort(1, m);
        int ans = INF;
        for (int i = 1; i <= m; i++) {
            int x = ex[i];
            int y = ey[i];
            if (x != y) {
                makeroot(x);
                if (findroot(y) != x) {
                    link(x, n + i);
                    link(y, n + i);
                } else {
                    split(x, y);
                    int pre = maxbEdge[y];
                    if (eb[i] < eb[pre]) {
                        cut(ex[pre], n + pre);
                        cut(ey[pre], n + pre);
                        link(x, n + i);
                        link(y, n + i);
                    }
                }
            }
            makeroot(1);
            if (findroot(n) == 1) {
                split(1, n);
                ans = min(ans, ea[maxaEdge[n]] + eb[maxbEdge[n]]);
            }
        }
        return ans == INF ? -1 : ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_MagicForest1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ea[i] >> C::eb[i];
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
