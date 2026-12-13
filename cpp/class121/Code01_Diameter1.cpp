// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code01_Diameter1
// 题目：树的直径模版(两遍dfs)
//   给定一棵树，边权可能为负，求直径长度
// 题目链接：https://www.luogu.com.cn/problem/U81904
// 原文件  ：src/class121/Code01_Diameter1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Diameter1.cpp -o Code01_Diameter1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"；
//           会有无法通过的用例，因为树上有负边
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Diameter1 {

    static const int MAXN = 500001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    // 直径的开始点
    inline static int start;

    // 直径的结束点
    inline static int end;

    // 直径长度
    inline static int diameter;

    // dist[i] : 从规定的头节点出发，走到i的距离
    inline static int dist[MAXN];

    // last[i] : 从规定的头节点出发，i节点的上一个节点
    inline static int last[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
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
        diameter = dist[end];
    }

    static void dfs(int u, int f, int w) {
        last[u] = f;
        dist[u] = dist[f] + w;
        for (int e = head[u]; e != 0; e = next[e]) {
            if (to[e] != f) {
                dfs(to[e], u, weight[e]);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_Diameter1::n;
    Code01_Diameter1::build();
    for (int i = 1, u, v, w; i < Code01_Diameter1::n; i++) {
        cin >> u >> v >> w;
        Code01_Diameter1::addEdge(u, v, w);
        Code01_Diameter1::addEdge(v, u, w);
    }
    Code01_Diameter1::road();
    cout << Code01_Diameter1::diameter << '\n';
    return 0;
}
#endif