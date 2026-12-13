// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code01_Legacy1
// 题目：遗产（Codeforces 786B Legacy）
//   有向图，n 个点，q 条操作：
//     1 x y w   ：加一条 x -> y 边权 w 的边
//     2 x l r w ：x 到 [l,r] 每个点各加一条边权 w 的边
//     3 x l r w ：[l,r] 每个点到 x 各加一条边权 w 的边
//   求起点 s 到每个点的最短路，不连通输出 -1。
// 题目链接：https://codeforces.com/problemset/problem/786/B
// 原文件  ：src/class195/Code01_Legacy1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Legacy1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把主类名改成 Main。
//           出树、入树各一棵线段树，出树子向父、入树父向子，边权 0；
//           2 类操作走「点 -> 入树」，3 类操作走「出树 -> 点」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 读写工具类（照原 java 的 FastReader 转写，手写缓冲）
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

    long long nextLong() {
        int c;
        do {
            c = readByte();
        } while (c <= ' ' && c != -1);
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        long long val = 0;
        while (c > ' ' && c != -1) {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

// 保留原 Java 类名
struct Code01_Legacy1 {

    static const int MAXN = 100001;
    static const int MAXT = MAXN * 10;
    static const int MAXE = MAXN * 30;
    static const long long INF = 1LL << 60;
    static inline int n, q, s;

    // 链式前向星（大数组一律放全局/静态区，不放栈上）
    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    inline static int weight[MAXE];
    inline static int cntg;

    // 出树和入树共用 ls 和 rs
    // 出树的头节点编号 rootOut，入树的头节点编号 rootIn
    // 空间利用 cntt 计数来分配，可持久化线段树也是这种设计
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    static inline int rootOut, rootIn;
    static inline int cntt;

    inline static long long dist[MAXT];
    inline static bool vis[MAXT];

    // 当前点、源点到当前点的代价
    struct Node {
        int u;
        long long d;
        bool operator<(const Node &other) const {
            return d > other.d; // 小根堆
        }
    };
    inline static priority_queue<Node> heap;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 出树：子 -> 父（点集能走到区间节点，供 rangeToX 用）
    static int buildOut(int l, int r) {
        int rt;
        if (l == r) {
            rt = l;
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = buildOut(l, mid);
            rs[rt] = buildOut(mid + 1, r);
            addEdge(ls[rt], rt, 0);
            addEdge(rs[rt], rt, 0);
        }
        return rt;
    }

    // 入树：父 -> 子（区间节点能走到点集，供 xToRange 用）
    static int buildIn(int l, int r) {
        int rt;
        if (l == r) {
            rt = l;
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = buildIn(l, mid);
            rs[rt] = buildIn(mid + 1, r);
            addEdge(rt, ls[rt], 0);
            addEdge(rt, rs[rt], 0);
        }
        return rt;
    }

    // 点 jobx -> 区间 [jobl, jobr]
    static void xToRange(int jobx, int jobl, int jobr, int jobw, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            addEdge(jobx, i, jobw);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                xToRange(jobx, jobl, jobr, jobw, l, mid, ls[i]);
            }
            if (jobr > mid) {
                xToRange(jobx, jobl, jobr, jobw, mid + 1, r, rs[i]);
            }
        }
    }

    // 区间 [jobl, jobr] -> 点 jobx
    static void rangeToX(int jobl, int jobr, int jobx, int jobw, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            addEdge(i, jobx, jobw);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                rangeToX(jobl, jobr, jobx, jobw, l, mid, ls[i]);
            }
            if (jobr > mid) {
                rangeToX(jobl, jobr, jobx, jobw, mid + 1, r, rs[i]);
            }
        }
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
            long long d = cur.d;
            if (!vis[u]) {
                vis[u] = true;
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    int w = weight[e];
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
    using C = Code01_Legacy1;
    C::n = in.nextInt();
    C::q = in.nextInt();
    C::s = in.nextInt();
    C::cntt = C::n;
    C::rootOut = C::buildOut(1, C::n);
    C::rootIn = C::buildIn(1, C::n);
    for (int i = 1, op, x, y, l, r, w; i <= C::q; i++) {
        op = in.nextInt();
        if (op == 1) {
            x = in.nextInt();
            y = in.nextInt();
            w = in.nextInt();
            C::addEdge(x, y, w);
        } else if (op == 2) {
            x = in.nextInt();
            l = in.nextInt();
            r = in.nextInt();
            w = in.nextInt();
            C::xToRange(x, l, r, w, 1, C::n, C::rootIn);
        } else {
            x = in.nextInt();
            l = in.nextInt();
            r = in.nextInt();
            w = in.nextInt();
            C::rangeToX(l, r, x, w, 1, C::n, C::rootOut);
        }
    }
    C::dijkstra();
    for (int i = 1; i <= C::n; i++) {
        cout << (C::dist[i] == C::INF ? -1 : C::dist[i]) << " ";
    }
    cout << '\n';
    return 0;
}
#endif
