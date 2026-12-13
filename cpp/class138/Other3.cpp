// ============================================================
// 第 138 集【扩展】01分数规划  ·  Other3
// 题目：Desert King（最优比率生成树）——固定 60 次二分版本
// 题目链接：http://poj.org/problem?id=2728
// 原文件  ：src/class138/Other3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Other3.cpp -o Other3
// ============================================================
// 题目3，最优比率生成树，另一种二分的写法
// 思路是不变的，二分的写法多种多样
// 代码中打注释的位置，就是更简单的二分逻辑，其他代码没有变化
// 测试链接 : http://poj.org/problem?id=2728
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 注：类内静态数组沿用原 Java 的 x/y/z；main 里的局部 double x 会遮住不带前缀的 x，
// 所以 main 里访问数组一律写 S::x。
struct Other3 {

    static const int MAXN = 1001;

    inline static int x[MAXN];

    inline static int y[MAXN];

    inline static int z[MAXN];

    inline static double dist[MAXN][MAXN];

    inline static double cost[MAXN][MAXN];

    inline static bool visit[MAXN];

    inline static double value[MAXN];

    inline static int n;

    static double prim(double x) {
        for (int i = 1; i <= n; i++) {
            visit[i] = false;
            value[i] = cost[1][i] - x * dist[1][i];
        }
        visit[1] = true;
        double sum = 0;
        for (int i = 1; i <= n - 1; i++) {
            double minDist = DBL_MAX;
            int next = 0;
            for (int j = 1; j <= n; j++) {
                if (!visit[j] && value[j] < minDist) {
                    minDist = value[j];
                    next = j;
                }
            }
            sum += minDist;
            visit[next] = true;
            for (int j = 1; j <= n; j++) {
                if (!visit[j] && value[j] > cost[next][j] - x * dist[next][j]) {
                    value[j] = cost[next][j] - x * dist[next][j];
                }
            }
        }
        return sum;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Other3;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double d;
    cin >> d;
    S::n = (int)d;
    while (S::n != 0) {
        for (int i = 1; i <= S::n; i++) {
            cin >> d;
            S::x[i] = (int)d;
            cin >> d;
            S::y[i] = (int)d;
            cin >> d;
            S::z[i] = (int)d;
        }
        for (int i = 1; i <= S::n; i++) {
            for (int j = 1; j <= S::n; j++) {
                if (i != j) {
                    S::dist[i][j] = sqrt((double)(S::x[i] - S::x[j]) * (S::x[i] - S::x[j]) +
                                         (double)(S::y[i] - S::y[j]) * (S::y[i] - S::y[j]));
                    S::cost[i][j] = abs(S::z[i] - S::z[j]);
                }
            }
        }
        double l = 0, r = 100, x;
        // 二分进行60次，足够达到题目要求的精度
        // 二分完成后，l就是答案
        for (int i = 1; i <= 60; i++) {
            x = (l + r) / 2;
            if (S::prim(x) <= 0) {
                r = x;
            } else {
                l = x;
            }
        }
        printf("%.3f\n", l);
        cin >> d;
        S::n = (int)d;
    }
    cout.flush();
    return 0;
}
#endif