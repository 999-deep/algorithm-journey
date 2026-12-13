// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code02_TransitiveClosure1
// 题目：传递闭包 · 洛谷 B3611
//   给 n 个点的有向图邻接矩阵，求关系矩阵 b：i 经过至少一条边能到 j 则 b[i][j]=1。
// 题目链接：https://www.luogu.com.cn/problem/B3611
// 原文件  ：src/class207/Code02_TransitiveClosure1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TransitiveClosure1.cpp -o Code02_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TransitiveClosure1 {

    static const int MAXN = 101;

    inline static int n;

    // java 的 BitSet[] dp -> C++ 的 bitset 数组
    inline static bitset<MAXN> dp[MAXN];

    // 位运算版 floyd（Warshall）
    static void floyd() {
        for (int bridge = 1; bridge <= n; bridge++) {
            for (int i = 1; i <= n; i++) {
                // i 能到 bridge，那么 bridge 能到的点 i 也都能到
                if (dp[i][bridge]) {
                    dp[i] |= dp[bridge];
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_TransitiveClosure1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        C::dp[i].reset();
    }
    int s;
    for (int i = 1; i <= C::n; i++) {
        for (int j = 1; j <= C::n; j++) {
            cin >> s;
            C::dp[i][j] = (s == 1);
        }
    }
    C::floyd();
    for (int i = 1; i <= C::n; i++) {
        for (int j = 1; j <= C::n; j++) {
            if (C::dp[i][j]) {
                cout << "1 ";
            } else {
                cout << "0 ";
            }
        }
        cout << '\n';
    }
    return 0;
}
#endif
