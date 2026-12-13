// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code08_CandyPark1
// 题目：糖果公园（树上带修莫队）· 洛谷 P4074
//   n 个公园连成一棵树，c[i] 是 i 号公园的糖果型号；m 种糖果，
//   v[y] 是 y 号糖果的美味指数，w[x] 是「第 x 次遇到同一种糖果」的权值；
//   遇到某种糖果第 x 次时愉悦值增加 v[y] * w[x]。
//   q 条操作：0 x y 把 x 号公园的糖果改成 y；1 x y 游客从 x 走到 y，
//   依次遇到路径上每个公园的糖果，打印最终愉悦值。
//   1 <= n、m、q <= 10^5，1 <= v[i]、w[i] <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P4074
// 原文件  ：src/class177/Code08_CandyPark1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_CandyPark1.cpp -o Code08_CandyPark1
//           大数组多（约 20MB 级），Windows 下再加 "-Wl,--stack,268435456"
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           树用括号序拍平后再上「带修莫队」，时间维是修改操作的下标。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 糖果公园，java版
// 一共有n个公园，给定n-1条边，所有公园连成一棵树，c[i]为i号公园的糖果型号
// 一共有m种糖果，v[y]表示y号糖果的美味指数，给定长度为n的数组w，用于计算愉悦值
// 假设游客当前遇到了y号糖果，并且是第x次遇到，那么愉悦值会增加 v[y] * w[x]
// 随着游客遇到各种各样的糖果，愉悦值会不断上升，接下来有q条操作，操作类型如下
// 操作 0 x y : 第x号公园的糖果型号改成y
// 操作 1 x y : 游客从点x出发走过简单路径到达y，依次遇到每个公园的糖果，打印最终的愉悦值
// 1 <= n、m、q <= 10^5
// 1 <= v[i]、w[i] <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P4074

// 保留原 Java 类名
struct Code08_CandyPark1 {

    static const int MAXN = 100001;

    static const int MAXP = 20;

    inline static int n, m, q;

    inline static int v[MAXN];

    inline static int w[MAXN];

    inline static int c[MAXN];

    inline static int head[MAXN];

    inline static int to[MAXN << 1];

    inline static int next_[MAXN << 1];

    inline static int cntg;

    // 每条查询 : l、r、t、lca、id
    struct Query {
        int l, r, t, lca, id;
    };

    // 每条修改 : pos、val
    struct Update {
        int pos, val;
    };

    inline static Query query[MAXN];

    inline static Update update[MAXN];

    inline static int cntq, cntu;

    inline static int dep[MAXN];

    inline static int seg[MAXN << 1];

    inline static int st[MAXN];

    inline static int ed[MAXN];

    inline static int stjump[MAXN][MAXP];

    inline static int cntd;

    inline static int bi[MAXN << 1];

    inline static bool vis[MAXN];

    inline static int cnt[MAXN];

    inline static long long happy;

    inline static long long ans[MAXN];

