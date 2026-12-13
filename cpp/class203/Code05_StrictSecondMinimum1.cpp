// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code05_StrictSecondMinimum1
// 题目：严格次小生成树（洛谷 P4180，LCT 判连通）
//   求边权和严格大于最小生成树的「次小生成树」边权和，保证存在。
//   本版用 LCT 的 findroot 判连通，java 会被卡常，只作思路对照。
// 题目链接：https://www.luogu.com.cn/problem/P4180
// 原文件  ：src/class203/Code05_StrictSecondMinimum1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_StrictSecondMinimum1.cpp -o Code05_StrictSecondMinimum1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 严格次小生成树，lct判断连通性，java版
// 一共n个点、m条无向边，每条边有边权，图中可能存在自环
// 严格次小生成树的边权和，必须严格大于最小生成树的边权和
// 题目保证严格次小生成树一定存在，打印其边权和
// 1 <= n <= 10^5
// 1 <= m <= 3 * 10^5
// 0 <= 边权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4180
// 提交以下的code，提交时请把类名改成"Main"
// 使用lct判断连通性，会被卡常，无法通过所有测试用例
// C++的实现可以通过，就是本节课Code05_StrictSecondMinimum2文件


// 保留原 Java 类名
struct Code05_StrictSecondMinimum1 {

    static const int MAXN = 400001;
    static const int MAXM = 300001;
    static const int INF = 1000000001;
    inline static int n, m;

    inline static int ex[MAXM];
    inline static int ey[MAXM];
    inline static int ew[MAXM];

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // max1[x]表示以x为根的辅助splay中，最大边权的值，记录值即可，不需要记录边的编号
    inline static int max1[MAXN];

    // max2[x]表示以x为根的辅助splay中，严格次大边权的值，记录值即可，不需要记录边的编号
    inline static int max2[MAXN];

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
        int l = ls[x], lmax1 = max1[l], lmax2 = max2[l];
        int r = rs[x], rmax1 = max1[r], rmax2 = max2[r];
        if (lmax1 > rmax1) {
            max1[x] = lmax1;
            max2[x] = max(rmax1, lmax2);
        } else if (rmax1 > lmax1) {
            max1[x] = rmax1;
            max2[x] = max(lmax1, rmax2);
        } else {
            max1[x] = lmax1;
            max2[x] = max(lmax2, rmax2);
        }
        int v = x <= n ? -INF : ew[x - n];
        if (v > max1[x]) {
            max2[x] = max1[x];
            max1[x] = v;
        } else if (v < max1[x] && v > max2[x]) {
            max2[x] = v;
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

    // 保证x和y不连通，所以逻辑化简了
    static void link(int x, int y) {
        makeroot(x);
        fa[x] = y;
    }

    static long long compute() {
        sort(1, m);
        long long sum = 0;
        int minAdd = INF;
        for (int i = 1; i <= m; i++) {
            int x = ex[i];
            int y = ey[i];
            int w = ew[i];
            if (x != y) {
                makeroot(x);
                if (findroot(y) != x) {
                    max1[n + i] = w;
                    max2[n + i] = -INF;
                    link(x, n + i);
                    link(y, n + i);
                    sum += w;
                } else {
                    split(x, y);
                    int v1 = max1[y];
                    int v2 = max2[y];
                    if (w > v1) {
                        minAdd = min(minAdd, w - v1);
                    } else if (w == v1 && v2 != -INF) {
                        minAdd = min(minAdd, w - v2);
                    }
                }
            }
        }
        return sum + minAdd;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_StrictSecondMinimum1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 0; i <= C::n; i++) {
        C::max1[i] = C::max2[i] = -C::INF;
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
