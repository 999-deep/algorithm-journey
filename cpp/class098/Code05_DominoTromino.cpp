// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code05_DominoTromino
// 题目：多米诺和托米诺平铺（力扣 790）
//   用 2*1 的多米诺和 L 形托米诺（都可旋转）平铺 2*n 的面板
//   返回平铺方法数，对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/domino-and-tromino-tiling/
// 原文件  ：src/class098/Code05_DominoTromino.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DominoTromino.cpp -o Code05
// 提交    ：提交 LeetCode 时把类名 Code05_DominoTromino 改成 Solution
// ============================================================
// 多米诺和托米诺平铺
// 有两种形状的瓷砖，一种是2*1的多米诺形，另一种是形如"L"的托米诺形
// 两种形状都可以旋转，给定整数n，返回可以平铺2*n的面板的方法数量
// 返回对1000000007取模的值
// 测试链接 : https://leetcode.cn/problems/domino-and-tromino-tiling/
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改成 Solution）
struct Code05_DominoTromino {

    using Mat = vector<vector<int>>;

    // f(1) = 1
    // f(2) = 2
    // f(3) = 5
    // f(4) = 11
    // f(n) = 2 * f(n-1) + f(n-3)
    // 打表或者公式化简都可以发现规律，这里推荐打表找规律

    // 暴力方法
    // 为了找规律
    // 如果h==0，返回2*n的区域铺满的方法数
    // 如果h==1，返回1 + 2*n的区域铺满的方法数
    static int f(int n, int h) {
        if (n == 0) {
            return h == 0 ? 1 : 0;
        }
        if (n == 1) {
            return 1;
        }
        if (h == 1) {
            return f(n - 1, 0) + f(n - 1, 1);
        } else {
            return f(n - 1, 0) + f(n - 2, 0) + 2 * f(n - 2, 1);
        }
    }

    // 正式方法
    // 矩阵快速幂
    // 时间复杂度O(logn)
    static int numTilings(int n) {
        return f2(n - 1);
    }

    inline static int MOD = 1000000007;

    static int f2(int n) {
        if (n == 0) {
            return 1;
        }
        if (n == 1) {
            return 2;
        }
        if (n == 2) {
            return 5;
        }
        // start = (f2(2), f2(1), f2(0)) = (5, 2, 1)
        Mat start = { { 5, 2, 1 } };
        Mat base = {
                { 2, 1, 0 },
                { 0, 0, 1 },
                { 1, 0, 0 }
                };
        Mat ans = multiply(start, power(base, n - 2));
        return ans[0][0];
    }

    // 矩阵相乘 + 乘法取模
    // a的列数一定要等于b的行数
    static Mat multiply(const Mat& a, const Mat& b) {
        int n = (int) a.size();
        int m = (int) b[0].size();
        int k = (int) a[0].size();
        Mat ans(n, vector<int>(m, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int c = 0; c < k; c++) {
                    // 对应 Java 的 (int)(((long) a[i][c] * b[c][j] + ans[i][j]) % MOD)
                    ans[i][j] = (int) (((long long) a[i][c] * b[c][j] + ans[i][j]) % MOD);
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
    // 原 Java main 的演示：打表找规律
    for (int i = 1; i <= 9; i++) {
        cout << "铺满 2 * " << i << " 的区域方法数 : " << Code05_DominoTromino::f(i, 0) << "\n";
    }
    return 0;
}
#endif