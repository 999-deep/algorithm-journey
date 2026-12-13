// ============================================================
// 第 120 集【扩展】树上问题专题3-树的重心  ·  Code01_BalancingAct
// 题目：Balancing Act（平衡行为）
//   一棵 n 个节点的树，求重心（以它为根时最大子树节点数最少），
//   并输出该重心编号和它的最大子树节点数；多个重心取编号最小的。
// 题目链接：http://poj.org/problem?id=1655
// 原文件  ：src/class120/Code01_BalancingAct.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BalancingAct.cpp -o Code01
// 提交时把类名改成 Main（本题为 ACM 模式，直接跑 main 即可）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 平衡行为
// 一共有n个节点，编号1~n，有n-1条边形成一棵树
// 返回重心点，返回重心点最大子树的节点数
// 树的重心第一种求解方式
// 以某个节点为根时，最大子树的节点数最少，那么这个节点是重心
// 测试链接 : http://poj.org/problem?id=1655
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code01_BalancingAct {

    static const int MAXN = 20001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int size[MAXN];

    inline static int center;

    inline static int best;

    static void build() {
        cnt = 1;
        // 对应 Java 的 Arrays.fill(head, 1, n + 1, 0)
        fill(head + 1, head + n + 1, 0);
        best = INT_MAX;
        // 原版 Java 的 center 靠静态字段默认值 0；多组数据复用静态区，
        // 这里显式清零，行为与原版一致（best 是 INT_MAX，第一个点必然覆盖它）
        center = 0;
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    // 当前来到u节点，父亲节点是f
    static void dfs(int u, int f) {
        size[u] = 1;
        // 以当前节点u做根节点，最大的子树有多少节点
        int maxsub = 0;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                dfs(v, u);
                size[u] += size[v];
                maxsub = max(maxsub, size[v]);
            }
        }
        maxsub = max(maxsub, n - size[u]);
        // 题目要求找到编号最小的重心
        if (maxsub < best || (maxsub == best && u < center)) {
            best = maxsub;
            center = u;
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code01_BalancingAct;
    int testCase;
    if (scanf("%d", &testCase) != 1) return 0;
    for (int t = 1; t <= testCase; t++) {
        scanf("%d", &C::n);
        C::build();
        for (int i = 1, u, v; i < C::n; i++) {
            scanf("%d %d", &u, &v);
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        C::dfs(1, 0);
        printf("%d %d\n", C::center, C::best);
    }
    return 0;
}
#endif