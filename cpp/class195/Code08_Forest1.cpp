// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code08_Forest1
// 题目：逛森林（洛谷 P5344）
//   无向树上做两种操作（初始无边）：
//     1 a b c d w：若 a、b 连通且 c、d 连通，则 a~b 路径上任一点可花费 w
//                  传送到 c~d 路径上任一点（单向，不算加边、不影响连通性）
//     2 u v w    ：若 u、v 不连通，加一条边权 w 的无向边
//   最后求 s 到每个点的最小花费，不可达输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P5344
// 原文件  ：src/class195/Code08_Forest1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Forest1.cpp -o Code08_1
// 说明    ：操作 2 建出一片森林（并查集判连通），对每棵树做树上倍增 + 倍增建图：
//           stout（段 -> 上层）和 stin（上层 -> 段）各带一个虚拟点，边权 0。
//           操作 1 = 新开 x、y 两虚拟点，路径 a~b 全部连到 x（pathOut），
//           y 连到路径 c~d 全部点（pathIn），再连 x->y 边权 w。
//           最后在这张图上跑堆优化 Dijkstra。
//           原题 m 最大 1e6，空间高达 3e7 条边，必须用链式前向星 + 全静态数组。
//           【递归深度】find 是带路径压缩的递归，最坏链状 n=5e4；
//           build 在树上是递归，深度是树的深度。原 java 就是递归，保留不改。
//           原题卡常，java 版过不了，C++ 版（本集 Code08_Forest2）才行。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 读写工具类（照原 java 的 FastReader 转写）
struct FastReader {
    static const int SZ = 1 << 16;
    char buffer[SZ];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int)fread(buffer, 1, SZ, stdin);
            ptr = 0;
            if (len <= 0) {
                return -1;
            }
        }
        return (unsigned char)buffer[ptr++];
    }

    int nextInt() {
        int c;
        do {
            c = readByte();
        } while (c <= ' ' && c != -1);
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c > ' ' && c != -1) {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

struct Code08_Forest1 {

    static const int MAXN = 50001;
    static const int MAXM = 1000001;
    static const int MAXT = 4000001;
    static const int MAXE = 30000001;
    static const int MAXP = 17;
    static const int INF = 1 << 30;
    static inline int n, m, s;

    // 操作 1 记录一下，只记录应该发生的操作 1
    inline static int u1[MAXM];
    inline static int v1[MAXM];
    inline static int u2[MAXM];
    inline static int v2[MAXM];
    inline static int weight[MAXM];
    static inline int cntq;

    // 操作 2 建立的树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    static inline int cnt1;

    // 操作 1 + 操作 2 建立的图
    inline static int head2[MAXT];
    inline static int next2[MAXE];
    inline static int to2[MAXE];
    inline static int weight2[MAXE];
    static inline int cnt2;

    // 并查集
    inline static int father[MAXN];

    // 树上倍增
    inline static int dep[MAXN];
    inline static int stjump[MAXN][MAXP];
    inline static int stout[MAXN][MAXP];
    inline static int stin[MAXN][MAXP];
    static inline int cntt;

    // dijkstra 算法
    inline static int dist[MAXT];
    inline static bool vis[MAXT];

    struct Node {
        int u;
        int d;
        bool operator<(const Node &other) const {
            return d > other.d; // 小根堆
        }
    };
    inline static priority_queue<Node> heap;

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v, int w) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        weight2[cnt2] = w;
        head2[u] = cnt2;
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static void build(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        stout[u][0] = ++cntt;
        addEdge2(u, cntt, 0);
        addEdge2(fa, cntt, 0);
        stin[u][0] = ++cntt;
        addEdge2(cntt, u, 0);
        addEdge2(cntt, fa, 0);
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
            stout[u][p] = ++cntt;
            addEdge2(stout[u][p - 1], cntt, 0);
            addEdge2(stout[stjump[u][p - 1]][p - 1], cntt, 0);
            stin[u][p] = ++cntt;
            addEdge2(cntt, stin[u][p - 1], 0);
            addEdge2(cntt, stin[stjump[u][p - 1]][p - 1], 0);
        }
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (v != fa) {
                build(v, u);
            }
        }
    }

    // 路径 x~y 上所有点 -> vnode
    static void pathOut(int x, int y, int vnode) {
        if (dep[x] < dep[y]) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        addEdge2(y, vnode, 0);
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[x][p]] >= dep[y]) {
                addEdge2(stout[x][p], vnode, 0);
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                addEdge2(stout[x][p], vnode, 0);
                addEdge2(stout[y][p], vnode, 0);
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        addEdge2(stout[x][0], vnode, 0);
    }

    // vnode -> 路径 x~y 上所有点
    static void pathIn(int x, int y, int vnode) {
        if (dep[x] < dep[y]) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        addEdge2(vnode, y, 0);
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[x][p]] >= dep[y]) {
                addEdge2(vnode, stin[x][p], 0);
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                addEdge2(vnode, stin[x][p], 0);
                addEdge2(vnode, stin[y][p], 0);
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        addEdge2(vnode, stin[x][0], 0);
    }

    static void pathToPath(int a, int b, int c, int d, int w) {
        int x = ++cntt;
        int y = ++cntt;
        pathOut(a, b, x);
        pathIn(c, d, y);
        addEdge2(x, y, w);
    }

    static void dijkstra() {
        for (int i = 1; i <= cntt; i++) {
            dist[i] = INF;
        }
        dist[s] = 0;
        heap.push({s, 0});
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int u = cur.u;
            int d = cur.d;
            if (!vis[u]) {
                vis[u] = true;
                for (int e = head2[u]; e > 0; e = next2[e]) {
                    int v = to2[e];
                    int w = weight2[e];
                    if (!vis[v] && dist[v] > d + w) {
                        dist[v] = d + w;
                        heap.push({v, dist[v]});
                    }
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code08_Forest1;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::s = in.nextInt();
    C::cntt = C::n;
    for (int i = 1; i <= C::n; i++) {
        C::father[i] = i;
    }
    for (int i = 1, op, a, b, c, d, w, u, v; i <= C::m; i++) {
        op = in.nextInt();
        if (op == 1) {
            a = in.nextInt();
            b = in.nextInt();
            c = in.nextInt();
            d = in.nextInt();
            w = in.nextInt();
            if (C::find(a) == C::find(b) && C::find(c) == C::find(d)) {
                C::u1[++C::cntq] = a;
                C::v1[C::cntq] = b;
                C::u2[C::cntq] = c;
                C::v2[C::cntq] = d;
                C::weight[C::cntq] = w;
            }
        } else {
            u = in.nextInt();
            v = in.nextInt();
            w = in.nextInt();
            int ufa = C::find(u);
            int vfa = C::find(v);
            if (ufa != vfa) {
                C::addEdge1(u, v);
                C::addEdge1(v, u);
                C::addEdge2(u, v, w);
                C::addEdge2(v, u, w);
                C::father[ufa] = vfa;
            }
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dep[i] == 0) {
            C::build(i, i);
        }
    }
    for (int i = 1; i <= C::cntq; i++) {
        C::pathToPath(C::u1[i], C::v1[i], C::u2[i], C::v2[i], C::weight[i]);
    }
    C::dijkstra();
    for (int i = 1; i <= C::n; i++) {
        cout << (C::dist[i] == C::INF ? -1 : C::dist[i]) << " ";
    }
    cout << '\n';
    return 0;
}
#endif