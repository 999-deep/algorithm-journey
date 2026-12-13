// ============================================================
// 第 133 集【扩展】高斯消元专题1-解决加法方程组  ·  ShowDetails
// 题目：课上讲述高斯消元解决加法方程组的例子（无测试链接）
//   把「唯一解 / 矛盾 / 多解 / 表达式冗余 / 表达式不足」各种情况
//   逐个喂给同一份模板，打印消元后的矩阵，观察对角元与最后一列的含义。
// 题目链接：无（课堂演示）
// 原文件  ：src/class133/ShowDetails.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetails.cpp -o ShowDetails
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct ShowDetails {

    static const int MAXN = 101;

    inline static double mat[MAXN][MAXN];

    // 0.0000001 == 1e-7
    // 因为double类型有精度问题，所以认为
    // 如果一个数字绝对值  <  sml，则认为该数字是0
    // 如果一个数字绝对值  >= sml，则认为该数字不是0
    inline static double sml = 1e-7;

    // 高斯消元解决加法方程组模版
    // 需要保证变量有n个，表达式也有n个
    static void gauss(int n) {
        for (int i = 1; i <= n; i++) {
            // 如果想严格区分矛盾、多解、唯一解，一定要这么写
            int max = i;
            for (int j = 1; j <= n; j++) {
                if (j < i && fabs(mat[j][j]) >= sml) {
                    continue;
                }
                if (fabs(mat[j][i]) > fabs(mat[max][i])) {
                    max = j;
                }
            }
            swap(i, max);
            if (fabs(mat[i][i]) >= sml) {
                double tmp = mat[i][i];
                for (int j = i; j <= n + 1; j++) {
                    mat[i][j] /= tmp;
                }
                for (int j = 1; j <= n; j++) {
                    if (i != j) {
                        double rate = mat[j][i] / mat[i][i];
                        for (int k = i; k <= n + 1; k++) {
                            mat[j][k] -= mat[i][k] * rate;
                        }
                    }
                }
            }
        }
    }

    static void swap(int a, int b) {
        std::swap(mat[a], mat[b]);
    }

    static void print(int n) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n + 1; j++) {
                printf("%.2f  ", mat[i][j]);
            }
            printf("\n");
        }
        printf("========================\n");
    }
};

