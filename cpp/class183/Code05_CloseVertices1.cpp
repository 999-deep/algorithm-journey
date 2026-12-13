// ============================================================
// 第 183 集 静态点分治-上 · Code05_CloseVertices1
// 题目：相近点对的数量（洛谷 CF293E / Codeforces 293E）
// 原文件  ：src/class183/Code05_CloseVertices1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_CloseVertices1.cpp -o Code05_CloseVertices1
// 说明    ：ACM 模式，提交时把类名改成 Main。逐行照 Java 版转写；
//           手写快排同时交换 disArr / edgeArr 两个平行数组，再用树状数组数边数。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 相近点对的数量，java版
// 一共有n个节点，所有节点组成一棵树，1号节点是树头
// 从2号点开始，给定每个点的父节点编号、与父节点之间无向边的边权
// 给定两个整数limitl、limitw，要求两点之间的简单路径满足如下关系
// 路径权值和 <= limitw、路径边数 <= limitl，求出这样的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
// 1 <= limitl <= n <= 10^5    0 <= limitw <= 10^9    0 <= 边权 <= 10^4
// 测试链接 : https://www.luogu.com.cn/problem/CF293E
// 测试链接 : https://codeforces.com/problemset/problem/293/E

struct Code05_CloseVertices1 {

    static const int MAXN = 100002;

    inline static int n, limitl, limitw;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int disArr[MAXN];
    inline static int edgeArr[MAXN];
    inline static int cnta;

    // 树状数组
    // 下标是边数，统计节点个数
    // 但是注意，边数从0开始，而树状数组的下标从1开始
    // 所以每次的入参i，需要i++进行平移
    inline static int tree[MAXN];

    static void sort(int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = disArr[(l + r) >> 1], tmp;
        while (i <= j) {
            while (disArr[i] < pivot) i++;
            while (disArr[j] > pivot) j--;
            if (i <= j) {
                tmp = disArr[i]; disArr[i] = disArr[j]; disArr[j] = tmp;
                tmp = edgeArr[i]; edgeArr[i] = edgeArr[j]; edgeArr[j] = tmp;
                i++; j--;
            }
        }
        sort(l, j);
        sort(i, r);
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int i, int v) {
        i++; // 平移
        while (i <= limitl + 1) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    static int sum(int i) {
        i++; // 平移
        int ret = 0;
        while (i > 0) {
            ret += tree[i];
            i -= lowbit(i);
        }
        return ret;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroid(int u, int fa) {
        getSize(u, fa);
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

    static void dfs(int u, int fa, int dis, int edge) {
        if (dis > limitw || edge > limitl) {
            return;
        }
        disArr[++cnta] = dis;
        edgeArr[cnta] = edge;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + weight[e], edge + 1);
            }
        }
    }

    // 从真正的头来到u时，路径权值和为dis，边的数量为edge
    // 子树u上的点对(x, y)，需要走过，x -> 真正的头 -> y
    // 返回 路径权值和<=limitw、路径边数<=limitwl 的点对数量
    static long long calc(int u, int dis, int edge) {
        cnta = 0;
        dfs(u, 0, dis, edge);
        sort(1, cnta);
        for (int i = 1; i <= cnta; i++) {
            add(edgeArr[i], 1);
        }
        long long ans = 0;
        for (int l = 1, r = cnta; l <= r;) {
            if (disArr[l] + disArr[r] <= limitw) {
                add(edgeArr[l], -1);
                ans += sum(limitl - edgeArr[l]);
                l++;
            } else {
                add(edgeArr[r], -1);
                r--;
            }
        }
        return ans;
    }

    static long long solve(int u) {
        vis[u] = true;
        long long ans = calc(u, 0, 0);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans -= calc(v, weight[e], 1);
                ans += solve(getCentroid(v, u));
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
    using C = Code05_CloseVertices1;
    C::FastReader in;
    C::n = in.nextInt();
    C::limitl = in.nextInt();
    C::limitw = in.nextInt();
    for (int i = 2, fa, w; i <= C::n; i++) {
        fa = in.nextInt();
        w = in.nextInt();
        C::addEdge(i, fa, w);
        C::addEdge(fa, i, w);
    }
    printf("%lld\n", C::solve(C::getCentroid(1, 0)));
    return 0;
}
#endif
