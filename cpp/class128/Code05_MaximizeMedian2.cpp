// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code05_MaximizeMedian2
// 题目：最大平均值和中位数（AtCoder ABC236 E）
//   从长度 n 的数组 arr 里选一些数，要求任意相邻两个数至少选一个。
//   第一行输出被选数字的平均值的最大值（double，误差 1e-3 以内）；
//   第二行输出被选数字中位数的最大值（int，上中位数）。
//   2 <= n <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://atcoder.jp/contests/abc236/tasks/abc236_e
// 原文件  ：src/class128/Code05_MaximizeMedian2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximizeMedian2.cpp -o Code05_MaximizeMedian2
// 说明    ：ACM 模式；原 java 注释——提交时请把类名改成 "Main"
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MaximizeMedian2 {

    static const int MAXN = 100005;
    inline static int n;
    inline static int arr[MAXN];

    // 求最大平均数需要
    inline static double help1[MAXN];
    inline static double dp1[MAXN][2];

    // 求最大上中位数需要
    inline static int sorted[MAXN];
    inline static int help2[MAXN];
    inline static int dp2[MAXN][2];

    // 最大平均数
    // 课上没有讲，但是很好理解，也是二分答案
    // 假设arr中最小值为l，最大值为r
    // 那么最大平均值必然在[l, r]范围上
    // 假设平均值设为中点m，arr中所有的数字都减去m
    // 如果此时，任意两个相邻的数中至少有一个数被选择
    // 最后得到的结果 >= 0，说明最大平均值至少是m，去右侧二分
    // 否则去左侧二分
    static double average() {
        // 原 java 用 Double.MIN_VALUE（最小正数）当 r 的初值，靠 min/max 兜住；
        // C++ 这里直接用 ±DBL_MAX，语义更清楚。
        double l = DBL_MAX, r = -DBL_MAX, m;
        for (int i = 1; i <= n; i++) {
            l = min(l, (double)arr[i]);
            r = max(r, (double)arr[i]);
        }
        // 二分60次，足够让误差小于0.001
        for (int i = 1; i <= 60; i++) {
            m = (l + r) / 2;
            if (check1(m)) {
                l = m;
            } else {
                r = m;
            }
        }
        return l;
    }

    static bool check1(double x) {
        // arr中所有的数字都减去x，得到的数字填入help1
        for (int i = 1; i <= n; i++) {
            help1[i] = (double)arr[i] - x;
        }
        // 和课上讲的一样的逻辑
        // 任意两个相邻的数中至少有一个数被选择，去得到dp表
        dp1[n + 1][0] = dp1[n + 1][1] = 0;
        for (int i = n; i >= 1; i--) {
            dp1[i][0] = max(help1[i] + dp1[i + 1][0], dp1[i + 1][1]);
            dp1[i][1] = help1[i] + dp1[i + 1][0];
        }
        return dp1[1][0] >= 0;
    }

    // 最大上中位数，就和课上讲的一样了
    static int median() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        std::sort(sorted + 1, sorted + n + 1);
        int l = 1, r = n, m, ans = 0;
        while (l <= r) {
            m = (l + r) / 2;
            if (check2(sorted[m])) {
                ans = sorted[m];
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }

    static bool check2(int x) {
        for (int i = 1; i <= n; i++) {
            help2[i] = arr[i] >= x ? 1 : -1;
        }
        dp2[n + 1][0] = dp2[n + 1][1] = 0;
        for (int i = n; i >= 1; i--) {
            dp2[i][0] = max(help2[i] + dp2[i + 1][0], dp2[i + 1][1]);
            dp2[i][1] = help2[i] + dp2[i + 1][0];
        }
        return dp2[1][0] > 0;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code05_MaximizeMedian2::n;
    for (int i = 1; i <= Code05_MaximizeMedian2::n; i++) {
        cin >> Code05_MaximizeMedian2::arr[i];
    }
    printf("%.10f\n", Code05_MaximizeMedian2::average());
    printf("%d\n", Code05_MaximizeMedian2::median());
    return 0;
}
#endif