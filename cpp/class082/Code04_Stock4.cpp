// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code04_Stock4
// 题目：买卖股票的最佳时机 IV
//   最多完成 k 笔交易（不能同时持股），求最大利润。
// 题目链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iv/
// 原文件  ：src/class082/Code04_Stock4.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Stock4.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           保留原作者的 3 个版本 + free（= 股票问题 2）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 买卖股票的最佳时机 IV
// 给你一个整数数组 prices 和一个整数 k ，其中 prices[i] 是某支给定的股票在第 i 天的价格
// 设计一个算法来计算你所能获取的最大利润。你最多可以完成 k 笔交易
// 也就是说，你最多可以买 k 次，卖 k 次
// 注意：你不能同时参与多笔交易，你必须在再次购买前出售掉之前的股票
// 测试链接 : https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iv/

// 保留原 Java 类名
struct Code04_Stock4 {

    // 就是股票问题2
    static int free(vector<int>& prices) {
        int ans = 0;
        for (int i = 1; i < (int)prices.size(); i++) {
            ans += std::max(prices[i] - prices[i - 1], 0);
        }
        return ans;
    }

    static int maxProfit1(int k, vector<int>& prices) {
        int n = (int)prices.size();
        if (k >= n / 2) {
            // 这是一个剪枝
            // 如果k >= n / 2，那么代表所有上坡都可以抓到
            // 所有上坡都可以抓到 == 交易次数无限，所以回到股票问题2
            return free(prices);
        }
        vector<vector<int>> dp(k + 1, vector<int>(n, 0));
        for (int i = 1; i <= k; i++) {
            for (int j = 1; j < n; j++) {
                dp[i][j] = dp[i][j - 1];
                for (int p = 0; p < j; p++) {
                    dp[i][j] = std::max(dp[i][j], dp[i - 1][p] + prices[j] - prices[p]);
                }
            }
        }
        return dp[k][n - 1];
    }

    static int maxProfit2(int k, vector<int>& prices) {
        int n = (int)prices.size();
        if (k >= n / 2) {
            // 这是一个剪枝
            // 如果k >= n / 2，那么代表所有上坡都可以抓到
            // 所有上坡都可以抓到 == 交易次数无限，所以回到股票问题2
            return free(prices);
        }
        vector<vector<int>> dp(k + 1, vector<int>(n, 0));
        for (int i = 1, best; i <= k; i++) {
            best = dp[i - 1][0] - prices[0];
            for (int j = 1; j < n; j++) {
                // 用best变量替代了枚举行为
                dp[i][j] = std::max(dp[i][j - 1], best + prices[j]);
                best = std::max(best, dp[i - 1][j] - prices[j]);
            }
        }
        return dp[k][n - 1];
    }

    // 对方法2进行空间压缩的版本
    static int maxProfit3(int k, vector<int>& prices) {
        int n = (int)prices.size();
        if (k >= n / 2) {
            // 这是一个剪枝
            // 如果k >= n / 2，那么代表所有上坡都可以抓到
            // 所有上坡都可以抓到 == 交易次数无限，所以回到股票问题2
            return free(prices);
        }
        vector<int> dp(n, 0);
        for (int i = 1, best, tmp; i <= k; i++) {
            best = dp[0] - prices[0];
            for (int j = 1; j < n; j++) {
                tmp = dp[j];
                dp[j] = std::max(dp[j - 1], best + prices[j]);
                best = std::max(best, tmp - prices[j]);
            }
        }
        return dp[n - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 先读 k n，再读 n 个价格，依次输出 3 个版本的结果
    int k, n;
    if (scanf("%d %d", &k, &n) == 2 && n > 0) {
        vector<int> prices(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &prices[i]);
        }
        printf("%d %d %d\n", Code04_Stock4::maxProfit1(k, prices), Code04_Stock4::maxProfit2(k, prices),
               Code04_Stock4::maxProfit3(k, prices));
    }
    return 0;
}
#endif