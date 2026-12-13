// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code01_CornFields3
// 题目：种草的方法数(轮廓线dp+空间压缩)
//   给定 n*m 的 0/1 网格，0 表示不能种草，1 表示可以种草；
//   任意两棵草不能上下左右相邻，求种草方案数，对 100000000 取模。
//   1 <= n, m <= 12
// 题目链接：https://www.luogu.com.cn/problem/P1879
// 原文件  ：src/class125/Code01_CornFields3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CornFields3.cpp -o Code01_CornFields3
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
//           把「按行推」的递归改成「按格子从右下往上」填表，dp[j][s] 只留一行，
//           prepare[s] 保存下一行的入口状态值。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CornFields3 {

    static const int MAXN = 12;

    static const int MAXM = 12;

    static const int MOD = 100000000;

    inline static int grid[MAXN][MAXM];

    inline static int dp[MAXM + 1][1 << MAXM];

    inline static int prepare[1 << MAXM];

    inline static int n, m, maxs;

    static int compute() {
        for (int s = 0; s < maxs; s++) {
            prepare[s] = 1;
        }
        for (int i = n - 1; i >= 0; i--) {
            // j == m
            for (int s = 0; s < maxs; s++) {
                dp[m][s] = prepare[s];
            }
            // 普通位置
            for (int j = m - 1; j >= 0; j--) {
                for (int s = 0; s < maxs; s++) {
                    int ans = dp[j + 1][set(s, j, 0)];
                    if (grid[i][j] == 1 && (j == 0 || get(s, j - 1) == 0) && get(s, j) == 0) {
                        ans = (ans + dp[j + 1][set(s, j, 1)]) % MOD;
                    }
                    dp[j][s] = ans;
                }
            }
            // 设置prepare
            for (int s = 0; s < maxs; s++) {
                prepare[s] = dp[0][s];
            }
        }
        return dp[0][0];
    }

    static int get(int s, int j) {
        return (s >> j) & 1;
    }

    static int set(int s, int j, int v) {
        return v == 0 ? (s & (~(1 << j))) : (s | (1 << j));
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code01_CornFields3;
    cin >> T::n >> T::m;
    T::maxs = 1 << T::m;
    for (int i = 0; i < T::n; i++) {
        for (int j = 0; j < T::m; j++) {
            cin >> T::grid[i][j];
        }
    }
    cout << T::compute() << "\n";
    return 0;
}
#endif