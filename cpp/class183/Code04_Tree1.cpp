// ============================================================
// 第 183 集 静态点分治-上 · Code04_Tree1
// 题目：距离 <= k 的点对数量（洛谷 P4178 Tree）
// 原文件  ：src/class183/Code04_Tree1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Tree1.cpp -o Code04_Tree1
// 说明    ：ACM 模式，提交时把类名改成 Main。逐行照 Java 版转写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 距离<=k的点对数量，java版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，求出树上两点距离<=k的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
// 1 <= n <= 4 * 10^4
// 0 <= 边权 <= 10^3
// 0 <= k <= 2 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P4178

struct Code04_Tree1 {

    static const int MAXN = 50001;

    inline static int n, k;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int disArr[MAXN];
    inline static int cnta;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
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

    static void dfs(int u, int fa, int dis) {
        if (dis > k) {
            return;
        }
        disArr[++cnta] = dis;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + weight[e]);
            }
        }
    }

    // 从真正的头来到u时，路径权值和为dis
    // 子树u上的点对(x, y)，需要走过，x -> 真正的头 -> y
    // 返回距离<=k的点对数量
    static long long calc(int u, int dis) {
        cnta = 0;
        dfs(u, 0, dis);
        long long ans = 0;
        sort(disArr + 1, disArr + cnta + 1);
        for (int l = 1, r = cnta; l <= r;) {
            if (disArr[l] + disArr[r] <= k) {
                ans += r - l;
                l++;
            } else {
                r--;
            }
        }
        return ans;
    }

    static long long solve(int u) {
        vis[u] = true;
        long long ans = calc(u, 0);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans -= calc(v, weight[e]);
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
    using C = Code04_Tree1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    C::k = in.nextInt();
    printf("%lld\n", C::solve(C::getCentroid(1, 0)));
    return 0;
}
#endif
