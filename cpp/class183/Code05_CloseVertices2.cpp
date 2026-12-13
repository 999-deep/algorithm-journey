// ============================================================
// 第 183 集 静态点分治-上 · Code05_CloseVertices2
// 题目：相近点对的数量（洛谷 CF293E / Codeforces 293E）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code05_CloseVertices2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_CloseVertices2.cpp -o Code05_CloseVertices2
// 说明    ：ACM 模式，提交时把类名改成 Main。逻辑与 1 版一致，
//           (dis, edge) 从两个平行数组改成 Node 数组 + std::sort。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 相近点对的数量，C++版
// 一共有n个节点，所有节点组成一棵树，1号节点是树头
// 从2号点开始，给定每个点的父节点编号、与父节点之间无向边的边权
// 给定两个整数limitl、limitw，要求两点之间的简单路径满足如下关系
// 路径权值和 <= limitw、路径边数 <= limitl，求出这样的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
// 1 <= limitl <= n <= 10^5    0 <= limitw <= 10^9    0 <= 边权 <= 10^4
// 测试链接 : https://www.luogu.com.cn/problem/CF293E
// 测试链接 : https://codeforces.com/problemset/problem/293/E

struct Code05_CloseVertices2 {

    struct Node {
        int dis, edge;
    };

    static const int MAXN = 100002;

    inline static int n, limitl, limitw;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static Node arr[MAXN];
    inline static int cnta;

    inline static int tree[MAXN];

    static bool NodeCmp(const Node& a, const Node& b) {
        return a.dis < b.dis;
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
        i++;
        while (i <= limitl + 1) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    static int sum(int i) {
        i++;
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
        arr[++cnta] = {dis, edge};
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + weight[e], edge + 1);
            }
        }
    }

    static long long calc(int u, int dis, int edge) {
        cnta = 0;
        dfs(u, 0, dis, edge);
        sort(arr + 1, arr + cnta + 1, NodeCmp);
        for (int i = 1; i <= cnta; i++) {
            add(arr[i].edge, 1);
        }
        long long ans = 0;
        for (int l = 1, r = cnta; l <= r;) {
            if (arr[l].dis + arr[r].dis <= limitw) {
                add(arr[l].edge, -1);
                ans += sum(limitl - arr[l].edge);
                l++;
            } else {
                add(arr[r].edge, -1);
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
};

#ifndef NO_MAIN
int main() {
    using C = Code05_CloseVertices2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::limitl >> C::limitw;
    for (int i = 2, fa, w; i <= C::n; i++) {
        cin >> fa >> w;
        C::addEdge(i, fa, w);
        C::addEdge(fa, i, w);
    }
    cout << C::solve(C::getCentroid(1, 0)) << '\n';
    return 0;
}
#endif
