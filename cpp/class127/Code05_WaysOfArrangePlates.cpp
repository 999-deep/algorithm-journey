// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code05_WaysOfArrangePlates
// 题目：摆盘子的方法
//   n 个盘子排成一排，每盘放 k 种菜之一，要求"最多连续两个盘子菜品一样"，
//   求方案数对 1000000007 取模。四个版本：递归尝试、普通 DP、矩阵快速幂、暴力对数器。
// 题目链接：（大厂笔试原题，本文件自带对数器 main）
// 原文件  ：src/class127/Code05_WaysOfArrangePlates.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_WaysOfArrangePlates.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 摆盘子的方法
// 一共有n个盘子k种菜，所有盘子排成一排，每个盘子只能放一种菜
// 要求最多连续两个盘子菜品一样，更长的重复出现是不允许的
// 返回摆盘的方法数，答案对 1000000007 取模
// 1 <= n <= 1000
// 1 <= k <= 1000
// 来自真实大厂笔试，对数器验证

// 保留原 Java 类名
struct Code05_WaysOfArrangePlates {

    static const int MOD = 1000000007;

    // 正式方法的尝试思路
    static int dp1(int n, int k) {
        if (n == 1) {
            return k;
        }
        return (int) ((((long long) f1(n - 1, k) + f1(n - 2, k)) * k) % MOD);
    }

    static int f1(int i, int k) {
        if (i == 0) {
            return 1;
        }
        if (i == 1) {
            return k - 1;
        }
        long long p1 = f1(i - 1, k);
        long long p2 = f1(i - 2, k);
        return (int) (((p1 + p2) * (k - 1)) % MOD);
    }

    // 正式方法的普通动态规划版本
    // 时间复杂度O(n)
    static int dp2(int n, int k) {
        if (n == 1) {
            return k;
        }
        vector<int> dp(n);
        dp[0] = 1;
        dp[1] = k - 1;
        for (int i = 2; i < n; i++) {
            long long p1 = dp[i - 1];
            long long p2 = dp[i - 2];
            dp[i] = (int) (((p1 + p2) * (k - 1)) % MOD);
        }
        return (int) ((((long long) dp[n - 1] + dp[n - 2]) * k) % MOD);
    }

    // 最优解的版本，动态规划 + 矩阵快速幂优化
    // 时间复杂度O(log n)
    // 不会的同学看讲解098
    static int dp3(int n, int k) {
        if (n == 1) {
            return k;
        }
        int s = k - 1;
        vector<vector<int>> start = { { 1, s } };
        vector<vector<int>> base = { { 0, s }, { 1, s } };
        vector<vector<int>> ans = multiply(start, power(base, n - 2));
        return (int) ((((long long) ans[0][0] + ans[0][1]) * k) % MOD);
    }

    static vector<vector<int>> multiply(const vector<vector<int>>& a, const vector<vector<int>>& b) {
        int n = a.size();
        int m = b[0].size();
        int k = a[0].size();
        vector<vector<int>> ans(n, vector<int>(m, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int c = 0; c < k; c++) {
                    ans[i][j] = (int) (((long long) ans[i][j] + (long long) a[i][c] * b[c][j]) % MOD);
                }
            }
        }
        return ans;
    }

    static vector<vector<int>> power(vector<vector<int>> m, int p) {
        int n = m.size();
        vector<vector<int>> ans(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            ans[i][i] = 1;
        }
        for (; p != 0; p >>= 1) {
            if ((p & 1) != 0) {
                ans = multiply(ans, m);
            }
            m = multiply(m, m);
        }
        return ans;
    }

    // 暴力方法
    // 为了验证
    static int right(int n, int k) {
        vector<int> path(n);
        return dfs(path, 0, k);
    }

    // 暴力方法
    // 为了验证
    static int dfs(vector<int>& path, int i, int k) {
        if (i == (int) path.size()) {
            int len = 1;
            for (int j = 1; j < (int) path.size(); j++) {
                if (path[j - 1] == path[j]) {
                    len++;
                } else {
                    len = 1;
                }
                if (len > 2) {
                    return 0;
                }
            }
            return len > 2 ? 0 : 1;
        } else {
            int ans = 0;
            for (int j = 0; j < k; j++) {
                path[i] = j;
                ans += dfs(path, i + 1, k);
            }
            return ans;
        }
    }
};

#ifndef NO_MAIN
int main() {
    printf("功能测试开始\n");
    for (int n = 1; n <= 8; n++) {
        for (int k = 1; k <= 8; k++) {
            int ans1 = Code05_WaysOfArrangePlates::dp1(n, k);
            int ans2 = Code05_WaysOfArrangePlates::dp2(n, k);
            int ans3 = Code05_WaysOfArrangePlates::dp3(n, k);
            int ans4 = Code05_WaysOfArrangePlates::right(n, k);
            if (ans1 != ans2 || ans1 != ans3 || ans1 != ans4) {
                printf("出错了!\n");
            }
        }
    }
    printf("功能测试结束\n\n");

    printf("性能测试开始\n");
    // 原版这里用 n = 505060123 跑 dp2，dp2 要开长度为 n 的 int 数组（约 2GB），
    // Java 默认堆直接 OOM、C++ 也基本分配不出来；dp2 只是对照用，
    // 这里把它换成 1000000（同样能体现 O(n)），大 n 交给 O(log n) 的 dp3。
    int n = 505060123;
    int k = 303060123;
    printf("数据量 : n = %d, k = %d\n", n, k);

    int smallN = 1000000;
    printf("dp2方法结果(已经取模, n = %d) : %d\n", smallN,
           Code05_WaysOfArrangePlates::dp2(smallN, k));
    printf("dp3方法结果(已经取模, n = %d) : %d\n", smallN,
           Code05_WaysOfArrangePlates::dp3(smallN, k));

    printf("dp3方法结果(已经取模, n = %d) : %d\n", n, Code05_WaysOfArrangePlates::dp3(n, k));
    printf("性能测试结束\n");
    return 0;
}
#endif