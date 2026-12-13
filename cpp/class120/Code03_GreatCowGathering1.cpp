// ============================================================
// 第 120 集【扩展】树上问题专题3-树的重心  ·  Code03_GreatCowGathering1
// 题目：Great Cow Gathering G（牛群聚集，递归版）
//   树上每个点有 cow[i] 头牛，边有长度，求把全部牛集中到某点的最小总路程。
// 题目链接：https://www.luogu.com.cn/problem/P2986
// 原文件  ：src/class120/Code03_GreatCowGathering1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_GreatCowGathering1.cpp -o Code03_1
// 提交时把类名改成 Main（本题为 ACM 模式，直接跑 main 即可）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 牛群聚集(递归版)
// 一共有n个节点，编号1~n，每个点有牛的数量
// 一共有n-1条边把所有点连通起来形成一棵树，每条边有权值
// 想把所有的牛汇聚在一点，希望走过的总距离最小
// 返回总距离最小是多少
// 利用重心的性质：
// 树上的边权如果都>=0，不管边权怎么分布，所有节点都走向重心的总距离和最小
// 测试链接 : https://www.luogu.com.cn/problem/P2986
// 提交以下的code，提交时请把类名改成"Main"
// C++这么写能通过，java会因为递归层数太多而爆栈
// java能通过的写法参考本节课Code03_GreatCowGathering2文件

// 保留原 Java 类名
struct Code03_GreatCowGathering1 {

    static const int MAXN = 100001;

    inline static int n;

    // cow[i] : i号农场牛的数量
    inline static int cow[MAXN];

    // 牛的总数
    inline static int cowSum;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    inline static int best, center;

    // size[i] : 从1号节点开始dfs的过程中，以i为头的子树，牛的总量
    inline static int size[MAXN];

    // path[i] : 从重心节点开始dfs的过程中，从重心到达i节点，距离是多少
    inline static int path[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        cowSum = 0;
        best = INT_MAX;
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void findCenter(int u, int f) {
        size[u] = cow[u];
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                findCenter(v, u);
            }
        }
        // 如下代码是遍历完成后再做统计工作
        // 这个写法和之前的逻辑是一样的，为什么要拆开写？
        // 为了后续改迭代版方便
        int maxsub = 0;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                size[u] += size[v];
                maxsub = max(maxsub, size[v]);
            }
        }
        maxsub = max(maxsub, cowSum - size[u]);
        if (maxsub < best) {
            best = maxsub;
            center = u;
        }
    }

    static void setPath(int u, int f) {
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (v != f) {
                path[v] = path[u] + weight[e];
                setPath(v, u);
            }
        }
    }

    static long long compute() {
        for (int i = 1; i <= n; i++) {
            cowSum += cow[i];
        }
        findCenter(1, 0);
        path[center] = 0;
        setPath(center, 0);
        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += (long long) cow[i] * path[i];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code03_GreatCowGathering1;
    if (scanf("%d", &C::n) != 1) return 0;
    C::build();
    for (int i = 1; i <= C::n; i++) {
        scanf("%d", &C::cow[i]);
    }
    for (int i = 1, u, v, w; i < C::n; i++) {
        scanf("%d %d %d", &u, &v, &w);
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    printf("%lld\n", C::compute());
    return 0;
}
#endif