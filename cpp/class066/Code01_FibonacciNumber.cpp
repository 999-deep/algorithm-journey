// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code01_FibonacciNumber
// 题目：斐波那契数（LeetCode 509）
//   斐波那契数列由 0 和 1 开始，F(0)=0，F(1)=1，F(n)=F(n-1)+F(n-2)，求 F(n)。
// 题目链接：https://leetcode.cn/problems/fibonacci-number/
// 原文件  ：src/class066/Code01_FibonacciNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FibonacciNumber.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           四个版本依次是：暴力递归、记忆化搜索、严格位置依赖 dp、空间压缩。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 斐波那契数
// 斐波那契数 （通常用 F(n) 表示）形成的序列称为 斐波那契数列
// 该数列由 0 和 1 开始，后面的每一项数字都是前面两项数字的和。
// 也就是：F(0) = 0，F(1) = 1
// F(n) = F(n - 1) + F(n - 2)，其中 n > 1
// 给定 n ，请计算 F(n)
// 测试链接 : https://leetcode.cn/problems/fibonacci-number/
// 注意：最优解来自矩阵快速幂，时间复杂度可以做到O(log n)
// 后续课程一定会讲述！本节课不涉及！

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_FibonacciNumber {

    // 暴力递归
    static int fib1(int n) {
        return f1(n);
    }

    static int f1(int i) {
        if (i == 0) {
            return 0;
        }
        if (i == 1) {
            return 1;
        }
        return f1(i - 1) + f1(i - 2);
    }

    // 暴力递归改记忆化搜索
    static int fib2(int n) {
        // 原 Java: new int[n + 1] 后 Arrays.fill(dp, -1)
        vector<int> dp(n + 1, -1);
        return f2(n, dp);
    }

    static int f2(int i, vector<int>& dp) {
        if (i == 0) {
            return 0;
        }
        if (i == 1) {
            return 1;
        }
        if (dp[i] != -1) {
            return dp[i];
        }
        int ans = f2(i - 1, dp) + f2(i - 2, dp);
        dp[i] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int fib3(int n) {
        if (n == 0) {
            return 0;
        }
        if (n == 1) {
            return 1;
        }
        vector<int> dp(n + 1, 0);
        dp[1] = 1;
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        return dp[n];
    }

    // 动态规划 + 空间压缩
    static int fib4(int n) {
        if (n == 0) {
            return 0;
        }
        if (n == 1) {
            return 1;
        }
        int lastLast = 0, last = 1;
        for (int i = 2, cur; i <= n; i++) {
            cur = lastLast + last;
            lastLast = last;
            last = cur;
        }
        return last;
    }

};

#ifndef NO_MAIN
// 本地自测：输入 n，输出 fib4(n)
int main() {
    int n;
    if (!(cin >> n)) return 0;
    cout << Code01_FibonacciNumber::fib4(n) << '\n';
    return 0;
}
#endif