// ============================================================
// 第 133 集【扩展】高斯消元专题1-解决加法方程组  ·  Code02_GaussAdd
// 题目：高斯消元解决加法方程组模版（区分矛盾、多解、唯一解）
//   矛盾输出 -1；无法确定唯一解输出 0；
//   唯一解依次输出 x1=.. x2=.. 保留两位小数。
// 题目链接：https://www.luogu.com.cn/problem/P2455
// 原文件  ：src/class133/Code02_GaussAdd.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_GaussAdd.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_GaussAdd {

    static const int MAXN = 52;

    inline static double mat[MAXN][MAXN];

    inline static int n;

    // 0.0000001 == 1e-7
    // 因为double类型有精度问题，所以认为
    // 如果一个数字绝对值 <  sml，则认为该数字是0
    // 如果一个数字绝对值 >= sml，则认为该数字不是0
    inline static double sml = 1e-7;

    // 高斯消元解决加法方程组模版
    // 需要保证变量有n个，表达式也有n个
    static void gauss(int n) {
        for (int i = 1; i <= n; i++) {
            // 本题需要严格区分矛盾、多解、唯一解，所以必须这么写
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

};

#ifndef NO_MAIN
int main() {
    int n;
    scanf("%d", &n);
    Code02_GaussAdd::n = n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n + 1; j++) {
            scanf("%lf", &Code02_GaussAdd::mat[i][j]);
        }
    }
    Code02_GaussAdd::gauss(n);
    int sign = 1;
    for (int i = 1; i <= n; i++) {
        if (fabs(Code02_GaussAdd::mat[i][i]) < Code02_GaussAdd::sml
            && fabs(Code02_GaussAdd::mat[i][n + 1]) >= Code02_GaussAdd::sml) {
            sign = -1;
            break;
        }
        if (fabs(Code02_GaussAdd::mat[i][i]) < Code02_GaussAdd::sml) {
            sign = 0;
        }
    }
    if (sign == 1) {
        for (int i = 1; i <= n; i++) {
            printf("x%d=%.2f\n", i, Code02_GaussAdd::mat[i][n + 1]);
        }
    } else {
        printf("%d\n", sign);
    }
    return 0;
}
#endif