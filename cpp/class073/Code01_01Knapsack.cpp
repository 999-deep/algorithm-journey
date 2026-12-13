// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code01_01Knapsack
// 题目：01背包(模版)（洛谷 P1048 采药）
//   给定正数 t 表示背包容量，有 n 个货物，每个货物只能选一次，
//   第 i 个货物有体积 cost[i] 和价值 val[i]，
//   返回不超过总容量的情况下能获得的最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1048
// 原文件  ：src/class073/Code01_01Knapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_01Knapsack.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_01Knapsack {

    static const int MAXM = 101;
    static const int MAXT = 1001;

    inline static int cost[MAXM];
    inline static int val[MAXM];
    inline static int dp[MAXT];

    inline static int t, n;

    // 严格位置依赖的动态规划
    // n个物品编号1~n，第i号物品的花费cost[i]、价值val[i]
    // cost、val数组是全局变量，已经把数据读入了
    static int compute1() {
        vector<vector<int>> dp2(n + 1, vector<int>(t + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= t; j++) {
                // 不要i号物品
                dp2[i][j] = dp2[i - 1][j];
                if (j - cost[i] >= 0) {
                    // 要i号物品
                    dp2[i][j] = max(dp2[i][j], dp2[i - 1][j - cost[i]] + val[i]);
                }
            }
        }
        return dp2[n][t];
    }

    // 空间压缩
    static int compute2() {
        fill(dp, dp + t + 1, 0);
        for (int i = 1; i <= n; i++) {
            for (int j = t; j >= cost[i]; j--) {
                dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
            }
        }
        return dp[t];
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main 的输入输出逻辑：多组数据读到 EOF
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java main 直接访问类内静态成员；C++ 的 main 在类外，这里取引用/指针保持写法一致
    int& t = Code01_01Knapsack::t;
    int& n = Code01_01Knapsack::n;
    int* cost = Code01_01Knapsack::cost;
    int* val = Code01_01Knapsack::val;
    while (cin >> t >> n) {
        for (int i = 1; i <= n; i++) {
            cin >> cost[i] >> val[i];
        }
        cout << Code01_01Knapsack::compute2() << '\n';
    }
    return 0;
}
#endif