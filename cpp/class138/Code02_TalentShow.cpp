// ============================================================
// 第 138 集【扩展】01分数规划  ·  Code02_TalentShow
// 题目：牛群的才艺展示（Talent Show）
//   n 头牛各有重量、才艺，选若干头使总重量不少于 w，
//   让 sum(才艺) / sum(重量) 尽量大，返回 *1000 的整数部分
// 题目链接：https://www.luogu.com.cn/problem/P4377
// 原文件  ：src/class138/Code02_TalentShow.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TalentShow.cpp -o Code02
// ============================================================
// 牛群的才艺展示
// 一共有n只牛，每只牛有重量和才艺两个属性值
// 要求一定要选若干只牛，使得总重量不少于w，并且选出的牛，希望让
// 才艺的和 / 重量的和，这个比值尽量大
// 返回该比值 * 1000的整数结果，小数部分舍弃
// 1 <= n <= 250
// 1 <= w <= 1000
// 1 <= 牛的重量 <= 10^6
// 1 <= 牛的才艺 <= 10^3
// 测试链接 : https://www.luogu.com.cn/problem/P4377
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TalentShow {

    static const int MAXN = 251;

    static const int MAXW = 1001;

    // 足够小代表无效解
    static constexpr double NA = -1e9;

    // 最小精度
    static constexpr double sml = 1e-6;

    // 重量
    inline static int weight[MAXN];

    // 才艺
    inline static int talent[MAXN];

    // (才艺 - x * 重量)的结余
    inline static double value[MAXN];

    // dp[i][j] : 1...i号牛自由选择，重量必须是j的情况下，最大的结余和
    // 特别的，dp[i][w]表示1...i号牛自由选择，重量必须是w、w+1...的所有情况中，最大的结余和
    // 为了节省时间和空间选择这么定义，同时做空间压缩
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
    using S = Code02_TalentShow;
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
    double ans = 0;
    while (l < r && r - l >= S::sml) {
        x = (l + r) / 2;
        if (S::check(x)) {
            ans = x;
            l = x + S::sml;
        } else {
            r = x - S::sml;
        }
    }
    cout << (int)(ans * 1000) << "\n";
    cout.flush();
    return 0;
}
#endif