// ============================================================
// 第 183 集 静态点分治-上 · Code01_Ratio2
// 题目：聪聪可可（洛谷 P2634）· 作者给出的 C++ 版
// 原文件  ：src/class183/Code01_Ratio2.java（内容即作者 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Ratio2.cpp -o Code01_Ratio2
// 说明    ：ACM 模式，提交时把类名改成 Main。逻辑与 1 版完全一致，
//           只把输入换成 cin；这里收进 struct 以便与其它文件一起 include。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 聪聪可可，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 如果点对(u, v)的简单路径权值和能被3整除，则称这个点对是合法的
// 认为点对(x, x)的简单路径权值和是0，并且认为(x, y)和(y, x)是不同的点对
// 打印(合法点对的数量 / 点对的总数量)的最简分数形式
// 1 <= n、边权 <= 2 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P2634

struct Code01_Ratio2 {

    static const int MAXN = 20001;

    inline static int n;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int cur[3];
    inline static int all[3];

    static int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }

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
        cur[dis % 3]++;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + weight[e]);
            }
        }
    }

    static int calc(int u) {
        int ans = 1;
        all[0] = all[1] = all[2] = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (!vis[v]) {
                cur[0] = cur[1] = cur[2] = 0;
                dfs(v, u, w);
                ans += all[0] * cur[0] * 2 + all[1] * cur[2] * 2 + all[2] * cur[1] * 2 + cur[0] * 2;
                all[0] += cur[0];
                all[1] += cur[1];
                all[2] += cur[2];
            }
        }
        return ans;
    }

    static int solve(int u) {
        int ans = 0;
        vis[u] = true;
        ans += calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans += solve(getCentroid(v, u));
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code01_Ratio2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    int centroid = C::getCentroid(1, 0);
    int a = C::solve(centroid);
    int b = C::n * C::n;
    int c = C::gcd(a, b);
    a /= c;
    b /= c;
    cout << a << "/" << b << '\n';
    return 0;
}
#endif
