// ============================================================
// 第 120 集【扩展】树上问题专题3-树的重心  ·  Code02_Godfather
// 题目：Godfather（教父）
//   一棵 n 个节点的树，输出所有重心（1 个或 2 个），按编号升序。
// 题目链接：http://poj.org/problem?id=3107
// 原文件  ：src/class120/Code02_Godfather.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Godfather.cpp -o Code02
// 提交时把类名改成 Main（本题为 ACM 模式，直接跑 main 即可）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 教父
// 一共有n个节点，编号1~n，有n-1条边形成一棵树
// 返回所有重心点
// 树的重心第二种求解方式
// 以某个节点为根时，每颗子树的节点数不超过总节点数的一半，那么这个节点是重心
// 测试链接 : http://poj.org/problem?id=3107
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code02_Godfather {

    static const int MAXN = 50001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int size[MAXN];

    inline static int maxsub[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void dfs(int u, int f) {
        size[u] = 1;
        maxsub[u] = 0;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs(v, u);
                size[u] += size[v];
                maxsub[u] = max(maxsub[u], size[v]);
            }
        }
        maxsub[u] = max(maxsub[u], n - size[u]);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code02_Godfather;
    if (scanf("%d", &C::n) != 1) return 0;
    C::build();
    for (int i = 1, u, v; i < C::n; i++) {
        scanf("%d %d", &u, &v);
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::dfs(1, 0);
    int m = 0;
    int centers[2] = {0, 0};
    for (int i = 1; i <= C::n; i++) {
        if (C::maxsub[i] <= C::n / 2) {
            centers[m++] = i;
        }
    }
    if (m == 1) {
        printf("%d\n", centers[0]);
    } else { // m == 2
        printf("%d %d\n", centers[0], centers[1]);
    }
    return 0;
}
#endif