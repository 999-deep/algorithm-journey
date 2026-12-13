// ============================================================
// 第 183 集 静态点分治-上 · Code04_Tree2
// 题目：距离 <= k 的点对数量（洛谷 P4178 Tree）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code04_Tree2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Tree2.cpp -o Code04_Tree2
// 说明    ：ACM 模式，提交时把类名改成 Main。逻辑与 1 版完全一致，输入换成 cin。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 距离<=k的点对数量，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，求出树上两点距离<=k的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
// 1 <= n <= 4 * 10^4
// 0 <= 边权 <= 10^3
// 0 <= k <= 2 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P4178

struct Code04_Tree2 {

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
};

#ifndef NO_MAIN
int main() {
    using C = Code04_Tree2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    cin >> C::k;
    cout << C::solve(C::getCentroid(1, 0)) << '\n';
    return 0;
}
#endif
