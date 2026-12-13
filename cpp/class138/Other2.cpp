// ============================================================
// 第 138 集【扩展】01分数规划  ·  Other2
// 题目：牛群的才艺展示（Talent Show）——固定 60 次二分版本
// 题目链接：https://www.luogu.com.cn/problem/P4377
// 原文件  ：src/class138/Other2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Other2.cpp -o Other2
// ============================================================
// 题目2，牛群的才艺展示，另一种二分的写法
// 思路是不变的，二分的写法多种多样
// 代码中打注释的位置，就是更简单的二分逻辑，其他代码没有变化
// 测试链接 : https://www.luogu.com.cn/problem/P4377
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Other2 {

    static const int MAXN = 251;

    static const int MAXW = 1001;

    static constexpr double NA = -1e9;

    inline static int weight[MAXN];

    inline static int talent[MAXN];

    inline static double value[MAXN];

    inline static double dp[MAXW];

    inline static int n, w;

    static bool check(double x) {
        for (int i = 1; i <= n; i++) {
            value[i] = (double)talent[i] - x * weight[i];
        }
        dp[0] = 0;
        fill(dp + 1, dp + w + 1, NA);
        for (int i = 1; i <= n; i++) {
            for (int p = w, j; p >= 0; p--) {
                j = (int)(p + weight[i]);
                if (j >= w) {
                    dp[w] = max(dp[w], dp[p] + value[i]);
                } else {
                    dp[j] = max(dp[j], dp[p] + value[i]);
                }
            }
        }
        return dp[w] >= 0;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Other2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double d;
    cin >> d;
    S::n = (int)d;
    cin >> d;
    S::w = (int)d;
    for (int i = 1; i <= S::n; i++) {
        cin >> d;
        S::weight[i] = (int)d;
        cin >> d;
        S::talent[i] = (int)d;
    }
    double l = 0, r = 0, x;
    for (int i = 1; i <= S::n; i++) {
        r += S::talent[i];
    }
    // 二分进行60次，足够达到题目要求的精度
    // 二分完成后，l就是答案
    for (int i = 1; i <= 60; i++) {
        x = (l + r) / 2;
        if (S::check(x)) {
            l = x;
        } else {
            r = x;
        }
    }
    cout << (int)(l * 1000) << "\n";
    cout.flush();
    return 0;
}
#endif