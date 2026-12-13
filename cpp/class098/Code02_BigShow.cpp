// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code02_BigShow
// 题目：矩阵乘法 / 矩阵快速幂 / 矩阵快速幂求斐波那契第 n 项（课堂展示）
//   纯演示程序：f1 展示矩阵乘法，f2 展示矩阵快速幂
//   f3 用矩阵连乘求斐波那契，f4 用矩阵快速幂求斐波那契
// 题目链接：（无，课堂演示代码）
// 原文件  ：src/class098/Code02_BigShow.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_BigShow.cpp -o Code02
// ============================================================
// 矩阵乘法
// 矩阵快速幂
// 矩阵快速幂解决斐波那契第n项的问题
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_BigShow {

    // 对应 Java 的 int[][]；演示数据很小，不会溢出
    using Mat = vector<vector<int>>;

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
    // 要求矩阵m是正方形矩阵
    static Mat power(Mat m, int p) {
        int n = (int) m.size();
        // 对角线全是1、剩下数字都是0的正方形矩阵，称为单位矩阵
        // 相当于正方形矩阵中的1，矩阵a * 单位矩阵 = 矩阵a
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

    // 打印二维矩阵
    // 原 Java 按数值位数补空格：<10 补 3 个空格，<100 补 2 个，否则补 1 个
    static void print(const Mat& m) {
        for (int i = 0; i < (int) m.size(); i++) {
            for (int j = 0; j < (int) m[0].size(); j++) {
                if (m[i][j] < 10) {
                    cout << m[i][j] << "   ";
                } else if (m[i][j] < 100) {
                    cout << m[i][j] << "  ";
                } else {
                    cout << m[i][j] << " ";
                }
            }
            cout << "\n";
        }
    }

    // 矩阵乘法的展示
    static void f1() {
        Mat a = { { 1, 3 }, { 4, 2 } };
        Mat b = { { 2, 3 }, { 3, 2 } };
        //        2  3
        //        3  2
        //
        // 1  3  11  9
        // 4  2  14 16
        Mat ans1 = multiply(a, b);
        print(ans1);
        cout << "======\n";
        Mat c = { { 2, 4 }, { 3, 2 } };
        Mat d = { { 2, 3, 2 }, { 3, 2, 3 } };
        //         2  3  2
        //         3  2  3
        //
        // 2  4   16 14 16
        // 3  2   12 13 12
        Mat ans2 = multiply(c, d);
        print(ans2);
        cout << "======\n";
        Mat e = { { 2, 4 }, { 1, 2 }, { 3, 1 } };
        Mat f = { { 2, 3 }, { 4, 1 } };
        //          2  3
        //          4  1
        //
        // 2  4    20 10
        // 1  2    10  5
        // 3  1    10 10
        Mat ans3 = multiply(e, f);
        print(ans3);
        cout << "======\n";
        Mat g = { { 3, 1, 2 } };
        Mat h = { { 1, 2, 1 }, { 3, 2, 1 }, { 4, 2, -2 } };
        //           1  2  1
        //           3  2  1
        //           4  2 -2
        //
        // 3  1  2  14 12  0
        Mat ans4 = multiply(g, h);
        print(ans4);
    }

    // 矩阵快速幂用法的展示
    static void f2() {
        // 只有正方形矩阵可以求幂
        Mat a = { { 1, 2 }, { 3, 4 } };
        // 连乘得到矩阵a的5次方
        Mat b = multiply(a, multiply(a, multiply(a, multiply(a, a))));
        print(b);
        cout << "======\n";
        // 矩阵快速幂得到矩阵a的5次方
        print(power(a, 5));
    }

    // 用矩阵乘法解决斐波那契第n项的问题
    static void f3() {
        // 0  1  1  2  3  5  8 13 21 34...
        // 0  1  2  3  4  5  6  7  8  9
        Mat start = { { 1, 0 } };
        Mat m = {
                { 1, 1 },
                { 1, 0 }
                };
        Mat a = multiply(start, m);
        //       1  1
        //       1  0
        //
        // 1  0  1  1
        print(a);
        cout << "======\n";
        Mat b = multiply(a, m);
        //       1  1
        //       1  0
        //
        // 1  1  2  1
        print(b);
        cout << "======\n";
        Mat c = multiply(b, m);
        //       1  1
        //       1  0
        //
        // 2  1  3  2
        print(c);
        cout << "======\n";
        Mat d = multiply(c, m);
        //       1  1
        //       1  0
        //
        // 3  2  5  3
        print(d);
    }

    // 用矩阵快速幂解决斐波那契第n项的问题
    static void f4() {
        // 0  1  1  2  3  5  8 13 21 34...
        // 0  1  2  3  4  5  6  7  8  9
        Mat start = { { 1, 0 } };
        Mat m = {
                { 1, 1 },
                { 1, 0 }
                };
        Mat a = multiply(start, power(m, 1));
        print(a);
        cout << "======\n";
        Mat b = multiply(start, power(m, 2));
        print(b);
        cout << "======\n";
        Mat c = multiply(start, power(m, 3));
        print(c);
        cout << "======\n";
        Mat d = multiply(start, power(m, 4));
        print(d);
    }
};

#ifndef NO_MAIN
int main() {
    cout << "f1() : \n";
    cout << "矩阵乘法展示开始\n";
    Code02_BigShow::f1();
    cout << "矩阵乘法展示结束\n";
    cout << "\n";

    cout << "f2() : \n";
    cout << "矩阵快速幂展示开始\n";
    Code02_BigShow::f2();
    cout << "矩阵快速幂展示结束\n";
    cout << "\n";

    cout << "f3() : \n";
    cout << "求斐波那契数列第n项\n";
    cout << "用矩阵乘法解决\n";
    cout << "展示开始\n";
    Code02_BigShow::f3();
    cout << "展示结束\n";
    cout << "\n";

    cout << "f4() : \n";
    cout << "求斐波那契数列第n项\n";
    cout << "用矩阵快速幂解决\n";
    cout << "展示开始\n";
    Code02_BigShow::f4();
    cout << "展示结束\n";
    cout << "\n";
    return 0;
}
#endif