// ============================================================
// 第 183 集 静态点分治-上 · Code06_Maschera2
// 题目：所有合法路径的魔力和（洛谷 P5351）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code06_Maschera2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code06_Maschera2.cpp -o Code06_Maschera2
// 说明    ：ACM 模式，提交时把类名改成 Main。与 1 版逻辑一致，
//           保留递归 getSize / dfs，maxv/edge 收成 Node 再 std::sort。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 所有合法路径的魔力和，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定两个整数l、r，对于点对(x, y)，考虑两点之间的简单路径
// 如果路径的边数在[l, r]范围内，则该路径视为合法
// 一条路径的魔力值 = 该路径上所有边权的最大值
// 计算所有合法路径的魔力值之和
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是不同的点对
// 1 <= n、边权 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5351

struct Code06_Maschera2 {

    struct Node {
        int maxv, edge;
    };

    static const int MAXN = 100002;

    inline static int n, l, r;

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
        return a.maxv < b.maxv;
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
        while (i <= r + 1) {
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

    static void dfs(int u, int fa, int maxv, int edge) {
        if (edge > r) {
            return;
        }
        arr[++cnta] = {maxv, edge};
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, max(maxv, weight[e]), edge + 1);
            }
        }
    }

    static long long calc(int u, int maxv, int edge) {
        cnta = 0;
        dfs(u, 0, maxv, edge);
        sort(arr + 1, arr + cnta + 1, NodeCmp);
        long long ans = 0;
        for (int i = 1; i <= cnta; i++) {
            ans += 1LL * arr[i].maxv * (sum(r - arr[i].edge) - sum(l - arr[i].edge - 1));
            add(arr[i].edge, 1);
        }
        for (int i = 1; i <= cnta; i++) {
            add(arr[i].edge, -1);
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
    using C = Code06_Maschera2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::l >> C::r;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    long long ans = C::solve(C::getCentroid(1, 0));
    cout << (ans << 1) << '\n';
    return 0;
}
#endif
