// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code06_ChangingRoads1
// 题目：变化的道路（洛谷 P4319）
//   n 个点先有一棵始终存在的树；另有 m 条只在 [l, r] 天存在的道路，边权是过路费（同一天只收一次）。
//   求每天从 1 号点出发遍历所有点的最小总费用 + 1，天数固定 32766。
// 题目链接：https://www.luogu.com.cn/problem/P4319
// 原文件  ：src/class203/Code06_ChangingRoads1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_ChangingRoads1.cpp -o Code06_ChangingRoads1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 变化的道路，java版
// 一共n个点，n-1条无向道路，所有点组成一棵树，这些道路始终存在
// 然后给定m条变化的道路，每条变化的道路，只在第l天到第r天存在
// 道路给定权值代表费用，同一天内，一条道路在第一次经过时收费，之后免费
// 每天从1号点出发并游览所有点，要求游览结束后剩余钱数 > 0
// 打印每天出发时至少需要多少钱，也就是最少总费用+1
// 1 <= n <= 5 * 10^4
// 1 <= m <= 10^5
// 天数固定为32766，输出也固定为32766行
// 测试链接 : https://www.luogu.com.cn/problem/P4319
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例


// 保留原 Java 类名
struct Code06_ChangingRoads1 {

    static const int MAXN = 200001;
    static const int MAXD = 32767;
    static const int MAXT = 4000001;
    inline static int n, m;

    // 道路信息，包括初始道路和变化道路
    inline static int ex[MAXN];
    inline static int ey[MAXN];
    inline static int ew[MAXN];
    inline static int cnte;

    // 时间轴线段树，线段树区间拥有哪些道路的列表
    inline static int head[MAXD << 2];
    inline static int nxt[MAXT];
    inline static int to[MAXT];
    inline static int cntg;

    // 辅助splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // maxEdge[x]表示以x为根的辅助splay中，权值最大的边的编号
    inline static int maxEdge[MAXN];

    // LCT最小生成树修改的回滚信息，用回滚栈记录
    // type == 1 : 这条边加入
    // type == 2 : 这条边删除
    inline static int rollbackEdge[MAXN << 1];
    inline static int rollbackType[MAXN << 1];
    inline static int opsize;

    // 当前最小生成树的边权和，再加1就是答案
    inline static long long mstSum = 1;
    inline static long long ans[MAXD];

    static void rangeAddEdge(int i, int e) {
        nxt[++cntg] = head[i];
        to[cntg] = e;
        head[i] = cntg;
    }

    static void add(int jobl, int jobr, int jobe, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            rangeAddEdge(i, jobe);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                add(jobl, jobr, jobe, l, mid, i << 1);
            }
            if (jobr > mid) {
                add(jobl, jobr, jobe, mid + 1, r, i << 1 | 1);
            }
        }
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

    static void backup(int edge, int type) {
        rollbackEdge[++opsize] = edge;
        rollbackType[opsize] = type;
    }

    // 尝试把第e条边加入当前最小生成树
    static void addEdge(int e) {
        int x = ex[e];
        int y = ey[e];
        makeroot(x);
        if (findroot(y) != x) {
            // 两端不连通，直接加入最小生成树
            link(x, n + e);
            link(y, n + e);
            backup(e, 1);
            mstSum += ew[e];
        } else {
            // 两端已经连通，查询路径上的最大边
            split(x, y);
            int pre = maxEdge[y];
            if (ew[pre] > ew[e]) {
                // 删除旧边
                cut(ex[pre], n + pre);
                cut(ey[pre], n + pre);
                backup(pre, 2);
                mstSum -= ew[pre];
                // 加入新边
                link(x, n + e);
                link(y, n + e);
                backup(e, 1);
                mstSum += ew[e];
            }
        }
    }

    static void undo() {
        int e = rollbackEdge[opsize];
        int t = rollbackType[opsize--];
        if (t == 1) { // 当时加入，现在删除
            cut(ex[e], n + e);
            cut(ey[e], n + e);
            mstSum -= ew[e];
        } else { // 当时删除，现在加入
            link(ex[e], n + e);
            link(ey[e], n + e);
            mstSum += ew[e];
        }
    }

    static void dfs(int l, int r, int i) {
        int tmp = opsize;
        for (int k = head[i]; k != 0; k = nxt[k]) {
            addEdge(to[k]);
        }
        if (l == r) {
            ans[l] = mstSum;
        } else {
            int mid = (l + r) >> 1;
            dfs(l, mid, i << 1);
            dfs(mid + 1, r, i << 1 | 1);
        }
        while (opsize > tmp) {
            undo();
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_ChangingRoads1;
    cin >> C::n;
    int day = C::MAXD - 1;
    for (int i = 1; i < C::n; i++) {
        cin >> C::ex[++C::cnte];
        cin >> C::ey[C::cnte];
        cin >> C::ew[C::cnte];
        C::add(1, day, C::cnte, 1, day, 1);
    }
    cin >> C::m;
    for (int i = 1, l, r; i <= C::m; i++) {
        cin >> C::ex[++C::cnte];
        cin >> C::ey[C::cnte];
        cin >> C::ew[C::cnte];
        cin >> l;
        cin >> r;
        C::add(l, r, C::cnte, 1, day, 1);
    }
    C::dfs(1, day, 1);
    for (int i = 1; i <= day; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
