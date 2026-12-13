// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code03_ClimbingStairs
// 题目：爬楼梯（力扣 70）
//   每次可以爬 1 或 2 个台阶，问爬到 n 层有多少种不同的方法
//   本质是斐波那契数列的平移：f(0)=1，f(1)=1，f(n)=f(n-1)+f(n-2)
// 题目链接：https://leetcode.cn/problems/climbing-stairs/
// 原文件  ：src/class098/Code03_ClimbingStairs.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ClimbingStairs.cpp -o Code03
// 提交    ：提交 LeetCode 时把类名 Code03_ClimbingStairs 改成 Solution
// ============================================================
// 爬楼梯
// 假设你正在爬楼梯，每次你可以爬1或2个台阶
// 你有多少种不同的方法可以爬到n层
// 测试链接 : https://leetcode.cn/problems/climbing-stairs/
// 这个测试的数据量太小，并且不牵扯取模的事情
// 所以矩阵快速幂看不出优势
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改成 Solution）
struct Code03_ClimbingStairs {

    using Mat = vector<vector<int>>;

    // 时间复杂度O(logn)，矩阵快速幂的解法
    static int climbStairs(int n) {
        if (n == 0) {
            return 1;
        }
        if (n == 1) {
            return 1;
        }
        Mat start = { { 1, 1 } };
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
    // 力扣样例：n = 2 -> 2，n = 3 -> 3
    cout << "climbStairs(2) = " << Code03_ClimbingStairs::climbStairs(2) << "\n";
    cout << "climbStairs(3) = " << Code03_ClimbingStairs::climbStairs(3) << "\n";
    cout << "climbStairs(10) = " << Code03_ClimbingStairs::climbStairs(10) << "\n";
    return 0;
}
#endif