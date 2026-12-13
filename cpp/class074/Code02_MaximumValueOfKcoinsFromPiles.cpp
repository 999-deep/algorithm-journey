// ============================================================
// 第 074 集【必备】背包dp-分组背包、完全背包  ·  Code02_MaximumValueOfKcoinsFromPiles
// 题目：从栈中取出K个硬币的最大面值和（LeetCode 2218）
//   n 个栈，每次只能从栈顶取 1 枚，恰好取 k 次，求最大面值和。
// 题目链接：https://leetcode.cn/problems/maximum-value-of-k-coins-from-piles/
// 原文件  ：src/class074/Code02_MaximumValueOfKcoinsFromPiles.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaximumValueOfKcoinsFromPiles.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MaximumValueOfKcoinsFromPiles {

    // piles是一组一组的硬币
    // m是容量，表示一定要进行m次操作
    // dp[i][j] : 1~i组上，一共拿走j个硬币的情况下，获得的最大价值
    // 1) 不要i组的硬币 : dp[i-1][j]
    // 2) i组里尝试每一种方案
    // 比如，i组里拿走前k个硬币的方案 : dp[i-1][j-k] + 从顶部开始前k个硬币的价值和
    // 枚举每一个k，选出最大值
    static int maxValueOfCoins1(const vector<vector<int>>& piles, int m) {
        int n = piles.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) {
            // i从1组开始（我们的设定），但是题目中的piles是从下标0开始的
            // 所以来到i的时候，piles.get(i-1)是当前组
            const vector<int>& team = piles[i - 1];
            int t = min((int)team.size(), m);
            // 预处理前缀和，为了加速计算
            vector<int> preSum(t + 1, 0);
            for (int j = 0, sum = 0; j < t; j++) {
                sum += team[j];
                preSum[j + 1] = sum;
            }
            // 更新动态规划表
            for (int j = 0; j <= m; j++) {
                // 当前组一个硬币也不拿的方案
                dp[i][j] = dp[i - 1][j];
                for (int k = 1; k <= min(t, j); k++) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j - k] + preSum[k]);
                }
            }
        }
        return dp[n][m];
    }

    // 空间压缩
    static int maxValueOfCoins2(const vector<vector<int>>& piles, int m) {
        vector<int> dp(m + 1, 0);
        for (const vector<int>& team : piles) {
            int t = min((int)team.size(), m);
            vector<int> preSum(t + 1, 0);
            for (int j = 0, sum = 0; j < t; j++) {
                sum += team[j];
                preSum[j + 1] = sum;
            }
            for (int j = m; j > 0; j--) {
                for (int k = 1; k <= min(t, j); k++) {
                    dp[j] = max(dp[j], dp[j - k] + preSum[k]);
                }
            }
        }
        return dp[m];
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 无 main（LeetCode 模式），这里给一个配合 LeetCode 示例的读入：
    // 第一行 n m，随后 n 行：每行第一个数 len，然后 len 个面值
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }
    vector<vector<int>> piles(n);
    for (int i = 0; i < n; i++) {
        int len;
        cin >> len;
        piles[i].resize(len);
        for (int j = 0; j < len; j++) {
            cin >> piles[i][j];
        }
    }
    cout << Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins2(piles, m) << '\n';
    return 0;
}
#endif