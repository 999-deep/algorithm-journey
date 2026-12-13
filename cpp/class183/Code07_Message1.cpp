// ============================================================
// 第 183 集 静态点分治-上 · Code07_Message1
// 题目：消息传递（洛谷 P6626）· 多组数据，查询与 x 距离恰好为 k 的点数
// 原文件  ：src/class183/Code07_Message1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code07_Message1.cpp -o Code07_Message1
// 说明    ：ACM 模式，提交时把类名改成 Main。逐行照 Java 版转写；
//           getSize / dfs 用迭代栈，避开深递归（见讲解 118）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 消息传递，java版
// 一共有n个节点，给定n-1条边，每条边的权值为1，所有节点组成一棵树
// 一共有m条查询，格式 x k : 打印有多少点与x的距离恰好为k
// 1 <= n、m <= 10^5
// 0 <= k < n
// 测试链接 : https://www.luogu.com.cn/problem/P6626

struct Code07_Message1 {

    static const int MAXN = 100001;

    inline static int t, n, m;

    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    inline static int headq[MAXN];
    inline static int nextq[MAXN];
    inline static int dis[MAXN];
    inline static int qid[MAXN];
    inline static int cntq;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // nodeCnt[i] = j，表示从u往下走i条边，一共能找到j个点
    inline static int nodeCnt[MAXN];
    inline static int maxEdge;

    inline static int needArr[MAXN];
    inline static int qidArr[MAXN];
    inline static int cnta;

    inline static int ans[MAXN];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack[MAXN][4];
    inline static int u, f, edge, e;
    inline static int stacksize;

    static void push(int u, int f, int edge, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = edge;
        stack[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        edge = stack[stacksize][2];
        e = stack[stacksize][3];
    }

    static void addEdge(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addQuery(int u, int k, int id) {
        nextq[++cntq] = headq[u];
        dis[cntq] = k;
        qid[cntq] = id;
        headq[u] = cntq;
    }

    // 得到子树大小递归版，java会爆栈，C++可以通过
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // 得到子树大小迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = headg[u];
            } else {
                e = nextg[e];
            }
            if (e != 0) {
                push(u, f, 0, e);
                int v = tog[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, -1);
                }
            } else {
                for (int ei = headg[u]; ei > 0; ei = nextg[ei]) {
                    int v = tog[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = headg[u]; e > 0; e = nextg[e]) {
                int v = tog[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    // 收集信息递归版，java会爆栈，C++可以通过
    static void dfs1(int u, int fa, int edge) {
        nodeCnt[edge]++;
        maxEdge = max(maxEdge, edge);
        for (int e = headq[u]; e > 0; e = nextq[e]) {
            if (dis[e] >= edge) {
                needArr[++cnta] = dis[e] - edge;
                qidArr[cnta] = qid[e];
            }
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                dfs1(v, u, edge + 1);
            }
        }
    }

    // 收集信息迭代版
    static void dfs2(int cur, int fa, int edg) {
        stacksize = 0;
        push(cur, fa, edg, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                nodeCnt[edge]++;
                maxEdge = max(maxEdge, edge);
                for (int e = headq[u]; e > 0; e = nextq[e]) {
                    if (dis[e] >= edge) {
                        needArr[++cnta] = dis[e] - edge;
                        qidArr[cnta] = qid[e];
                    }
                }
                e = headg[u];
            } else {
                e = nextg[e];
            }
            if (e != 0) {
                push(u, f, edge, e);
                int v = tog[e];
                if (v != f && !vis[v]) {
                    push(tog[e], u, edge + 1, -1);
                }
            }
        }
    }

    static void calc(int u, int edge, int effect) {
        cnta = 0;
        maxEdge = 0;
        // dfs1(u, 0, edge);
        dfs2(u, 0, edge);
        for (int i = 1; i <= cnta; i++) {
            ans[qidArr[i]] += nodeCnt[needArr[i]] * effect;
        }
        for (int v = 0; v <= maxEdge; v++) {
            nodeCnt[v] = 0;
        }
    }

    static void solve(int u) {
        vis[u] = true;
        calc(u, 0, 1);
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (!vis[v]) {
                calc(v, 1, -1);
                solve(getCentroid(v, u));
            }
        }
    }

    static void prepare() {
        cntg = 0;
        cntq = 0;
        for (int i = 1; i <= n; i++) {
            headg[i] = 0;
            headq[i] = 0;
            vis[i] = false;
        }
        for (int i = 1; i <= m; i++) {
            ans[i] = 0;
        }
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
    using C = Code07_Message1;
    C::FastReader in;
    C::t = in.nextInt();
    for (int c = 1; c <= C::t; c++) {
        C::n = in.nextInt();
        C::m = in.nextInt();
        C::prepare();
        for (int i = 1, u, v; i < C::n; i++) {
            u = in.nextInt();
            v = in.nextInt();
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        for (int i = 1, x, k; i <= C::m; i++) {
            x = in.nextInt();
            k = in.nextInt();
            C::addQuery(x, k, i);
        }
        C::solve(C::getCentroid(1, 0));
        for (int i = 1; i <= C::m; i++) {
            printf("%d\n", C::ans[i]);
        }
    }
    return 0;
}
#endif
