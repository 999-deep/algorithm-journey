// ============================================================
// 第 184 集 静态点分治-下 · Code07_ModeString2
// 题目：模式字符串（同 Code07_ModeString1，作者给的 C++ 版）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp
//   多组数据，sum(n), sum(m) <= 10^6，使用 64 位无符号哈希
// 题目链接：https://www.luogu.com.cn/problem/P4075
// 原文件  ：src/class184/Code07_ModeString2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_ModeString2.cpp -o Code07_ModeString2
// 说明    ：ACM 模式，保留文件底部的 main 即可提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 模式字符串，C++版
// 一共有n个点，给定n-1条边，所有节点组成一棵树
// 每个点有点权，是一个大写字母，只考虑大写字母A到Z
// 给定一个长度为m的字符串s，也只由大写字母A到Z组成
// 考虑点对(u, v)的简单路径，把沿途节点的字母拼接起来
// 如果拼接字符串恰好是s重复正数次，那么该点对合法
// 打印合法点对的数量，注意(u, v)和(v, u)是不同的点对
// sum(n), sum(m) <= 10^6。m > n 时无合法路径。
// 测试链接 : https://www.luogu.com.cn/problem/P4075

struct Code07_ModeString2 {

    static const int MAXN = 1000001;
    static constexpr std::uint64_t BASE = 499;
    inline static int t, n, m;

    inline static char val[MAXN];
    inline static char str[MAXN];
    inline static int a[MAXN];
    inline static int b[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static std::uint64_t pre[MAXN];
    inline static std::uint64_t suf[MAXN];

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int curp[MAXN];
    inline static int curs[MAXN];
    inline static int allp[MAXN];
    inline static int alls[MAXN];

    inline static long long ans;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    inline static int parent[MAXN];
    inline static int order[MAXN];

    static void getSize(int root, int fa) {
        int count = 1;
        order[0] = root;
        parent[root] = fa;
        for (int i = 0; i < count; i++) {
            int u = order[i];
            siz[u] = 1;
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v != parent[u] && !vis[v]) {
                    parent[v] = u;
                    order[count++] = v;
                }
            }
        }
        for (int i = count - 1; i > 0; i--) {
            int u = order[i];
            siz[parent[u]] += siz[u];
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

    struct PathState {
        std::uint64_t hash;
        int node, parent, depth;
    };

    inline static PathState pathStack[MAXN];

    static int collect(int root, int fa, std::uint64_t centerHash) {
        int size = 0;
        int maxDepth = 0;
        pathStack[size++] = {centerHash, root, fa, 2};
        while (size > 0) {
            const auto [previousHash, u, from, depth] = pathStack[--size];
            const std::uint64_t hash = previousHash * BASE + (val[u] - 'A' + 1);
            const int slot = (depth - 1) % m;
            if (hash == pre[depth]) {
                curp[slot + 1]++;
                ans += alls[m - slot];
            }
            if (hash == suf[depth]) {
                curs[slot + 1]++;
                ans += allp[m - slot];
            }
            maxDepth = max(maxDepth, depth);
            for (int e = head[u]; e; e = nxt[e]) {
                const int v = to[e];
                if (v != from && !vis[v]) {
                    pathStack[size++] = {hash, v, u, depth + 1};
                }
            }
        }
        return maxDepth;
    }

    static void calc(int u) {
        int maxDep = 0;
        allp[1] = alls[1] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                int curDep = min(collect(v, u, val[u] - 'A' + 1), m);
                for (int i = 1; i <= curDep; i++) {
                    allp[i] += curp[i];
                    alls[i] += curs[i];
                    curp[i] = curs[i] = 0;
                }
                maxDep = max(maxDep, curDep);
            }
        }
        for (int i = 1; i <= maxDep; i++) {
            allp[i] = alls[i] = 0;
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

    static void prepare() {
        cntg = 0;
        ans = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
            vis[i] = false;
        }
        for (int i = 1; i < n; i++) {
            addEdge(a[i], b[i]);
            addEdge(b[i], a[i]);
        }
        std::uint64_t tmp = 1;
        for (int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1] + tmp * (str[(i - 1) % m + 1] - 'A' + 1);
            suf[i] = suf[i - 1] + tmp * (str[m - (i - 1) % m] - 'A' + 1);
            tmp = tmp * BASE;
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_ModeString2;
    cin >> C::t;
    for (int k = 1; k <= C::t; k++) {
        cin >> C::n >> C::m;
        for (int i = 1; i <= C::n; i++) {
            cin >> C::val[i];
        }
        for (int i = 1; i < C::n; i++) {
            cin >> C::a[i] >> C::b[i];
        }
        for (int i = 1; i <= C::m; i++) {
            cin >> C::str[i];
        }
        if (C::m > C::n) {
            cout << 0 << '\n';
            continue;
        }
        C::prepare();
        C::solve(C::getCentroid(1, 0));
        cout << C::ans << '\n';
    }
    return 0;
}
#endif
