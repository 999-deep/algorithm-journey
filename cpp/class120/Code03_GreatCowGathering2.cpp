// ============================================================
// 第 120 集【扩展】树上问题专题3-树的重心  ·  Code03_GreatCowGathering2
// 题目：Great Cow Gathering G（牛群聚集，迭代版）
//   树上每个点有 cow[i] 头牛，边有长度，求把全部牛集中到某点的最小总路程。
// 题目链接：https://www.luogu.com.cn/problem/P2986
// 原文件  ：src/class120/Code03_GreatCowGathering2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_GreatCowGathering2.cpp -o Code03_2
// 提交时把类名改成 Main（本题为 ACM 模式，直接跑 main 即可）
// 与 Code03_GreatCowGathering1 的关系：同一道题的迭代实现，答案完全一致，
// 但不受栈深限制，java 也只在这个版本上能通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 牛群聚集(迭代版)
// 一共有n个节点，编号1~n，每个点有牛的数量
// 一共有n-1条边把所有点连通起来形成一棵树，每条边有权值
// 想把所有的牛汇聚在一点，希望走过的总距离最小
// 返回总距离最小是多少
// 利用重心的性质：
// 树上的边权如果都>=0，不管边权怎么分布，所有节点都走向重心的总距离和最小
// 测试链接 : https://www.luogu.com.cn/problem/P2986
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例

// 保留原 Java 类名
struct Code03_GreatCowGathering2 {

    static const int MAXN = 100001;

    inline static int n;

    inline static int cow[MAXN];

    inline static int cowSum;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    inline static int best, center;

    inline static int size[MAXN];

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

    // ufe是为了实现迭代版而准备的栈
    inline static int ufe[MAXN][3];

    inline static int stackSize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stackSize][0] = u;
        ufe[stackSize][1] = f;
        ufe[stackSize][2] = e;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufe[stackSize][0];
        f = ufe[stackSize][1];
        e = ufe[stackSize][2];
    }

    // 迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static void findCenter(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) { // 如果第一次来到当前节点u
                size[u] = cow[u];
                e = head[u];
            } else { // 如果不是第一次来到当前节点u
                e = next[e];
            }
            if (e != 0) { // 如果还有后续边、还有后续子节点
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            } else { // 如果没有后续边了，那么就做最后的统计工作
                int maxsub = 0;
                for (int i = head[u], v; i != 0; i = next[i]) {
                    v = to[i];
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
        }
    }

    // 迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static void setPath(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e);
                int v = to[e];
                if (v != f) {
                    path[v] = path[u] + weight[e];
                    push(v, u, -1);
                }
            }
        }
    }

    static long long compute() {
        for (int i = 1; i <= n; i++) {
            cowSum += cow[i];
        }
        findCenter(1);
        path[center] = 0;
        setPath(center);
        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            ans += (long long) cow[i] * path[i];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code03_GreatCowGathering2;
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