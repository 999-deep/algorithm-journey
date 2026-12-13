// ============================================================
// 第 074 集【必备】背包dp-分组背包、完全背包  ·  Code03_UnboundedKnapsack
// 题目：完全背包(模版)
//   容量 t，m 种货物，每种可任取，体积 costs[i] 价值 values[i]，求最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1616
// 原文件  ：src/class074/Code03_UnboundedKnapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_UnboundedKnapsack.cpp -o Code03
// 提交洛谷时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_UnboundedKnapsack {

    static const int MAXM = 10001;

    static const int MAXT = 10000001;

    inline static int cost[MAXM];

    inline static int val[MAXM];

    inline static long long dp[MAXT];

    inline static int t, m;

    // 严格位置依赖的动态规划
    // 会空间不够，导致无法通过全部测试用例
    static long long compute1() {
        // dp[0][.....] = 0
        // 原 java 是 int[][] dp = new int[m + 1][t + 1]，这里同样二维，
        // 但用 vector 放在堆上（栈放不下）
        vector<vector<int>> table(m + 1, vector<int>(t + 1, 0));
        for (int i = 1; i <= m; i++) {
            for (int j = 0; j <= t; j++) {
                table[i][j] = table[i - 1][j];
                if (j - cost[i] >= 0) {
                    table[i][j] = max(table[i][j], table[i][j - cost[i]] + val[i]);
                }
            }
        }
        return table[m][t];
    }

    // 空间压缩
    // 可以通过全部测试用例
    static long long compute2() {
        fill(dp + 1, dp + t + 1, 0);
        for (int i = 1; i <= m; i++) {
            for (int j = cost[i]; j <= t; j++) {
                dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
            }
        }
        return dp[t];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code03_UnboundedKnapsack::t >> Code03_UnboundedKnapsack::m) {
        int m = Code03_UnboundedKnapsack::m;
        for (int i = 1; i <= m; i++) {
            cin >> Code03_UnboundedKnapsack::cost[i] >> Code03_UnboundedKnapsack::val[i];
        }
        cout << Code03_UnboundedKnapsack::compute2() << '\n';
    }
    return 0;
}
#endif