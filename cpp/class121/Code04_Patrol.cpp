// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code04_Patrol
// 题目：巡逻
//   一共n个节点，编号1~n，结构是一棵树，每条边都是双向的
//   警察局在1号点，警车每天从1号点出发，一定要走过树上所有的边，最后回到1号点
//   现在为了减少经过边的数量，你可以新建k条边，把树上任意两点直接相连
//   并且每天警车必须经过新建的道路正好一次
//   计算出最佳的新建道路的方案，返回巡逻走边数量的最小值
// 题目链接：https://www.luogu.com.cn/problem/P3629
//   1 <= n <= 10^5
//   1 <= k <= 2
// 原文件  ：src/class121/Code04_Patrol.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Patrol.cpp -o Code04_Patrol
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Patrol {

    static const int MAXN = 100001;

    inline static int n;

    inline static int k;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int start;

    inline static int end;

    inline static int dist[MAXN];

    inline static int last[MAXN];

    inline static int diameter1;

    inline static int diameter2;

    inline static bool diameterPath[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        diameter1 = 0;
        diameter2 = 0;
        // 原 java 是 Arrays.fill(diameterPath, 1, n, false)，少填了下标 n，
        // 这里补成 1..n，语义不变且可反复调用。
        fill(diameterPath + 1, diameterPath + n + 1, false);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void road() {
        dfs(1, 0, 0);
        start = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[start]) {
                start = i;
            }
        }
        dfs(start, 0, 0);
        end = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[end]) {
                end = i;
            }
        }
        diameter1 = dist[end];
    }

    static void dfs(int u, int f, int w) {
        last[u] = f;
        dist[u] = dist[f] + w;
        for (int e = head[u]; e != 0; e = next[e]) {
            if (to[e] != f) {
                dfs(to[e], u, 1);
            }
        }
    }

    // 树型dp第二次求直径长度
    static void dp(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp(v, u);
            }
        }
        for (int e = head[u], v, w; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                w = diameterPath[u] && diameterPath[v] ? -1 : 1;
                diameter2 = max(diameter2, dist[u] + dist[v] + w);
                dist[u] = max(dist[u], dist[v] + w);
            }
        }
    }

    static int compute() {
        road();
        if (k == 1) {
            return 2 * (n - 1) - diameter1 + 1;
        } else {
            for (int i = end; i != 0; i = last[i]) {
                diameterPath[i] = true;
            }
            fill(dist + 1, dist + n + 1, 0);
            dp(1, 0);
            return 2 * (n - 1) - diameter1 - diameter2 + 2;
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code04_Patrol::n;
    cin >> Code04_Patrol::k;
    Code04_Patrol::build();
    for (int i = 1, u, v; i < Code04_Patrol::n; i++) {
        cin >> u >> v;
        Code04_Patrol::addEdge(u, v);
        Code04_Patrol::addEdge(v, u);
    }
    cout << Code04_Patrol::compute() << '\n';
    return 0;
}
#endif