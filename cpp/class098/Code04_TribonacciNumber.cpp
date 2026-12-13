// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code04_TribonacciNumber
// 题目：第 N 个泰波那契数（力扣 1137）
//   t(0)=0，t(1)=1，t(2)=1，t(i)=t(i-1)+t(i-2)+t(i-3)，求 t(n)
// 题目链接：https://leetcode.cn/problems/n-th-tribonacci-number/
// 原文件  ：src/class098/Code04_TribonacciNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TribonacciNumber.cpp -o Code04
// 提交    ：提交 LeetCode 时把类名 Code04_TribonacciNumber 改成 Solution
// ============================================================
// 第n个泰波那契数
// t(0) = 0, t(1) = 1, t(2) = 1
// t(i) = t(i-1) + t(i-2) + t(i-3)
// 求t(n)
// 测试链接 : https://leetcode.cn/problems/n-th-tribonacci-number/
// 这个测试的数据量太小，并且不牵扯取模的事情
// 所以矩阵快速幂看不出优势
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改成 Solution）
struct Code04_TribonacciNumber {

    using Mat = vector<vector<int>>;

    static int tribonacci(int n) {
        if (n == 0) {
            return 0;
        }
        if (n == 1) {
            return 1;
        }
        if (n == 2) {
            return 1;
        }
        // start = (t2, t1, t0) = (1, 1, 0)
        Mat start = { { 1, 1, 0 } };
        Mat base = {
                { 1, 1, 0 },
                { 1, 0, 1 },
                { 1, 0, 0 }
                };
        Mat ans = multiply(start, power(base, n - 2));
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
    // 力扣样例：n = 4 -> 4，n = 25 -> 1389537
    cout << "tribonacci(4) = " << Code04_TribonacciNumber::tribonacci(4) << "\n";
    cout << "tribonacci(25) = " << Code04_TribonacciNumber::tribonacci(25) << "\n";
    return 0;
}
#endif