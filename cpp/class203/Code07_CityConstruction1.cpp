// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code07_CityConstruction1
// 题目：城市建设（洛谷 P3206）
//   n 个点 m 条无向边，q 次把第 e 条边的边权改成 w，每次修改后输出当前最小生成树边权和。
//   边权 0..5*10^7，m、q <= 5*10^4。
// 题目链接：https://www.luogu.com.cn/problem/P3206
// 原文件  ：src/class203/Code07_CityConstruction1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_CityConstruction1.cpp -o Code07_CityConstruction1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 城市建设，java版
// 一共n个点、m条无向边，边有边权，编号1~m，图保证连通
// 接下来有q次修改，格式 e w，代表第e条边的边权修改为w
// 每次修改之后，打印当前图的最小生成树边权和
// 1 <= n <= 2 * 10^4
// 1 <= m、q <= 5 * 10^4
// 0 <= 边权 <= 5 * 10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3206
// 提交以下的code，提交时请把类名改成"Main"
// 本题卡常数时间，java的实现会有部分测试用例超时
// 想通过用C++实现，本节课Code07_CityConstruction2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试


// 保留原 Java 类名
struct Code07_CityConstruction1 {

    static const int MAXN = 200001;
    static const int MAXQ = 50001;
    static const int MAXT = 4000001;
    inline static int n, m, q;

    inline static int ex[MAXN];
    inline static int ey[MAXN];
    inline static int ew[MAXN];
    inline static int cnte;

    inline static int changeEdge[MAXQ];
    inline static int endTime[MAXN];

    inline static int head[MAXQ << 2];
    inline static int nxt[MAXT];
    inline static int to[MAXT];
    inline static int cntg;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    inline static int maxEdge[MAXN];

    inline static int rollbackEdge[MAXN << 1];
    inline static int rollbackType[MAXN << 1];
    inline static int opsize;

    inline static long long mstSum;
    inline static long long ans[MAXQ];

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

    static void addEdge(int e) {
        int x = ex[e];
        int y = ey[e];
        makeroot(x);
        if (findroot(y) != x) {
            link(x, n + e);
            link(y, n + e);
            backup(e, 1);
            mstSum += ew[e];
        } else {
            split(x, y);
            int pre = maxEdge[y];
            if (ew[pre] > ew[e]) {
                cut(ex[pre], n + pre);
                cut(ey[pre], n + pre);
                backup(pre, 2);
                mstSum -= ew[pre];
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
        if (t == 1) {
            cut(ex[e], n + e);
            cut(ey[e], n + e);
            mstSum -= ew[e];
        } else {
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

    static void prepare() {
        for (int i = 1; i <= m; i++) {
            endTime[i] = q + 1;
        }
        for (int i = q; i >= 1; i--) {
            int e = changeEdge[i];
            add(i, endTime[e] - 1, m + i, 1, q, 1);
            endTime[e] = i;
        }
        for (int i = 1; i <= m; i++) {
            if (endTime[i] > 1) {
                add(1, endTime[i] - 1, i, 1, q, 1);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_CityConstruction1;
    cin >> C::n >> C::m >> C::q;
    C::cnte = C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::ex[i] >> C::ey[i] >> C::ew[i];
    }
    for (int i = 1; i <= C::q; i++) {
        int e, w;
        cin >> e >> w;
        C::changeEdge[i] = e;
        C::ex[++C::cnte] = C::ex[e];
        C::ey[C::cnte] = C::ey[e];
        C::ew[C::cnte] = w;
    }
    C::prepare();
    C::dfs(1, C::q, 1);
    for (int i = 1; i <= C::q; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
