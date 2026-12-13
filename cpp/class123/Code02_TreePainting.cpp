// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code02_TreePainting
// 题目：染色的最大收益
//   给定一棵 n 个点的树，初始时所有节点全是白点。第一次操作可以选任意点染黑，
//   以后每次操作必须选已染黑点的相邻点继续染黑，直到所有点染完；
//   每次获得「当前被染色点的白色连通块大小」作为收益，返回最大收益和
// 题目链接：https://www.luogu.com.cn/problem/CF1187E
// 原文件  ：src/class123/Code02_TreePainting.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TreePainting.cpp -o Code02_TreePainting
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TreePainting {

    static const int MAXN = 200001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int size[MAXN];

    inline static long long dp[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(size + 1, size + n + 1, 0);
        fill(dp + 1, dp + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    // dp[i]更新成
    // 节点i作为自己这棵子树最先染的点，染完子树后，收益是多少
    static void dfs1(int u, int f) {
        size[u] = 1;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs1(v, u);
                size[u] += size[v];
                dp[u] += dp[v];
            }
        }
        dp[u] += size[u];
    }

    // dp[i]更新成
    // 节点i作为整棵树最先染的点，染完整棵树后，收益是多少
    static void dfs2(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp[v] = dp[u] + n - size[v] - size[v];
                dfs2(v, u);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code02_TreePainting::n;
    Code02_TreePainting::build();
    for (int i = 1, u, v; i < Code02_TreePainting::n; i++) {
        cin >> u >> v;
        Code02_TreePainting::addEdge(u, v);
        Code02_TreePainting::addEdge(v, u);
    }
    Code02_TreePainting::dfs1(1, 0);
    Code02_TreePainting::dfs2(1, 0);
    long long ans = 0;
    for (int i = 1; i <= Code02_TreePainting::n; i++) {
        ans = max(ans, Code02_TreePainting::dp[i]);
    }
    cout << ans << '\n';
    return 0;
}
#endif