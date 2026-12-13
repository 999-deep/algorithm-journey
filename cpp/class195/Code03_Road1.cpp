// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code03_Road1
// 题目：道路（HDU 5669）
//   无向图，n 个点，m 次操作：a~b 每个点与 c~d 每个点之间连边权 w 的无向边。
//   另有 k 次「免单」机会，每过一次边可以不付这条边的钱（每条边只用一次机会）。
//   求 1 到 n 的最小花费，不通输出 "CreationAugust is a sb!"。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=5669
// 原文件  ：src/class195/Code03_Road1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Road1.cpp -o Code03_1
// 说明    ：状态 = (节点, 已用免单次数)，dijkstra 时每条边走两种转移：
//           正常付费 (v, time) 代价 +w；用掉一次机会 (v, time+1) 代价 +0。
//           注意原 java 是「有 t 组数据」的多测，每组要 clear() 清图。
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

struct Code03_Road1 {

    static const int MAXN = 50001;
    static const int MAXT = MAXN * 10;
    static const int MAXE = MAXN * 20;
    static const int MAXK = 11;
    static const int INF = 1 << 30;
    static inline int t, n, m, k;

    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    inline static int weight[MAXE];
    inline static int cntg;

    inline static int ls[MAXT];
    inline static int rs[MAXT];
    static inline int rootOut, rootIn;
    static inline int cntt;

    inline static int dist[MAXT][MAXK];
    inline static bool vis[MAXT][MAXK];

    // 编号、已用次数、花费
    struct Node {
        int node;
        int time;
        int cost;
        bool operator<(const Node &other) const {
            return cost > other.cost; // 小根堆
        }
    };
    inline static priority_queue<Node> heap;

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

    // 区间 [a,b] <-> 区间 [c,d]，真实边权 w 放在中间那条边上
    static void rangeToRange(int a, int b, int c, int d, int w) {
        int x = ++cntt;
        int y = ++cntt;
        rangeToX(a, b, x, 1, n, rootOut);
        xToRange(y, c, d, 1, n, rootIn);
        addEdge(x, y, w);
    }

    static int dijkstra(int start, int target) {
        for (int i = 1; i <= cntt; i++) {
            for (int j = 0; j <= k; j++) {
                dist[i][j] = INF;
                vis[i][j] = false;
            }
        }
        dist[start][0] = 0;
        heap.push({start, 0, 0});
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int node = cur.node;
            int time = cur.time;
            int cost = cur.cost;
            if (!vis[node][time]) {
                vis[node][time] = true;
                if (node == target) {
                    return cost;
                }
                for (int e = head[node]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    int w = weight[e];
                    // 不用免单
                    if (!vis[v][time] && dist[v][time] > cost + w) {
                        dist[v][time] = cost + w;
                        heap.push({v, time, dist[v][time]});
                    }
                    // 用掉一次免单
                    if (time < k && !vis[v][time + 1] && dist[v][time + 1] > cost) {
                        dist[v][time + 1] = cost;
                        heap.push({v, time + 1, dist[v][time + 1]});
                    }
                }
            }
        }
        return -1;
    }

    static void clear() {
        for (int i = 1; i <= cntt; i++) {
            head[i] = 0;
        }
        cntg = cntt = 0;
        while (!heap.empty()) {
            heap.pop();
        }
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code03_Road1;
    C::t = in.nextInt();
    for (int test = 1; test <= C::t; test++) {
        C::n = in.nextInt();
        C::m = in.nextInt();
        C::k = in.nextInt();
        C::cntt = C::n;
        C::rootOut = C::buildOut(1, C::n);
        C::rootIn = C::buildIn(1, C::n);
        for (int i = 1, a, b, c, d, w; i <= C::m; i++) {
            a = in.nextInt();
            b = in.nextInt();
            c = in.nextInt();
            d = in.nextInt();
            w = in.nextInt();
            C::rangeToRange(a, b, c, d, w);
            C::rangeToRange(c, d, a, b, w);
        }
        int ans = C::dijkstra(1, C::n);
        if (ans == -1) {
            cout << "CreationAugust is a sb!" << '\n';
        } else {
            cout << ans << '\n';
        }
        C::clear();
    }
    return 0;
}
#endif