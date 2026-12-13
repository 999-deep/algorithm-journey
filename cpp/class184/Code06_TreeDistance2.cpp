// ============================================================
// 第 184 集 静态点分治-下 · Code06_TreeDistance2
// 题目：支配点对距离（同 Code06_TreeDistance1，作者给的 C++ 版）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp
//   1 <= n <= 2 * 10^5，1 <= m <= 10^6，1 <= 边权 <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P9678
// 原文件  ：src/class184/Code06_TreeDistance2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_TreeDistance2.cpp -o Code06_TreeDistance2
//           大数组加 -Wl,--stack,268435456
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 支配点对距离，C++版
// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 节点i到节点j的简单路径，边权的累加和，定义为dist(i, j)
// 编号区间[x, y]，考虑所有点对(a, b)，要求 x <= a < b <= y
// 如果dist(a, b)是所有情况中最小的，则称(a, b)为区间[x, y]的支配点对
// 也可以说，区间[x, y]的支配点对距离为dist(a, b)
// 特别的，如果x == y，那么不存在满足要求的点对，此时支配点对距离为-1
// 一共有m次查询，格式 x y : 保证x <= y，打印[x, y]的支配点对距离
// 1 <= n <= 2 * 10^5    1 <= m <= 10^6    1 <= 边权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P9678

struct Code06_TreeDistance2 {

    struct Query {
        int x, y, id;
    };

    struct Pair {
        int a, b;
        long long dist;
    };

    static bool QueryCmp(const Query& q1, const Query& q2) {
        return q1.y < q2.y;
    }

    static bool PairCmp(const Pair& p1, const Pair& p2) {
        return p1.b < p2.b;
    }

    static const int MAXN = 200001;
    static const int MAXM = 1000001;
    static const int MAXP = 10000001;
    static const long long INF = 1LL << 60;
    inline static int n, m;
    inline static Query queryArr[MAXM];

    inline static Pair pairArr[MAXP];
    inline static int cntp;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static long long dist[MAXN];
    inline static int nodeArr[MAXN];
    inline static int cnta;

    inline static int sta[MAXN];
    inline static int top;

    inline static long long minTree[MAXN << 2];
    inline static long long ansArr[MAXM];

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

    static void dfs(int u, int fa, long long dis) {
        dist[u] = dis;
        nodeArr[++cnta] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, dis + w);
            }
        }
    }

    static void stackAdd(int cur) {
        while (top > 0 && dist[sta[top]] >= dist[cur]) {
            pairArr[++cntp] = { min(sta[top], cur), max(sta[top], cur), dist[sta[top]] + dist[cur] };
            top--;
        }
        sta[++top] = cur;
    }

    static void calc(int u) {
        cnta = 0;
        dfs(u, 0, 0);
        sort(nodeArr + 1, nodeArr + cnta + 1);
        top = 0;
        for (int i = 1; i <= cnta; i++) {
            stackAdd(nodeArr[i]);
        }
        top = 0;
        for (int i = cnta; i >= 1; i--) {
            stackAdd(nodeArr[i]);
        }
    }

    static void solve(int u) {
        vis[u] = true;
        calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                solve(getCentroid(v, u));
            }
        }
    }

    static void up(int i) {
        minTree[i] = min(minTree[i << 1], minTree[i << 1 | 1]);
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            minTree[i] = INF;
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
    }

    static void update(int jobi, long long jobv, int l, int r, int i) {
        if (l == r) {
            minTree[i] = min(minTree[i], jobv);
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                update(jobi, jobv, l, mid, i << 1);
            } else {
                update(jobi, jobv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }

    static long long query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return minTree[i];
        }
        // 作者原代码在函数里也写了局部变量 ans，这里改成 res，避免和答案数组混淆
        long long res = INF;
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            res = min(res, query(jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            res = min(res, query(jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return res;
    }

    static void compute() {
        solve(getCentroid(1, 0));
        sort(queryArr + 1, queryArr + m + 1, QueryCmp);
        sort(pairArr + 1, pairArr + cntp + 1, PairCmp);
        build(1, n, 1);
        for (int i = 1, j = 1; i <= m; i++) {
            for (; j <= cntp && pairArr[j].b <= queryArr[i].y; j++) {
                update(pairArr[j].a, pairArr[j].dist, 1, n, 1);
            }
            if (queryArr[i].x == queryArr[i].y) {
                ansArr[queryArr[i].id] = -1;
            } else {
                ansArr[queryArr[i].id] = query(queryArr[i].x, queryArr[i].y, 1, n, 1);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_TreeDistance2;
    cin >> C::n;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::queryArr[i].x >> C::queryArr[i].y;
        C::queryArr[i].id = i;
    }
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ansArr[i] << '\n';
    }
    return 0;
}
#endif
