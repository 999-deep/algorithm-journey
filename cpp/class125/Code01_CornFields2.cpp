// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code01_CornFields2
// 题目：种草的方法数(轮廓线dp)
//   给定 n*m 的 0/1 网格，0 表示不能种草，1 表示可以种草；
//   任意两棵草不能上下左右相邻，求种草方案数，对 100000000 取模。
//   1 <= n, m <= 12
// 题目链接：https://www.luogu.com.cn/problem/P1879
// 原文件  ：src/class125/Code01_CornFields2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CornFields2.cpp -o Code01_CornFields2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
//           时间 O(n * 2的m次方 * m)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CornFields2 {

    static const int MAXN = 12;

    static const int MAXM = 12;

    static const int MOD = 100000000;

    inline static int grid[MAXN][MAXM];

    inline static int dp[MAXN][MAXM][1 << MAXM];

    inline static int n, m, maxs;

    // 时间复杂度O(n * 2的m次方 * m)
    static int compute() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int s = 0; s < maxs; s++) {
                    dp[i][j][s] = -1;
                }
            }
        }
        return f(0, 0, 0);
    }

    // 当前来到i行j列
    // i-1行中，[j..m-1]列的种草状况用s[j..m-1]表示
    // i行中，[0..j-1]列的种草状况用s[0..j-1]表示
    // s表示轮廓线的状况
    // 返回后续有几种种草方法
    static int f(int i, int j, int s) {
        if (i == n) {
            return 1;
        }
        if (j == m) {
            return f(i + 1, 0, s);
        }
        if (dp[i][j][s] != -1) {
            return dp[i][j][s];
        }
        int ans = f(i, j + 1, set(s, j, 0));
        if (grid[i][j] == 1 && (j == 0 || get(s, j - 1) == 0) && get(s, j) == 0) {
            ans = (ans + f(i, j + 1, set(s, j, 1))) % MOD;
        }
        dp[i][j][s] = ans;
        return ans;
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
    using T = Code01_CornFields2;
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