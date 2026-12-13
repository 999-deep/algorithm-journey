// ============================================================
// 第 133 集【扩展】高斯消元专题1-解决加法方程组  ·  Code03_SphereCenter
// 题目：球形空间的中心点（洛谷 P4035）
//   n 维空间给 n+1 个点（每点 n 个坐标），它们都在同一张球面上，
//   求球心坐标，每个坐标保留三位小数输出。
// 题目链接：https://www.luogu.com.cn/problem/P4035
// 原文件  ：src/class133/Code03_SphereCenter.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SphereCenter.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_SphereCenter {

    static const int MAXN = 12;

    inline static double data[MAXN][MAXN];

    inline static double mat[MAXN][MAXN];

    inline static int n;

    inline static double sml = 1e-7;

    // 高斯消元解决加法方程组模版
    static void gauss(int n) {
        for (int i = 1; i <= n; i++) {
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
    Code03_SphereCenter::n = n;
    for (int i = 1; i <= n + 1; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%lf", &Code03_SphereCenter::data[i][j]);
        }
    }
    // 把「n+1 个点到球心距离相等」两两作差，消掉 r^2，得到 n 个线性方程
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            Code03_SphereCenter::mat[i][j]
                = 2 * (Code03_SphereCenter::data[i][j] - Code03_SphereCenter::data[i + 1][j]);
            Code03_SphereCenter::mat[i][n + 1]
                += Code03_SphereCenter::data[i][j] * Code03_SphereCenter::data[i][j]
                 - Code03_SphereCenter::data[i + 1][j] * Code03_SphereCenter::data[i + 1][j];
        }
    }
    Code03_SphereCenter::gauss(n);
    for (int i = 1; i <= n; i++) {
        printf("%.3f ", Code03_SphereCenter::mat[i][n + 1]);
    }
    printf("\n");
    return 0;
}
#endif