// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code01_Diameter3
// 题目：树的直径模版(树型dp版逻辑小化简)
//   给定一棵树，边权可能为负，求直径长度
// 题目链接：https://www.luogu.com.cn/problem/U81904
// 原文件  ：src/class121/Code01_Diameter3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Diameter3.cpp -o Code01_Diameter3
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有的用例
//           与 Code01_Diameter2 的关系：不再用 ans[] 存每个点的答案，
//           算完一棵子树就顺手用 diameter 收集最大值，省掉一遍 max 的循环。
//           注意 diameter 初值是 INT_MIN，所以 n = 1（没有边）时会输出 INT_MIN，
//           题面 n >= 2，这里照原样保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Diameter3 {

    static const int MAXN = 500001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    inline static int dist[MAXN];

    // 直径的长度
    inline static int diameter;

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(dist + 1, dist + n + 1, 0);
        diameter = INT_MIN;
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void dp(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dp(v, u);
            }
        }
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                // 干脆直接去更新diameter
                diameter = max(diameter, dist[u] + dist[v] + weight[e]);
                dist[u] = max(dist[u], dist[v] + weight[e]);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_Diameter3::n;
    Code01_Diameter3::build();
    for (int i = 1, u, v, w; i < Code01_Diameter3::n; i++) {
        cin >> u >> v >> w;
        Code01_Diameter3::addEdge(u, v, w);
        Code01_Diameter3::addEdge(v, u, w);
    }
    Code01_Diameter3::dp(1, 0);
    cout << Code01_Diameter3::diameter << '\n';
    return 0;
}
#endif