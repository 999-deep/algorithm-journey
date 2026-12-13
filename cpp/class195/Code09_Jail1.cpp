// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code09_Jail1
// 题目：监狱（洛谷 P9520）
//   n 个房间组成一棵树，m 个囚犯各有一个卧室 x 和一个工作室 y（都不同，
//   任意两人不共用卧室、也不共用工作室，但可能一人的卧室是另一人的工作室）。
//   每人只能走最短路，每次指令只让一个囚犯沿一条边移动一步，
//   任何时刻任何房间最多一个囚犯。判断能否完成。
// 题目链接：https://www.luogu.com.cn/problem/P9520
// 原文件  ：src/class195/Code09_Jail1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_Jail1.cpp -o Code09_1
// 说明    ：相对次序 -> 有向图 -> 拓扑判环。
//           先标记谁先走：每个囚犯 p 建一个点，
//           路径上除自己以外的点都要「先离开」（start -> p），
//           路径上除自己以外的点都要「后进入」（p -> end）。
//           对路径每一段用倍增建图（stout = 段->上层，stin = 上层->段）。
//           整体有环则 "No"，无环则 "Yes"。
//           【递归深度】build1 是递归版（链上深度 O(n) 会爆栈），
//           build2 是迭代版，原 java 主函数调用的是 build2，这里保持一致。
//           多组数据，每组结束必须 clear() 清空 8 个数组的用量。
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

struct Code09_Jail1 {

    static const int MAXN = 120001;
    static const int MAXT = MAXN * 50;
    static const int MAXE = MAXN * 200;
    static const int MAXP = 18;
    static inline int t, n, m;

    // 两个标签的编号
    inline static int startTag[MAXN];
    inline static int endTag[MAXN];

    // 原始的树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    static inline int cnt1;

    // 相对次序的关系图
    inline static int indegree[MAXT];
    inline static int head2[MAXT];
    inline static int next2[MAXE];
    inline static int to2[MAXE];
    static inline int cnt2;

    // 树上倍增
    inline static int dep[MAXN];
    inline static int dfn[MAXN];
    inline static int siz[MAXN];
    inline static int stjump[MAXN][MAXP];
    static inline int cntd;

    // 倍增优化建图
    inline static int stout[MAXN][MAXP];
    inline static int stin[MAXN][MAXP];
    static inline int cntt;

    // 拓扑排序判环
    inline static int que[MAXT];

    // 讲解 118，递归改迭代需要的栈
    inline static int ufe[MAXN][3];
    static inline int stacksize, u, fa, e;

