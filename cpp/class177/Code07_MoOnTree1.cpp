// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code07_MoOnTree1
// 题目：树上莫队入门题（路径不同颜色数）· 洛谷 SP10707 / SPOJ COT2
//   n 个节点的树，每个节点有颜色；m 条查询 u v：
//   u 到 v 的简单路径上一共有多少种不同的颜色。
//   1 <= n <= 4 * 10^4，1 <= m <= 10^5，1 <= 颜色值 <= 2 * 10^9
//   （本题卡常，java 版逻辑正确但无法 AC，作者原话：想通过用 C++ 实现）
// 题目链接：https://www.luogu.com.cn/problem/SP10707
//           https://www.spoj.com/problems/COT2/
// 原文件  ：src/class177/Code07_MoOnTree1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MoOnTree1.cpp -o Code07_MoOnTree1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           树上莫队：dfs 生成括号序 seg（每个点进/出各一次），
//           st[u]<st[v] 时，lca 是 u 则查 seg[st[u]..st[v]]，
//           否则查 seg[ed[u]..st[v]] 再单独补上 lca。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树上莫队入门题，java版
// 一共有n个节点，每个节点给定颜色值，给定n-1条边，所有节点连成一棵树
// 一共有m条查询，格式 u v : 打印点u到点v的简单路径上，有几种不同的颜色
// 1 <= n <= 4 * 10^4
// 1 <= m <= 10^5
// 1 <= 颜色值 <= 2 * 10^9
// 测试链接 : https://www.luogu.com.cn/problem/SP10707
// 测试链接 : https://www.spoj.com/problems/COT2/

// 保留原 Java 类名
struct Code07_MoOnTree1 {

    static const int MAXN = 40001;

    static const int MAXM = 100001;

    static const int MAXP = 20;

    inline static int n, m;

    inline static int color[MAXN];

    inline static int sorted[MAXN];

    inline static int cntv;

    // 查询的参数，l、r、lca、id
    // 如果是类型1，那么lca == 0，表示空缺
    // 如果是类型2，那么lca > 0，查询结果需要补充这个单点信息
    struct Query {
        int l, r, lca, id;
    };

    inline static Query query[MAXM];

    // 链式前向星
    inline static int head[MAXN];

    inline static int to[MAXN << 1];

    inline static int next_[MAXN << 1];

    inline static int cntg;

    // dep是深度
    // seg是括号序
    // st是节点开始序
    // ed是节点结束序
    // stjump是倍增表
    // cntd是括号序列的长度
    inline static int dep[MAXN];

    inline static int seg[MAXN << 1];

    inline static int st[MAXN];

    inline static int ed[MAXN];

    inline static int stjump[MAXN][MAXP];

    inline static int cntd;

    // 分块
    inline static int bi[MAXN << 1];

    // 窗口信息
    inline static bool vis[MAXN];

    inline static int cnt[MAXN];

    inline static int kind = 0;

    inline static int ans[MAXM];

    static void addEdge(int u, int v) {
        next_[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static int kth(int num) {
        int left = 1, right = cntv, mid, ret = 0;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
    }

    static void dfs(int u, int fa) {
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
                dfs(v, u);
            }
        }
        seg[++cntd] = u;
        ed[u] = cntd;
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

    // 普通莫队经典排序
    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    // 窗口不管是加入还是删除node
    // 只要遇到node就翻转信息即可
    static void invert(int node) {
        int val = color[node];
        if (vis[node]) {
            if (--cnt[val] == 0) {
                kind--;
            }
        } else {
            if (++cnt[val] == 1) {
                kind++;
            }
        }
        vis[node] = !vis[node];
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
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
            if (uvlca > 0) {
                invert(uvlca);
            }
            ans[id] = kind;
            if (uvlca > 0) {
                invert(uvlca);
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = color[i];
        }
        sort(sorted + 1, sorted + n + 1);
        cntv = 1;
        for (int i = 2; i <= n; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= n; i++) {
            color[i] = kth(color[i]);
        }
        // 括号序列分块
        int blen = (int) sqrt(cntd);
        for (int i = 1; i <= cntd; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + m + 1, QueryCmp);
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
    using C = Code07_MoOnTree1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::color[i] = in.nextInt();
    }
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::dfs(1, 0);
    for (int i = 1, u, v, uvlca; i <= C::m; i++) {
        u = in.nextInt();
        v = in.nextInt();
        if (C::st[v] < C::st[u]) {
            int tmp = u;
            u = v;
            v = tmp;
        }
        uvlca = C::lca(u, v);
        if (u == uvlca) {
            C::query[i].l = C::st[u];
            C::query[i].r = C::st[v];
            C::query[i].lca = 0;
        } else {
            C::query[i].l = C::ed[u];
            C::query[i].r = C::st[v];
            C::query[i].lca = uvlca;
        }
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
