// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code06_Centroids
// 题目：哪些点可以改造成重心
//   给定一棵 n 个点的树，可以随便删掉一条边、再随便加上一条边；
//   打印所有能通过这种方式变成重心的点（输出 n 个 0/1）
// 题目链接：https://www.luogu.com.cn/problem/CF708C
// 题目链接：https://codeforces.com/problemset/problem/708/C
// 原文件  ：src/class123/Code06_Centroids.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Centroids.cpp -o Code06_Centroids
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
//           深链上递归 dfs 需要大栈，见 md 的移植要点。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_Centroids {

    static const int MAXN = 400001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    // size[i]: i内部，整棵子树大小
    inline static int size[MAXN];

    // maxsub[i]: i内部，最大子树，是i节点的哪个儿子拥有，记录节点编号
    inline static int maxsub[MAXN];

    // inner1[i]: i内部，<=n/2且第一大的子树是多大，记录大小
    inline static int inner1[MAXN];

    // inner2[i]: i内部，<=n/2且第二大的子树是多大，记录大小
    inline static int inner2[MAXN];

    // 注意: inner1[i]和inner2[i]，所代表的子树一定要来自i的不同儿子

    // choose[i]: inner1[i]所代表的子树，是i节点的哪个儿子拥有，记录节点编号
    inline static int choose[MAXN];

    // outer[i]: i外部，<=n/2且第一大的子树是多大，记录大小
    inline static int outer[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(maxsub + 1, maxsub + n + 1, 0);
        fill(choose + 1, choose + n + 1, 0);
        fill(inner1 + 1, inner1 + n + 1, 0);
        fill(inner2 + 1, inner2 + n + 1, 0);
        fill(outer + 1, outer + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void dfs1(int u, int f) {
        size[u] = 1;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs1(v, u);
                size[u] += size[v];
                if (size[maxsub[u]] < size[v]) {
                    maxsub[u] = v;
                }
                int innerSize = size[v] <= n / 2 ? size[v] : inner1[v];
                if (inner1[u] < innerSize) {
                    choose[u] = v;
                    inner2[u] = inner1[u];
                    inner1[u] = innerSize;
                } else if (inner2[u] < innerSize) {
                    inner2[u] = innerSize;
                }
            }
        }
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                if (n - size[v] <= n / 2) {
                    outer[v] = n - size[v];
                } else if (choose[u] != v) {
                    outer[v] = max(outer[u], inner1[u]);
                } else {
                    outer[v] = max(outer[u], inner2[u]);
                }
                dfs2(v, u);
            }
        }
    }

    static bool check(int u) {
        if (size[maxsub[u]] > n / 2) {
            return size[maxsub[u]] - inner1[maxsub[u]] <= n / 2;
        }
        if (n - size[u] > n / 2) {
            return n - size[u] - outer[u] <= n / 2;
        }
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code06_Centroids::n;
    Code06_Centroids::build();
    for (int i = 1, u, v; i < Code06_Centroids::n; i++) {
        cin >> u >> v;
        Code06_Centroids::addEdge(u, v);
        Code06_Centroids::addEdge(v, u);
    }
    Code06_Centroids::dfs1(1, 0);
    Code06_Centroids::dfs2(1, 0);
    for (int i = 1; i <= Code06_Centroids::n; i++) {
        cout << (Code06_Centroids::check(i) ? "1 " : "0 ");
    }
    cout << '\n';
    return 0;
}
#endif