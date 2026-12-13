// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code03_BuildPark
// 题目：造公园
//   一共n个节点，编号1~n，有m条边连接，边权都是1
//   所有节点可能形成多个连通区，每个连通区保证是树结构
//   有两种类型的操作
//   操作 1 x   : 返回x到离它最远的点的距离
//   操作 2 x y : 如果x和y已经连通，那么忽略
//                如果不连通，那么执行连通操作，把x和y各自的区域连通起来
//                并且要保证连通成的大区域的直径长度最小
// 题目链接：https://www.luogu.com.cn/problem/P2195
// 原文件  ：src/class121/Code03_BuildPark.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_BuildPark.cpp -o Code03_BuildPark
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例
//           注意：操作 1 的原注释写的是「x 到离它最远的点的距离」，
//           但原实现输出的是 x 所在集合的直径 diameter[find(x)]，
//           这里照原实现保留（洛谷 P2195 通过代码即此语义）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_BuildPark {

    static const int MAXN = 300001;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    // 并查集需要
    inline static int father[MAXN];

    // 树型dp需要
    // dist[u] : 从u开始必须往下走，能走出的最大距离，可以不选任何边
    inline static int dist[MAXN];

    // diameter[i] : 如果i是集合的头节点，diameter[i]表示整个集合的直径长度
    //               如果i不再是集合的头节点，diameter[i]的值没有用
    // 并查集 + 集合打标签技巧，不会的看讲解056、讲解057
    inline static int diameter[MAXN];

    // 原 java 的 Arrays.fill(x, 1, n, 0) 只填到下标 n-1，
    // 依赖静态数组初值为 0；这里统一补成 1..n，
    // 语义不变，但同一进程内可以反复 build（tests.cpp 需要）。
    static void build(int n) {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        for (int i = 1; i <= n; i++) {
            father[i] = i;
        }
        fill(dist + 1, dist + n + 1, 0);
        fill(diameter + 1, diameter + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 树型dp的方式求直径长度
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
                diameter[u] = max(diameter[u], max(diameter[v], dist[u] + dist[v] + 1));
                dist[u] = max(dist[u], dist[v] + 1);
            }
        }
    }

    // 把原 main 里「操作 1」的处理抽成方法，逻辑与原 java 完全一致，
    // 方便 tests.cpp 直接调用同一份实现做对拍。
    static int query(int x) {
        x = find(x);
        return diameter[x];
    }

    // 把原 main 里「操作 2」的处理抽成方法，逻辑与原 java 完全一致。
    static void merge(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            father[x] = y;
            diameter[y] = max((diameter[x] + 1) / 2 + (diameter[y] + 1) / 2 + 1,
                              max(diameter[x], diameter[y]));
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    Code03_BuildPark::build(n);
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        Code03_BuildPark::addEdge(u, v);
        Code03_BuildPark::addEdge(v, u);
        u = Code03_BuildPark::find(u);
        v = Code03_BuildPark::find(v);
        Code03_BuildPark::father[u] = v;
    }
    for (int i = 1; i <= n; i++) {
        if (i == Code03_BuildPark::father[i]) {
            Code03_BuildPark::dp(i, 0);
        }
    }
    for (int i = 1, op, x, y; i <= q; i++) {
        cin >> op;
        if (op == 1) {
            cin >> x;
            cout << Code03_BuildPark::query(x) << '\n';
        } else {
            cin >> x >> y;
            Code03_BuildPark::merge(x, y);
        }
    }
    return 0;
}
#endif