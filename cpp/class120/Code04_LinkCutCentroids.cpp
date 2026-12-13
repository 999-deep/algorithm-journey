// ============================================================
// 第 120 集【扩展】树上问题专题3-树的重心  ·  Code04_LinkCutCentroids
// 题目：Link Cut Centroids（删增边使其重心唯一，CF 1406C）
//   给一棵树，删一条边、加一条边（仍要是树），使重心唯一；输出这两条边。
// 题目链接：https://www.luogu.com.cn/problem/CF1406C
//           https://codeforces.com/problemset/problem/1406/C
// 原文件  ：src/class120/Code04_LinkCutCentroids.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LinkCutCentroids.cpp -o Code04
// 提交时把类名改成 Main（本题为 ACM 模式，直接跑 main 即可）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 删增边使其重心唯一
// 一共有n个节点，编号1~n，有n-1条边形成一棵树
// 现在希望重心是唯一的节点，调整的方式是先删除一条边、然后增加一条边
// 如果树上只有一个重心，需要删掉连接重心的任意一条边，再把这条边加上(否则无法通过已经实测)
// 如果树上有两个重心，调整的方式是先删除一条边、然后增加一条边，使重心是唯一的
// 如果方案有多种，打印其中一种即可
// 比如先删除节点3和节点4之间的边，再增加节点4和节点7之间的边，那么打印:
// "3 4"
// "4 7"
// 测试链接 : https://www.luogu.com.cn/problem/CF1406C
// 测试链接 : https://codeforces.com/problemset/problem/1406/C
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例

// 保留原 Java 类名
struct Code04_LinkCutCentroids {

    static const int MAXN = 100001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    // size[i] : 从1号节点开始dfs的过程中，以i为头的子树的节点数
    inline static int size[MAXN];

    // maxsub[i] : 如果节点i做整棵树的根，最大子树的大小
    inline static int maxsub[MAXN];

    // 收集所有的重心
    inline static int centers[2];

    // 最大子树上的叶节点
    inline static int leaf;

    // 叶节点的父亲节点
    inline static int leafFather;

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

    // 随意找一个叶节点和该叶节点的父亲节点
    // 哪一组都可以
    static void find(int u, int f) {
        for (int e = head[u]; e != 0; e = next[e]) {
            if (to[e] != f) {
                find(to[e], u);
                return;
            }
        }
        leaf = u;
        leafFather = f;
    }

    // 返回重心的数量
    static int centerCnt() {
        int m = 0;
        for (int i = 1; i <= n; i++) {
            if (maxsub[i] <= n / 2) {
                centers[m++] = i;
            }
        }
        return m;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code04_LinkCutCentroids;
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
        if (C::centerCnt() == 1) {
            printf("%d %d\n", C::centers[0], C::to[C::head[C::centers[0]]]);
            printf("%d %d\n", C::centers[0], C::to[C::head[C::centers[0]]]);
        } else {
            C::find(C::centers[1], C::centers[0]);
            printf("%d %d\n", C::leafFather, C::leaf);
            printf("%d %d\n", C::centers[0], C::leaf);
        }
    }
    return 0;
}
#endif