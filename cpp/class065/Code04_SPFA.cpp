// ============================================================
// 第 065 集【必备】A星、Floyd、Bellman-Ford与SPFA  ·  Code04_SPFA
// 题目：负环 · 洛谷 P3385
//   给定 n 个点的有向图，判断是否存在从顶点 1 出发能到达的负环
//   （负环 = 一条边权之和为负数的回路），存在输出 YES，否则 NO。
// 题目链接：https://www.luogu.com.cn/problem/P3385
// 原文件  ：src/class065/Code04_SPFA.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SPFA.cpp -o Code04
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Bellman-Ford + SPFA优化模版（洛谷）
// 给定n个点的有向图，请求出图中是否存在从顶点1出发能到达的负环
// 负环的定义是：一条边权之和为负数的回路
// 测试链接 : https://www.luogu.com.cn/problem/P3385
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code04_SPFA {

    static const int MAXN = 2001;

    static const int MAXM = 6001;

    // 链式前向星建图需要
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int weight[MAXM];

    inline static int cnt;

    // SPFA需要
    static const int MAXQ = 4000001;

    // 源点出发到每个节点的距离表
    inline static int distance[MAXN];

    // 节点被松弛的次数
    inline static int updateCnt[MAXN];

    // 哪些节点被松弛了放入队列
    inline static int queue[MAXQ];

    inline static int l, r;

    // 节点是否已经在队列中
    inline static bool enter[MAXN];

    static void build(int n) {
        cnt = 1;
        l = r = 0;
        // 原 java: Arrays.fill(head, 1, n + 1, 0)，只清 1..n
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
            enter[i] = false;
            distance[i] = INT_MAX;
            updateCnt[i] = 0;
        }
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    // Bellman-Ford + SPFA优化的模版
    static bool spfa(int n) {
        distance[1] = 0;
        updateCnt[1]++;
        queue[r++] = 1;
        enter[1] = true;
        while (l < r) {
            int u = queue[l++];
            enter[u] = false;
            for (int ei = head[u], v, w; ei > 0; ei = next[ei]) {
                v = to[ei];
                w = weight[ei];
                if (distance[u] + w < distance[v]) {
                    distance[v] = distance[u] + w;
                    if (!enter[v]) {
                        // 松弛次数超过n-1就有负环
                        if (++updateCnt[v] > n - 1) {
                            return true;
                        }
                        queue[r++] = v;
                        enter[v] = true;
                    }
                }
            }
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer，C++ 用关同步的 cin，读写量级等价
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_SPFA;
    int cases;
    cin >> cases;
    for (int i = 0, n, m; i < cases; i++) {
        cin >> n >> m;
        C::build(n);
        for (int j = 0, u, v, w; j < m; j++) {
            cin >> u >> v >> w;
            if (w >= 0) {
                C::addEdge(u, v, w);
                C::addEdge(v, u, w);
            } else {
                C::addEdge(u, v, w);
            }
        }
        cout << (C::spfa(n) ? "YES" : "NO") << '\n';
    }
    return 0;
}
#endif