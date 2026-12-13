// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code02_Journeys1
// 题目：旅程（洛谷 P6348）
//   无向图，n 个点，m 次操作：a~b 范围每个点与 c~d 范围每个点之间
//   全部加一条无向边（边权 1）。所有操作完成后，求起点 p 到每个点的最少边数。
// 题目链接：https://www.luogu.com.cn/problem/P6348
// 原文件  ：src/class195/Code02_Journeys1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Journeys1.cpp -o Code02_1
// 说明    ：区间连区间 = 新开两个虚拟点 x、y，
//           [a,b] -> x（x 在出树上收），y -> [c,d]（y 在入树上放），
//           再连 x -> y 边权 1；x、y 之间的 0 权边不参与最短路计数，
//           所以整体可以跑 0-1 BFS，比堆优化 Dijkstra 快很多。
//           递归深度 O(log n)，安全。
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

struct Code02_Journeys1 {

    static const int MAXN = 500001;
    static const int MAXT = MAXN * 10;
    static const int MAXE = MAXN * 20;
    static const int INF = 1 << 30;
    static inline int n, m, p;

    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    inline static int weight[MAXE];
    inline static int cntg;

    inline static int ls[MAXT];
    inline static int rs[MAXT];
    static inline int rootOut, rootIn;
    static inline int cntt;

    inline static int dist[MAXT];
    inline static deque<int> deq;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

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

    static void xToRange(int jobx, int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            addEdge(jobx, i, 0);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                xToRange(jobx, jobl, jobr, l, mid, ls[i]);
            }
            if (jobr > mid) {
                xToRange(jobx, jobl, jobr, mid + 1, r, rs[i]);
            }
        }
    }

    static void rangeToX(int jobl, int jobr, int jobx, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            addEdge(i, jobx, 0);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                rangeToX(jobl, jobr, jobx, l, mid, ls[i]);
            }
            if (jobr > mid) {
                rangeToX(jobl, jobr, jobx, mid + 1, r, rs[i]);
            }
        }
    }

    // 区间 [a,b] -> 区间 [c,d]，中间那条边才计 1 步
    static void rangeToRange(int a, int b, int c, int d) {
        int x = ++cntt;
        int y = ++cntt;
        rangeToX(a, b, x, 1, n, rootOut);
        xToRange(y, c, d, 1, n, rootIn);
        addEdge(x, y, 1);
    }

    // 0-1 BFS：0 权进队头，1 权进队尾
    static void bfs01() {
        for (int i = 1; i <= cntt; i++) {
            dist[i] = INF;
        }
        dist[p] = 0;
        deq.push_front(p);
        while (!deq.empty()) {
            int u = deq.front();
            deq.pop_front();
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    if (w == 0) {
                        deq.push_front(v);
                    } else {
                        deq.push_back(v);
                    }
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code02_Journeys1;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::p = in.nextInt();
    C::cntt = C::n;
    C::rootOut = C::buildOut(1, C::n);
    C::rootIn = C::buildIn(1, C::n);
    for (int i = 1, a, b, c, d; i <= C::m; i++) {
        a = in.nextInt();
        b = in.nextInt();
        c = in.nextInt();
        d = in.nextInt();
        C::rangeToRange(a, b, c, d);
        C::rangeToRange(c, d, a, b);
    }
    C::bfs01();
    for (int i = 1; i <= C::n; i++) {
        cout << C::dist[i] << '\n';
    }
    return 0;
}
#endif