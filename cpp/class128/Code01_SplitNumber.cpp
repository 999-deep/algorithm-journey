// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code01_SplitNumber
// 题目：数的划分（洛谷 P1025）
//   把整数 m 分成 n 份，每份不能为空，不考虑顺序，返回方案数
//   （如 m=7,n=3 时 (1,1,5)(1,5,1)(5,1,1) 是同一种）
// 题目链接：https://www.luogu.com.cn/problem/P1025
// 原文件  ：src/class128/Code01_SplitNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SplitNumber.cpp -o Code01_SplitNumber
// 说明    ：ACM 模式；原 java 注释——提交时请把类名改成 "Main"
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SplitNumber {

    static const int MAXN = 201;

    static const int MAXK = 7;

    inline static int dp[MAXN][MAXK];

    static int compute(int m, int n) {
        if (m < n) {
            return 0;
        }
        if (m == n) {
            return 1;
        }
        // 每份不能为空：先给 n 份各分 1 个，剩下的 m-n 个随意分（允许 0）
        // 就和「苹果和盘子」的模型完全一致了
        m -= n;
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                dp[i][j] = -1;
            }
        }
        return f(m, n);
    }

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
    cout << Code01_SplitNumber::compute(m, n) << '\n';
    return 0;
}
#endif