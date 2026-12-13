// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code04_Desert1
// 题目：沙漠（洛谷 P3588）
//   n 个数，值域 1~10^9。s 条「第 x 个数确定为 v」，
//   m 条「第 l~r 个数里有 k 个指定位置，这 k 个每个都严格大于其余的数」。
//   求一组合法赋值；有解输出 TAK 和 n 个数，无解输出 NIE。
// 题目链接：https://www.luogu.com.cn/problem/P3588
// 原文件  ：src/class195/Code04_Desert1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Desert1.cpp -o Code04_1
// 说明    ：每个关系建一个虚拟点 vnode，指定的 k 个点 -> vnode（边权 0），
//           vnode -> 每段「剩下的区间」（边权 -1）。
//           拓扑排序时把 atMost[v] 往小里更新，就相当于「v 的上界」；
//           更新后检查是否已经小于自己的确定值或小于 1，是则矛盾。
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

struct Code04_Desert1 {

    static const int MAXN = 100001;
    static const int MAXT = MAXN * 5;
    static const int MAXE = MAXN * 20;
    static const int LIMIT = 1000000000;
    static inline int n, s, m;

    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    inline static int weight[MAXE];
    inline static int cntg;

    inline static int ls[MAXT];
    inline static int rs[MAXT];
    static inline int root;
    static inline int cntt;

    inline static int val[MAXT];       // 确定值，0 表示没确定
    inline static int atMost[MAXT];    // 当前算出来的上界
    inline static int indegree[MAXT];
    inline static int que[MAXT];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
        indegree[v]++;
    }

    // 只有一棵线段树：父 -> 子，代表「一个大区间能分发到每个点」
    static int build(int l, int r) {
        int rt;
        if (l == r) {
            rt = l;
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = build(l, mid);
            rs[rt] = build(mid + 1, r);
            addEdge(rt, ls[rt], 0);
            addEdge(rt, rs[rt], 0);
        }
        return rt;
    }

    static void xToRange(int jobx, int jobl, int jobr, int jobw, int l, int r, int i) {
        if (jobl > jobr) {
            return;
        }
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

    static bool topo() {
        int qi = 1, qsiz = 0;
        for (int i = 1; i <= cntt; i++) {
            if (indegree[i] == 0) {
                que[++qsiz] = i;
            }
            atMost[i] = val[i] == 0 ? LIMIT : val[i];
        }
        while (qi <= qsiz) {
            int u = que[qi++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                if (atMost[v] > atMost[u] + w) {
                    atMost[v] = atMost[u] + w;
                    if ((val[v] != 0 && atMost[v] < val[v]) || atMost[v] < 1) {
                        return false;
                    }
                }
                if (--indegree[v] == 0) {
                    que[++qsiz] = v;
                }
            }
        }
        return qsiz == cntt;
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code04_Desert1;
    C::n = in.nextInt();
    C::s = in.nextInt();
    C::m = in.nextInt();
    C::cntt = C::n;
    C::root = C::build(1, C::n);
    for (int i = 1; i <= C::s; i++) {
        int x = in.nextInt();
        int v = in.nextInt();
        C::val[x] = v;
    }
    for (int i = 1; i <= C::m; i++) {
        int l = in.nextInt();
        int r = in.nextInt();
        int k = in.nextInt();
        int vnode = ++C::cntt;
        for (int j = 1; j <= k; j++) {
            int x = in.nextInt();
            C::addEdge(x, vnode, 0);
            C::xToRange(vnode, l, x - 1, -1, 1, C::n, C::root);
            l = x + 1;
        }
        C::xToRange(vnode, l, r, -1, 1, C::n, C::root);
    }
    bool check = C::topo();
    if (check) {
        cout << "TAK" << '\n';
        for (int i = 1; i <= C::n; i++) {
            cout << C::atMost[i] << " ";
        }
        cout << '\n';
    } else {
        cout << "NIE" << '\n';
    }
    return 0;
}
#endif