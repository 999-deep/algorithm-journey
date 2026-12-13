// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code05_Bomb1
// 题目：炸弹（洛谷 P5025）
//   n 个炸弹在一条直线上，给出坐标 xi 和爆炸半径 ri（坐标严格递增）。
//   炸弹 i 炸了会引爆范围内所有炸弹，连锁传播。
//   query(i) = i 引爆后总共炸掉多少个（含自己），求 sum i*query(i) mod 1e9+7。
// 题目链接：https://www.luogu.com.cn/problem/P5025
// 原文件  ：src/class195/Code05_Bomb1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Bomb1.cpp -o Code05_1
// 说明    ：线段树优化建图（这一题是「区间 -> 点」，所以树边是 子 -> 父），
//           每个点 i 连向自己爆炸范围的整段区间。
//           建完图跑 Tarjan 缩点，同一个 SCC 内能互相引爆；
//           每个 SCC 记录它覆盖的最左/最右真实位置，缩点后按拓扑序递推，
//           最后 query(i) = mostr[belong[i]] - mostl[belong[i]] + 1。
//           【递归深度】tarjan1 是递归版，n 最大 5*10^5，链状图会爆栈，
//           所以原 java 主函数里调的是迭代版 tarjan2，这里保留两版、同样调 tarjan2。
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

struct Code05_Bomb1 {

    static const int MAXN = 500001;
    static const int MAXT = MAXN * 5;
    static const int MAXE = MAXN * 20;
    static const int INF = 1 << 30;
    static const int MOD = 1000000007;
    static inline int n;

    inline static long long location[MAXN];
    inline static long long radius[MAXN];

    // 存一份原图边，建完 SCC 后要拿它重建缩点图
    inline static int a[MAXE];
    inline static int b[MAXE];
    static inline int cnte;

    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    static inline int cntg;

    inline static int rangel[MAXT];
    inline static int ranger[MAXT];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    static inline int root;
    static inline int cntt;

    inline static int dfn[MAXT];
    inline static int low[MAXT];
    static inline int cntd;
    inline static int sta[MAXT];
    static inline int top;

    inline static int belong[MAXT];
    inline static int mostl[MAXT];
    inline static int mostr[MAXT];
    static inline int sccCnt;

    // 迭代版需要的栈，讲解 118 讲了递归改迭代的技巧
    inline static int stk[MAXT][3];
    static inline int u, status, e;
    static inline int stacksize;

    static void push(int uu, int ss, int ee) {
        stk[stacksize][0] = uu;
        stk[stacksize][1] = ss;
        stk[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stk[stacksize][0];
        status = stk[stacksize][1];
        e = stk[stacksize][2];
    }

    static void addEdge(int uu, int vv) {
        nxt[++cntg] = head[uu];
        to[cntg] = vv;
        head[uu] = cntg;
    }

    static void saveEdge(int uu, int vv) {
        a[++cnte] = uu;
        b[cnte] = vv;
    }

    // 第一个 >= num 的位置，不存在返回 n+1
    static int lower(long long num) {
        int l = 1, r = n, mid, ans = n + 1;
        while (l <= r) {
            mid = (l + r) >> 1;
            if (location[mid] >= num) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    // 区间 -> 点 的线段树：子 -> 父
    static int build(int l, int r) {
        int rt;
        if (l == r) {
            rt = l;
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = build(l, mid);
            rs[rt] = build(mid + 1, r);
            addEdge(ls[rt], rt);
            addEdge(rs[rt], rt);
            saveEdge(ls[rt], rt);
            saveEdge(rs[rt], rt);
        }
        rangel[rt] = l;
        ranger[rt] = r;
        return rt;
    }

    static void rangeToX(int jobl, int jobr, int jobx, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            addEdge(i, jobx);
            saveEdge(i, jobx);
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

    // 递归版（n 大时会爆栈，仅作对照）
    static void tarjan1(int node) {
        dfn[node] = low[node] = ++cntd;
        sta[++top] = node;
        for (int ee = head[node]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[node] = min(low[node], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[node] = min(low[node], dfn[v]);
                }
            }
        }
        if (dfn[node] == low[node]) {
            sccCnt++;
            mostl[sccCnt] = INF;
            mostr[sccCnt] = -INF;
            int pp;
            do {
                pp = sta[top--];
                belong[pp] = sccCnt;
                mostl[sccCnt] = min(mostl[sccCnt], rangel[pp]);
                mostr[sccCnt] = max(mostr[sccCnt], ranger[pp]);
            } while (pp != node);
        }
    }

    // 迭代版：主函数调这个
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    mostl[sccCnt] = INF;
                    mostr[sccCnt] = -INF;
                    int pp;
                    do {
                        pp = sta[top--];
                        belong[pp] = sccCnt;
                        mostl[sccCnt] = min(mostl[sccCnt], rangel[pp]);
                        mostr[sccCnt] = max(mostr[sccCnt], ranger[pp]);
                    } while (pp != u);
                }
            }
        }
    }

    // 缩点重建图
    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= cnte; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 != scc2) {
                addEdge(scc1, scc2);
            }
        }
    }

    // Tarjan 的 SCC 编号本身就是反拓扑序，从大到小递推即可
    static void dpOnDAG() {
        for (int i = sccCnt; i > 0; i--) {
            for (int ee = head[i]; ee > 0; ee = nxt[ee]) {
                int v = to[ee];
                mostl[v] = min(mostl[v], mostl[i]);
                mostr[v] = max(mostr[v], mostr[i]);
            }
        }
    }

    static int query(int node) {
        int scc = belong[node];
        int num = mostr[scc] - mostl[scc] + 1;
        return num;
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code05_Bomb1;
    C::n = in.nextInt();
    C::cntt = C::n;
    for (int i = 1; i <= C::n; i++) {
        C::location[i] = in.nextLong();
        C::radius[i] = in.nextLong();
    }
    C::root = C::build(1, C::n);
    for (int i = 1; i <= C::n; i++) {
        int l = C::lower(C::location[i] - C::radius[i]);
        int r = C::lower(C::location[i] + C::radius[i] + 1) - 1;
        C::rangeToX(l, r, i, 1, C::n, C::root);
    }
    for (int i = 1; i <= C::cntt; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);   // 递归版，会爆栈
            C::tarjan2(i);
        }
    }
    C::condense();
    C::dpOnDAG();
    long long ans = 0;
    for (int i = 1; i <= C::n; i++) {
        ans = (ans + 1LL * C::query(i) * i) % C::MOD;
    }
    cout << ans << '\n';
    return 0;
}
#endif