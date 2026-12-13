// ============================================================
// 第 065 集【必备】A星、Floyd、Bellman-Ford与SPFA  ·  Code02_Floyd
// 题目：Floyd算法模版 · 洛谷 P2910 [USACO08OPEN] Clear And Present Danger S
//   给定 n 个点（邻接矩阵形式给出任意两点边权）和一条长度为 m 的必经路径，
//   求按顺序走完整条路径的最短总路程。
// 题目链接：https://www.luogu.com.cn/problem/P2910
// 原文件  ：src/class065/Code02_Floyd.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Floyd.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Floyd算法模版（洛谷）
// 测试链接 : https://www.luogu.com.cn/problem/P2910
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code02_Floyd {

    static const int MAXN = 101;

    static const int MAXM = 10001;

    inline static int path[MAXM];

    inline static int distance[MAXN][MAXN];

    inline static int n, m, ans;

    // 初始时设置任意两点之间的最短距离为无穷大，表示任何路不存在
    static void build() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                distance[i][j] = INT_MAX;
            }
        }
    }

    static void floyd() {
        // O(N^3)的过程
        // 枚举每个跳板
        // 注意，跳板要最先枚举！跳板要最先枚举！跳板要最先枚举！
        for (int bridge = 0; bridge < n; bridge++) { // 跳板
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    // i -> .....bridge .... -> j
                    // distance[i][j]能不能缩短
                    // distance[i][j] = min ( distance[i][j] , distance[i][bridge] + distance[bridge][j])
                    if (distance[i][bridge] != INT_MAX
                            && distance[bridge][j] != INT_MAX
                            && distance[i][j] > distance[i][bridge] + distance[bridge][j]) {
                        distance[i][j] = distance[i][bridge] + distance[bridge][j];
                    }
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer + while (nextToken != TT_EOF)，支持多组数据，
    // C++ 用关同步的 cin，while (cin >> n) 等价
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Floyd;
    while (cin >> C::n) {
        cin >> C::m;
        for (int i = 0; i < C::m; i++) {
            cin >> C::path[i];
            C::path[i] -= 1;
        }
        // 这道题给的图是邻接矩阵的形式
        // 任意两点之间的边权都会给定
        // 所以显得distance初始化不太必要
        // 但是一般情况下，distance初始化一定要做
        C::build();
        for (int i = 0; i < C::n; i++) {
            for (int j = 0; j < C::n; j++) {
                cin >> C::distance[i][j];
            }
        }
        C::floyd();
        C::ans = 0;
        for (int i = 1; i < C::m; i++) {
            C::ans += C::distance[C::path[i - 1]][C::path[i]];
        }
        cout << C::ans << '\n';
    }
    return 0;
}
#endif