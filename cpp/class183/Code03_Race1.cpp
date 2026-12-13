// ============================================================
// 第 183 集 静态点分治-上 · Code03_Race1
// 题目：路径权值和为 k 的最少边数（洛谷 P4149）
// 原文件  ：src/class183/Code03_Race1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code03_Race1.cpp -o Code03_Race1
// 说明    ：ACM 模式，提交时把类名改成 Main。逐行照 Java 版转写；
//           getSize / dfs 用迭代栈，就是为了不依赖大递归栈（见讲解 118）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 路径权值和为k的最少边数，java版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，要求找到路径权值和等于k的简单路径，并且边的数量最小
// 打印这个最小的边数，如果不存在路径权值和等于k的简单路径，那么打印-1
// 注意，本题给定的点的编号从0开始
// 1 <= n <= 2 * 10^5
// 0 <= 边权、k <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P4149

struct Code03_Race1 {

    static const int MAXN = 200001;
    static const int MAXK = 1000001;
    static const int INF = 1000000001;

    inline static int n, k;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // 从u出发到当前子树的节点，收集(路径权值和, 路径边数)
    inline static int curDis[MAXN];
    inline static int curEdge[MAXN];
    inline static int cntc;

    // 从u出发到之前子树的节点，收集路径权值和
    inline static int allDis[MAXN];
    inline static int cnta;

    // dp[s]表示，从u出发到之前子树的节点，路径权值和为s的路径，最少边数是多少
    inline static int dp[MAXK];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack[MAXN][5];
    inline static int u, f, dis, edge, e;
    inline static int stacksize;

    static void push(int u, int f, int dis, int edge, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = dis;
        stack[stacksize][3] = edge;
        stack[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        dis = stack[stacksize][2];
        edge = stack[stacksize][3];
        e = stack[stacksize][4];
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 得到子树大小递归版，java会爆栈，C++可以通过
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // 得到子树大小迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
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
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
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
    static void dfs1(int u, int fa, int dis, int edge) {
        if (dis > k) {
            return;
        }
        curDis[++cntc] = dis;
        curEdge[cntc] = edge;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs1(v, u, dis + weight[e], edge + 1);
            }
        }
    }

    // 收集信息迭代版
    static void dfs2(int cur, int fa, int pathDis, int pathEdge) {
        stacksize = 0;
        push(cur, fa, pathDis, pathEdge, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                if (dis > k) {
                    continue;
                }
                curDis[++cntc] = dis;
                curEdge[cntc] = edge;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, dis, edge, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(to[e], u, dis + weight[e], edge + 1, -1);
                }
            }
        }
    }

    static int calc(int u) {
        int ans = INF;
        cnta = 0;
        dp[0] = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                cntc = 0;
                // dfs1(v, u, weight[e], 1);
                dfs2(v, u, weight[e], 1);
                for (int i = 1; i <= cntc; i++) {
                    ans = min(ans, dp[k - curDis[i]] + curEdge[i]);
                }
                for (int i = 1; i <= cntc; i++) {
                    allDis[++cnta] = curDis[i];
                    dp[curDis[i]] = min(dp[curDis[i]], curEdge[i]);
                }
            }
        }
        for (int i = 1; i <= cnta; i++) {
            dp[allDis[i]] = INF;
        }
        return ans;
    }

    static int solve(int u) {
        vis[u] = true;
        int ans = calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans = min(ans, solve(getCentroid(v, u)));
            }
        }
        return ans;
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
    using C = Code03_Race1;
    C::FastReader in;
    C::n = in.nextInt();
    C::k = in.nextInt();
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt() + 1;
        v = in.nextInt() + 1;
        w = in.nextInt();
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    fill(C::dp, C::dp + C::MAXK, C::INF);
    int ans = C::solve(C::getCentroid(1, 0));
    if (ans == C::INF) {
        ans = -1;
    }
    printf("%d\n", ans);
    return 0;
}
#endif
