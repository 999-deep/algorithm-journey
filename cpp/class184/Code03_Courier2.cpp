// ============================================================
// 第 184 集 静态点分治-下 · Code03_Courier2
// 题目：快递员（同 Code03_Courier1，作者给的 C++ 版）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp
//   1 <= n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4886
// 原文件  ：src/class184/Code03_Courier2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Courier2.cpp -o Code03_Courier2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 快递员，C++版
// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 对于点对(a, b)，假设你选择的中心点为x，那么点对的距离如下
// 点对(a, b)的距离 = a到x的路径权值和 + b到x的路径权值和
// 一共有m个点对，你需要选择中心点x，使得点对距离的最大值尽量小
// 打印这个最小的点对距离最大值
// 1 <= n、m <= 10^5，1 <= 边权 <= 1000，两个距离之和可用 int
// 测试链接 : https://www.luogu.com.cn/problem/P4886

struct Code03_Courier2 {

    static const int MAXN = 100001;
    inline static int n, m;
    inline static int a[MAXN];
    inline static int b[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int tree[MAXN];
    inline static int dist[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e; e = nxt[e]) {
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
            for (int e = head[u]; e; e = nxt[e]) {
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

    static void dfs(int u, int fa, int d, int t) {
        tree[u] = t;
        dist[u] = d;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs(v, u, d + weight[e], t);
            }
        }
    }

    static int compute() {
        int ans = 1000000001;
        int u = getCentroid(1, 0);
        while (!vis[u]) {
            vis[u] = true;
            tree[u] = u;
            dist[u] = 0;
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                dfs(v, u, w, v);
            }
            int maxDist = 0, son = 0;
            for (int i = 1; i <= m; i++) {
                int curDist = dist[a[i]] + dist[b[i]];
                int t1 = tree[a[i]];
                int t2 = tree[b[i]];
                if (maxDist < curDist) {
                    maxDist = curDist;
                    son = (t1 == t2) ? t1 : 0;
                } else if (maxDist == curDist && (t1 != t2 || t1 != son)) {
                    son = 0;
                }
            }
            ans = min(ans, maxDist);
            if (son == 0) {
                break;
            }
            u = getCentroid(son, u);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Courier2;
    cin >> C::n >> C::m;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
