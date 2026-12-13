// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code01_ApplesPlates
// 题目：苹果和盘子
//   有 m 个无差别的苹果、n 个无差别的盘子，允许有空盘，
//   返回把 m 个苹果放进 n 个盘子的方案数（(1,3,1) 与 (1,1,3) 视为同一种）
// 题目链接：https://www.nowcoder.com/practice/bfd8234bb5e84be0b493656e390bdebf
// 原文件  ：src/class128/Code01_ApplesPlates.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ApplesPlates.cpp -o Code01_ApplesPlates
// 说明    ：ACM 模式；原 java 注释——提交时请把类名改成 "Main"
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_ApplesPlates {

    static const int MAXM = 11;

    static const int MAXN = 11;

    // 原 java：public static int[][] dp = new int[MAXM][MAXN];
    inline static int dp[MAXM][MAXN];

    static int compute(int m, int n) {
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                dp[i][j] = -1;
            }
        }
        return f(m, n);
    }

    // m 个苹果放进 n 个盘子：先看有没有空盘
    // f(m, n-1) 表示至少一个空盘，f(m-n, n) 表示每个盘子先放一个
    static int f(int m, int n) {
        if (m == 0) {
            return 1;
        }
        if (n == 0) {
            return 0;
        }
        if (dp[m][n] != -1) {
            return dp[m][n];
        }
        int ans;
        if (n > m) {
            // 苹果比盘子少，多出来的盘子必然空着，等于只用 m 个盘子
            ans = f(m, m);
        } else {
            ans = f(m, n - 1) + f(m - n, n);
        }
        dp[m][n] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    if (!(cin >> m >> n)) {
        return 0;
    }
    cout << Code01_ApplesPlates::compute(m, n) << '\n';
    return 0;
}
#endif