#ifndef NO_MAIN
int main() {
    // 唯一解
    // 1*x1 + 2*x2 - 1*x3 = 9
    // 2*x1 - 1*x2 + 2*x3 = 7
    // 1*x1 - 2*x2 + 2*x3 = 0
    printf("唯一解\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = -1; ShowDetails::mat[1][4] = 9;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = -1; ShowDetails::mat[2][3] = 2; ShowDetails::mat[2][4] = 7;
    ShowDetails::mat[3][1] = 1; ShowDetails::mat[3][2] = -2; ShowDetails::mat[3][3] = 2; ShowDetails::mat[3][4] = 0;
    ShowDetails::gauss(3);
    ShowDetails::print(3);

    // 矛盾
    // 1*x1 + 1*x2 = 3
    // 2*x1 + 2*x2 = 7
    printf("矛盾\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 1; ShowDetails::mat[1][3] = 3;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 2; ShowDetails::mat[2][3] = 7;
    ShowDetails::gauss(2);
    ShowDetails::print(2);

    // 多解
    // 1*x1 + 1*x2 = 3
    // 2*x1 + 2*x2 = 6
    printf("多解\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 1; ShowDetails::mat[1][3] = 3;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 2; ShowDetails::mat[2][3] = 6;
    ShowDetails::gauss(2);
    ShowDetails::print(2);

    // 表达式冗余，唯一解
    // 1*x1 + 2*x2 - 1*x3 + 0*x4 = 9
    // 2*x1 + 4*x2 - 2*x3 + 0*x4 = 18
    // 2*x1 - 1*x2 + 2*x3 + 0*x4 = 7
    // 1*x1 - 2*x2 + 2*x3 + 0*x4 = 0
    printf("表达式冗余，唯一解\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = -1; ShowDetails::mat[1][4] = 0; ShowDetails::mat[1][5] = 9;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 4; ShowDetails::mat[2][3] = -2; ShowDetails::mat[2][4] = 0; ShowDetails::mat[2][5] = 18;
    ShowDetails::mat[3][1] = 2; ShowDetails::mat[3][2] = -1; ShowDetails::mat[3][3] = 2; ShowDetails::mat[3][4] = 0; ShowDetails::mat[3][5] = 7;
    ShowDetails::mat[4][1] = 1; ShowDetails::mat[4][2] = -2; ShowDetails::mat[4][3] = 2; ShowDetails::mat[4][4] = 0; ShowDetails::mat[4][5] = 0;
    ShowDetails::gauss(4);
    ShowDetails::print(4);

    // 表达式冗余，矛盾
    // 1*x1 + 2*x2 - 1*x3 = 9
    // 2*x1 + 4*x2 - 2*x3 = 18
    // 2*x1 - 1*x2 + 2*x3 = 7
    // 4*x1 - 2*x2 + 4*x3 = 10
    printf("表达式冗余，矛盾\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = -1; ShowDetails::mat[1][4] = 0; ShowDetails::mat[1][5] = 9;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 4; ShowDetails::mat[2][3] = -2; ShowDetails::mat[2][4] = 0; ShowDetails::mat[2][5] = 18;
    ShowDetails::mat[3][1] = 2; ShowDetails::mat[3][2] = -1; ShowDetails::mat[3][3] = 2; ShowDetails::mat[3][4] = 0; ShowDetails::mat[3][5] = 7;
    ShowDetails::mat[4][1] = 4; ShowDetails::mat[4][2] = -2; ShowDetails::mat[4][3] = 4; ShowDetails::mat[4][4] = 0; ShowDetails::mat[4][5] = 10;
    ShowDetails::gauss(4);
    ShowDetails::print(4);

    // 表达式冗余，多解
    // 1*x1 + 2*x2 - 1*x3 = 9
    // 2*x1 + 4*x2 - 2*x3 = 18
    // 2*x1 - 1*x2 + 2*x3 = 7
    // 4*x1 - 2*x2 + 4*x3 = 14
    printf("表达式冗余，多解\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = -1; ShowDetails::mat[1][4] = 0; ShowDetails::mat[1][5] = 9;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 4; ShowDetails::mat[2][3] = -2; ShowDetails::mat[2][4] = 0; ShowDetails::mat[2][5] = 18;
    ShowDetails::mat[3][1] = 2; ShowDetails::mat[3][2] = -1; ShowDetails::mat[3][3] = 2; ShowDetails::mat[3][4] = 0; ShowDetails::mat[3][5] = 7;
    ShowDetails::mat[4][1] = 4; ShowDetails::mat[4][2] = -2; ShowDetails::mat[4][3] = 4; ShowDetails::mat[4][4] = 0; ShowDetails::mat[4][5] = 14;
    ShowDetails::gauss(4);
    ShowDetails::print(4);

    // 表达式不足，矛盾
    // 1*x1 + 2*x2 - 1*x3 = 5
    // 2*x1 + 4*x2 - 2*x3 = 7
    printf("表达式不足，矛盾\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = -1; ShowDetails::mat[1][4] = 5;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 4; ShowDetails::mat[2][3] = -2; ShowDetails::mat[2][4] = 7;
    ShowDetails::mat[3][1] = 0; ShowDetails::mat[3][2] = 0; ShowDetails::mat[3][3] = 0; ShowDetails::mat[3][4] = 0;
    ShowDetails::gauss(3);
    ShowDetails::print(3);

    // 表达式不足，多解
    // 1*x1 + 2*x2 - 1*x3 = 5
    // 2*x1 + 2*x2 - 1*x3 = 8
    printf("表达式不足，多解\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = -1; ShowDetails::mat[1][4] = 5;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 2; ShowDetails::mat[2][3] = -1; ShowDetails::mat[2][4] = 8;
    ShowDetails::mat[3][1] = 0; ShowDetails::mat[3][2] = 0; ShowDetails::mat[3][3] = 0; ShowDetails::mat[3][4] = 0;
    ShowDetails::gauss(3);
    ShowDetails::print(3);

    // 正确区分矛盾、多解、唯一解
    // 0*x1 + 2*x2 = 3
    // 0*x1 + 0*x2 = 0
    printf("正确区分矛盾、多解、唯一解\n");
    ShowDetails::mat[1][1] = 0; ShowDetails::mat[1][2] = 2; ShowDetails::mat[1][3] = 3;
    ShowDetails::mat[2][1] = 0; ShowDetails::mat[2][2] = 0; ShowDetails::mat[2][3] = 0;
    ShowDetails::gauss(2);
    ShowDetails::print(2);

    // 有些主元可以确定值
    // a  + b + c = 5
    // 2a + b + c = 7
    printf("有些主元可以确定值\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 1; ShowDetails::mat[1][3] = 1; ShowDetails::mat[1][4] = 5;
    ShowDetails::mat[2][1] = 2; ShowDetails::mat[2][2] = 1; ShowDetails::mat[2][3] = 1; ShowDetails::mat[2][4] = 7;
    ShowDetails::mat[3][1] = 0; ShowDetails::mat[3][2] = 0; ShowDetails::mat[3][3] = 0; ShowDetails::mat[3][4] = 0;
    ShowDetails::gauss(3);
    ShowDetails::print(3);

    // 有些主元还受到自由元的影响
    // a + b = 5
    printf("有些主元还受到自由元的影响\n");
    ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 1; ShowDetails::mat[1][3] = 5;
    ShowDetails::mat[2][1] = 0; ShowDetails::mat[2][2] = 0; ShowDetails::mat[2][3] = 0;
    ShowDetails::gauss(2);
    ShowDetails::print(2);
    return 0;
}
#endif