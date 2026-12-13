// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code02_FibonacciNumber
// 题目：斐波那契数（力扣 509）
//   F(0)=0，F(1)=1，F(n)=F(n-1)+F(n-2)，求 F(n)
// 题目链接：https://leetcode.cn/problems/fibonacci-number/
// 原文件  ：src/class098/Code02_FibonacciNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FibonacciNumber.cpp -o Code02
// 提交    ：提交 LeetCode 时把类名 Code02_FibonacciNumber 改成 Solution
// ============================================================
// 求斐波那契数列第n项
// 测试链接 : https://leetcode.cn/problems/fibonacci-number/
// 这个测试的数据量太小，并且不牵扯取模的事情
// 所以矩阵快速幂看不出优势
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改成 Solution）
struct Code02_FibonacciNumber {

    using Mat = vector<vector<int>>;

    // 时间复杂度O(n)，普通解法，讲解066，题目1
    static int fib1(int n) {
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

    // 时间复杂度O(logn)，矩阵快速幂的解法
    static int fib2(int n) {
        if (n == 0) {
            return 0;
        }
        if (n == 1) {
            return 1;
        }
        Mat start = { { 1, 0 } };
        Mat base = {
                { 1, 1 },
                { 1, 0 }
                };
        Mat ans = multiply(start, power(base, n - 1));
        return ans[0][0];
    }

    // 矩阵相乘
    // a的列数一定要等于b的行数
    static Mat multiply(const Mat& a, const Mat& b) {
        int n = (int) a.size();
        int m = (int) b[0].size();
        int k = (int) a[0].size();
        Mat ans(n, vector<int>(m, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int c = 0; c < k; c++) {
                    ans[i][j] += a[i][c] * b[c][j];
                }
            }
        }
        return ans;
    }

    // 矩阵快速幂
    static Mat power(Mat m, int p) {
        int n = (int) m.size();
        Mat ans(n, vector<int>(n, 0));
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
};

#ifndef NO_MAIN
int main() {
    // 力扣样例：n = 2 -> 1，n = 3 -> 2，n = 4 -> 3，n = 10 -> 55，n = 30 -> 832040
    cout << "fib1(10) = " << Code02_FibonacciNumber::fib1(10) << "\n";
    cout << "fib2(10) = " << Code02_FibonacciNumber::fib2(10) << "\n";
    cout << "fib2(30) = " << Code02_FibonacciNumber::fib2(30) << "\n";
    return 0;
}
#endif