    static void addEdge(int u, int v) {
        next_[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，C++可以通过，java会爆栈，需要改迭代
    static void dfs1(int u, int fa) {
        dep[u] = dep[fa] + 1;
        seg[++cntd] = u;
        st[u] = cntd;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u], v; e > 0; e = next_[e]) {
            v = to[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
        seg[++cntd] = u;
        ed[u] = cntd;
    }

    // 不会改迭代版，去看讲解118，详解了从递归版改迭代版
    inline static int ufe[MAXN][3];

    inline static int stacksize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stacksize][0] = u;
        ufe[stacksize][1] = f;
        ufe[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = ufe[stacksize][0];
        f = ufe[stacksize][1];
        e = ufe[stacksize][2];
    }

    // dfs1的迭代版
    static void dfs2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[f] + 1;
                seg[++cntd] = u;
                st[u] = cntd;
                stjump[u][0] = f;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head[u];
            } else {
                e = next_[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            } else {
                seg[++cntd] = u;
                ed[u] = cntd;
            }
        }
    }

    static int lca(int a, int b) {
        if (dep[a] < dep[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    // 带修莫队经典排序
    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        if (bi[a.r] != bi[b.r]) {
            return bi[a.r] < bi[b.r];
        }
        return a.t < b.t;
    }

    // 窗口不管是加入还是删除node
    // 只要遇到node就翻转信息即可
    static void invert(int node) {
        int candy = c[node];
        if (vis[node]) {
            happy -= (long long) v[candy] * w[cnt[candy]--];
        } else {
            happy += (long long) v[candy] * w[++cnt[candy]];
        }
        vis[node] = !vis[node];
    }

    // 上节课带修莫队的重要过程
    // tim为生效或者撤销的修改时间点，公园更换糖果
    static void moveTime(int tim) {
        int pos = update[tim].pos;
        int oldVal = c[pos];
        int newVal = update[tim].val;
        if (vis[pos]) { // 如果当前公园生效中
            // 老糖果invert效果
            invert(pos);
            // 新老糖果换位
            c[pos] = newVal;
            update[tim].val = oldVal;
            // 新糖果invert效果
            invert(pos);
        } else { // 如果当前公园不在生效中
            // 新老糖果换位即可
            c[pos] = newVal;
            update[tim].val = oldVal;
        }
    }

    static void compute() {
        int winl = 1, winr = 0, wint = 0;
        for (int i = 1; i <= cntq; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int jobt = query[i].t;
            int uvlca = query[i].lca;
            int id = query[i].id;
            while (winl > jobl) {
                invert(seg[--winl]);
            }
            while (winr < jobr) {
                invert(seg[++winr]);
            }
            while (winl < jobl) {
                invert(seg[winl++]);
            }
            while (winr > jobr) {
                invert(seg[winr--]);
            }
            while (wint < jobt) {
                moveTime(++wint);
            }
            while (wint > jobt) {
                moveTime(wint--);
            }
            if (uvlca > 0) {
                invert(uvlca);
            }
            ans[id] = happy;
            if (uvlca > 0) {
                invert(uvlca);
            }
        }
    }

    static void prapare() {
        int blen = max(1, (int) pow(cntd, 2.0 / 3.0));
        for (int i = 1; i <= cntd; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + cntq + 1, QueryCmp);
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c != -1 && c <= ' ');
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c != -1 && c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code08_CandyPark1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::q = in.nextInt();
    for (int i = 1; i <= C::m; i++) {
        C::v[i] = in.nextInt();
    }
    for (int i = 1; i <= C::n; i++) {
        C::w[i] = in.nextInt();
    }
    for (int i = 1, lu, lv; i < C::n; i++) {
        lu = in.nextInt();
        lv = in.nextInt();
        C::addEdge(lu, lv);
        C::addEdge(lv, lu);
    }
    for (int i = 1; i <= C::n; i++) {
        C::c[i] = in.nextInt();
    }
    C::dfs2();
    for (int i = 1, op, x, y; i <= C::q; i++) {
        op = in.nextInt();
        x = in.nextInt();
        y = in.nextInt();
        if (op == 0) {
            C::cntu++;
            C::update[C::cntu].pos = x;
            C::update[C::cntu].val = y;
        } else {
            if (C::st[x] > C::st[y]) {
                int tmp = x;
                x = y;
                y = tmp;
            }
            int xylca = C::lca(x, y);
            if (x == xylca) {
                C::query[++C::cntq].l = C::st[x];
                C::query[C::cntq].r = C::st[y];
                C::query[C::cntq].t = C::cntu;
                C::query[C::cntq].lca = 0;
                C::query[C::cntq].id = C::cntq;
            } else {
                C::query[++C::cntq].l = C::ed[x];
                C::query[C::cntq].r = C::st[y];
                C::query[C::cntq].t = C::cntu;
                C::query[C::cntq].lca = xylca;
                C::query[C::cntq].id = C::cntq;
            }
        }
    }
    C::prapare();
    C::compute();
    for (int i = 1; i <= C::cntq; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