    static void push(int uu, int ff, int ee) {
        ufe[stacksize][0] = uu;
        ufe[stacksize][1] = ff;
        ufe[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = ufe[stacksize][0];
        fa = ufe[stacksize][1];
        e = ufe[stacksize][2];
    }

    static void addEdge1(int uu, int vv) {
        next1[++cnt1] = head1[uu];
        to1[cnt1] = vv;
        head1[uu] = cnt1;
    }

    static void addEdge2(int uu, int vv) {
        indegree[vv]++;
        next2[++cnt2] = head2[uu];
        to2[cnt2] = vv;
        head2[uu] = cnt2;
    }

    // 递归版（建树递归深度 O(n)，链状图上会爆栈，实际主函数调用的是下面的迭代版 build2）
    static void build1(int node, int f) {
        dep[node] = dep[f] + 1;
        dfn[node] = ++cntd;
        siz[node] = 1;
        stjump[node][0] = f;
        stout[node][0] = ++cntt;
        addEdge2(startTag[node], cntt);
        addEdge2(startTag[f], cntt);
        stin[node][0] = ++cntt;
        addEdge2(cntt, endTag[node]);
        addEdge2(cntt, endTag[f]);
        for (int p = 1; p < MAXP; p++) {
            stjump[node][p] = stjump[stjump[node][p - 1]][p - 1];
            stout[node][p] = ++cntt;
            addEdge2(stout[node][p - 1], cntt);
            addEdge2(stout[stjump[node][p - 1]][p - 1], cntt);
            stin[node][p] = ++cntt;
            addEdge2(cntt, stin[node][p - 1]);
            addEdge2(cntt, stin[stjump[node][p - 1]][p - 1]);
        }
        for (int ee = head1[node]; ee > 0; ee = next1[ee]) {
            int v = to1[ee];
            if (v != f) {
                build1(v, node);
                siz[node] += siz[v];
            }
        }
    }

    // 迭代版：主函数调这个
    static void build2(int cur, int father) {
        stacksize = 0;
        push(cur, father, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[fa] + 1;
                dfn[u] = ++cntd;
                siz[u] = 1;
                stjump[u][0] = fa;
                stout[u][0] = ++cntt;
                addEdge2(startTag[u], cntt);
                addEdge2(startTag[fa], cntt);
                stin[u][0] = ++cntt;
                addEdge2(cntt, endTag[u]);
                addEdge2(cntt, endTag[fa]);
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                    stout[u][p] = ++cntt;
                    addEdge2(stout[u][p - 1], cntt);
                    addEdge2(stout[stjump[u][p - 1]][p - 1], cntt);
                    stin[u][p] = ++cntt;
                    addEdge2(cntt, stin[u][p - 1]);
                    addEdge2(cntt, stin[stjump[u][p - 1]][p - 1]);
                }
                e = head1[u];
            } else {
                e = next1[e];
            }
            if (e != 0) {
                push(u, fa, e);
                if (to1[e] != fa) {
                    push(to1[e], u, -1);
                }
            } else {
                for (int ei = head1[u]; ei > 0; ei = next1[ei]) {
                    int v = to1[ei];
                    if (v != fa) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static bool isAncestor(int a, int b) {
        return dfn[a] <= dfn[b] && dfn[b] < dfn[a] + siz[a];
    }

    static int kthAncestor(int x, int k) {
        for (int p = 0; p < MAXP; p++) {
            if (((k >> p) & 1) != 0) {
                x = stjump[x][p];
            }
        }
        return x;
    }

    static int nearest(int x, int y) {
        if (isAncestor(y, x)) {
            return kthAncestor(x, dep[x] - dep[y] - 1);
        } else {
            return stjump[y][0];
        }
    }

    // 路径 x~y 上的点：先走完（段->prisoner），再进入（prisoner->段）
    static void pathSet(int x, int y, int prisoner) {
        if (dep[x] < dep[y]) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        addEdge2(startTag[y], prisoner);
        addEdge2(prisoner, endTag[y]);
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[x][p]] >= dep[y]) {
                addEdge2(stout[x][p], prisoner);
                addEdge2(prisoner, stin[x][p]);
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                addEdge2(stout[x][p], prisoner);
                addEdge2(stout[y][p], prisoner);
                addEdge2(prisoner, stin[x][p]);
                addEdge2(prisoner, stin[y][p]);
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        addEdge2(stout[x][0], prisoner);
        addEdge2(prisoner, stin[x][0]);
    }

    // 一个囚犯：卧室 x，工作室 y
    static void link(int x, int y) {
        int prisoner = ++cntt;
        addEdge2(prisoner, startTag[x]);
        addEdge2(prisoner, endTag[x]);
        addEdge2(startTag[y], prisoner);
        addEdge2(endTag[y], prisoner);
        if (stjump[x][0] != y && stjump[y][0] != x) {
            int a = nearest(y, x);
            int b = nearest(x, y);
            pathSet(a, b, prisoner);
        }
    }

    static bool topo() {
        int qi = 1, qsiz = 0;
        for (int i = 1; i <= cntt; i++) {
            if (indegree[i] == 0) {
                que[++qsiz] = i;
            }
        }
        while (qi <= qsiz) {
            int uu = que[qi++];
            for (int ee = head2[uu]; ee > 0; ee = next2[ee]) {
                int v = to2[ee];
                if (--indegree[v] == 0) {
                    que[++qsiz] = v;
                }
            }
        }
        return qsiz == cntt;
    }

    static void clear() {
        for (int i = 1; i <= n; i++) {
            head1[i] = 0;
        }
        for (int i = 1; i <= cntt; i++) {
            head2[i] = indegree[i] = 0;
        }
        cnt1 = cnt2 = cntt = cntd = 0;
        dep[1] = 0;
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code09_Jail1;
    C::t = in.nextInt();
    for (int c = 1; c <= C::t; c++) {
        C::n = in.nextInt();
        C::cntt = C::n << 1;
        for (int i = 1; i <= C::n; i++) {
            C::startTag[i] = i;
            C::endTag[i] = i + C::n;
        }
        for (int i = 1, u, v; i < C::n; i++) {
            u = in.nextInt();
            v = in.nextInt();
            C::addEdge1(u, v);
            C::addEdge1(v, u);
        }
        // C::build1(1, 1);   // 递归版，链上会爆栈
        C::build2(1, 1);
        C::m = in.nextInt();
        for (int i = 1, x, y; i <= C::m; i++) {
            x = in.nextInt();
            y = in.nextInt();
            C::link(x, y);
        }
        bool ans = C::topo();
        cout << (ans ? "Yes" : "No") << '\n';
        C::clear();
    }
    return 0;
}
#endif