// ============================================================
// 第 078 集【必备】树型dp-上  ·  Code05_Dancing
// 题目：没有上司的舞会（洛谷 P1352）
//   n 个职员构成一棵以校长为根的树，每人有快乐值；
//   直接上司来了下属就不来，求最大快乐值之和。
// 题目链接：https://www.luogu.com.cn/problem/P1352
// 原文件  ：src/class078/Code05_Dancing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Dancing.cpp -o Code05
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 没有上司的舞会
// 某大学有n个职员，编号为1...n
// 他们之间有从属关系，也就是说他们的关系就像一棵以校长为根的树
// 父结点就是子结点的直接上司
// 现在有个周年庆宴会，宴会每邀请来一个职员都会增加一定的快乐指数 
// 但是如果某个职员的直接上司来参加舞会了
// 那么这个职员就无论如何也不肯来参加舞会了
// 所以请你编程计算邀请哪些职员可以使快乐指数最大
// 返回最大的快乐指数。
// 测试链接 : https://www.luogu.com.cn/problem/P1352
// 本题和讲解037的题目7类似
// 链式链接 : https://leetcode.cn/problems/house-robber-iii/
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code05_Dancing {

    static const int MAXN = 6001;

    inline static int nums[MAXN];

    inline static bool boss[MAXN];

    // 链式前向星建图
    inline static int head[MAXN];

    inline static int next[MAXN];

    inline static int to[MAXN];

    inline static int cnt;

    // 动态规划表
    // no[i] : i为头的整棵树，在i不来的情况下，整棵树能得到的最大快乐值
    inline static int no[MAXN];

    // yes[i] : i为头的整棵树，在i来的情况下，整棵树能得到的最大快乐值
    inline static int yes[MAXN];

    inline static int n, h;

    static void build(int n) {
        fill(boss + 1, boss + n + 1, true);
        fill(head + 1, head + n + 1, 0);
        cnt = 1;
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static void f(int u) {
        no[u] = 0;
        yes[u] = nums[u];
        for (int ei = head[u], v; ei > 0; ei = next[ei]) {
            v = to[ei];
            f(v);
            no[u] += std::max(no[v], yes[v]);
            yes[u] += no[v];
        }
    }

};

#ifndef NO_MAIN
// 输入：多组数据，读到 EOF；每组 n，然后 n 个快乐值，然后 n-1 行 low high（high 是 low 的上司）
// 输出：每组一行，最大快乐值
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Dancing;
    while (cin >> C::n) {
        C::build(C::n);
        for (int i = 1; i <= C::n; i++) {
            cin >> C::nums[i];
        }
        for (int i = 1, low, high; i < C::n; i++) {
            cin >> low >> high;
            C::addEdge(high, low);
            C::boss[low] = false;
        }
        for (int i = 1; i <= C::n; i++) {
            if (C::boss[i]) {
                C::h = i;
                break;
            }
        }
        C::f(C::h);
        cout << std::max(C::no[C::h], C::yes[C::h]) << '\n';
    }
    return 0;
}
#endif