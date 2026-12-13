// ============================================================
// 第 133 集【扩展】高斯消元专题1-解决加法方程组  ·  Code01_GaussAdd
// 题目：高斯消元解决加法方程组模版（区分是否有唯一解）
//   一共有 n 个变量、n 个加法方程；矛盾或无法确定唯一解输出 "No Solution"，
//   有唯一解则依次输出每个变量的值，保留两位小数。
// 题目链接：https://www.luogu.com.cn/problem/P3389
// 原文件  ：src/class133/Code01_GaussAdd.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GaussAdd.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_GaussAdd {

    static const int MAXN = 102;

    inline static double mat[MAXN][MAXN];

    inline static int n;

    // 0.0000001 == 1e-7
    // 因为double类型有精度问题，所以认为
    // 如果一个数字绝对值 <  sml，则认为该数字是0
    // 如果一个数字绝对值 >= sml，则认为该数字不是0
    inline static double sml = 1e-7;

    // 需要保证变量有n个，表达式也有n个
    static int gauss(int n) {
        for (int i = 1; i <= n; i++) {
            // 本题一旦没有唯一解，直接打印"No Solution"，于是可以这么写
            int max = i;
            for (int j = i + 1; j <= n; j++) {
                if (fabs(mat[j][i]) > fabs(mat[max][i])) {
                    max = j;
                }
            }
            swap(i, max);
            if (fabs(mat[i][i]) < sml) {
                return 0;
            }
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
        return 1;
    }

    // Java 里交换 two 个 double[] 引用；C++ 的 double[MAXN] 数组用 std::swap 逐元素交换
    static void swap(int a, int b) {
        std::swap(mat[a], mat[b]);
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    scanf("%d", &n);
    Code01_GaussAdd::n = n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n + 1; j++) {
            scanf("%lf", &Code01_GaussAdd::mat[i][j]);
        }
    }
    int sign = Code01_GaussAdd::gauss(n);
    if (sign == 0) {
        printf("No Solution\n");
    } else {
        for (int i = 1; i <= n; i++) {
            printf("%.2f\n", Code01_GaussAdd::mat[i][n + 1]);
        }
    }
    return 0;
}
#endif