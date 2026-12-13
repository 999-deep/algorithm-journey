// ============================================================
// 第 133 集【扩展】高斯消元专题1-解决加法方程组  ·  Code04_FindMaxWeighing
// 题目：有一次错误称重求最重物品（洛谷 P5027）
//   n 个物品重量都是正整数且最重物品唯一；给出 n+1 条称重记录
//   （每条是「若干物品编号 + 这些物品的总重量」），其中有且仅有一条是错的，
//   删掉它之后能唯一确定方案；求最重物品编号，否则输出 illegal。
// 题目链接：https://www.luogu.com.cn/problem/P5027
// 原文件  ：src/class133/Code04_FindMaxWeighing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FindMaxWeighing.cpp -o Code04
// 说明    ：这是用 double 判整数的版本，后期新增数据卡精度，能过的是 Code04_FindMaxWeighing2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_FindMaxWeighing {

    static const int MAXN = 102;

    inline static int data[MAXN][MAXN];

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

    // 如果计算结果不是合法方案返回0
    // 如果计算结果是合法方案返回最重三角形的编号
    static int check() {
        gauss(n);
        // 原版 Java 写的是 Double.MIN_VALUE（= 最小正数 4.9e-324，不是负的最大值），
        // C++ 对应写法是 numeric_limits<double>::min()，语义与原版一致
        double maxv = numeric_limits<double>::min();
        int maxt = 0;
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (mat[i][i] == 0) {
                return 0;
            }
            if (mat[i][n + 1] <= 0 || mat[i][n + 1] != (int) mat[i][n + 1]) {
                return 0;
            }
            if (maxv < mat[i][n + 1]) {
                maxv = mat[i][n + 1];
                maxt = 1;
                ans = i;
            } else if (maxv == mat[i][n + 1]) {
                maxt++;
            }
        }
        if (maxt > 1) {
            return 0;
        }
        return ans;
    }

    static void swapData(int i, int j) {
        std::swap(data[i], data[j]);
    }
};

#ifndef NO_MAIN
int main() {
    scanf("%d", &Code04_FindMaxWeighing::n);
    int n = Code04_FindMaxWeighing::n;
    for (int i = 1, m; i <= n + 1; i++) {
        scanf("%d", &m);
        for (int j = 1, cur; j <= m; j++) {
            scanf("%d", &cur);
            Code04_FindMaxWeighing::data[i][cur] = 1;
        }
        scanf("%d", &Code04_FindMaxWeighing::data[i][n + 1]);
    }
    int ans = 0;
    int times = 0;
    for (int k = 1; k <= n + 1; k++) {
        Code04_FindMaxWeighing::swapData(k, n + 1);
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n + 1; j++) {
                Code04_FindMaxWeighing::mat[i][j] = Code04_FindMaxWeighing::data[i][j];
            }
        }
        Code04_FindMaxWeighing::swapData(k, n + 1);
        int cur = Code04_FindMaxWeighing::check();
        if (cur != 0) {
            times++;
            ans = cur;
        }
    }
    if (times != 1) {
        printf("illegal\n");
    } else {
        printf("%d\n", ans);
    }
    return 0;
}
#endif