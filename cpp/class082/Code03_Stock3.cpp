// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code03_Stock3
// 题目：买卖股票的最佳时机 III
//   最多完成两笔交易（不能同时持股），求最大利润。
// 题目链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iii
// 原文件  ：src/class082/Code03_Stock3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Stock3.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           本文件保留了原作者的 4 个版本（枚举 → best 数组优化 → 合并循环 → 空间压缩）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 买卖股票的最佳时机 III
// 给定一个数组，它的第 i 个元素是一支给定的股票在第 i 天的价格。
// 设计一个算法来计算你所能获取的最大利润。你最多可以完成 两笔 交易
// 注意：你不能同时参与多笔交易，你必须在再次购买前出售掉之前的股票
// 测试链接 : https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iii

// 保留原 Java 类名
struct Code03_Stock3 {

    // 完全不优化枚举的方法
    // 通过不了，会超时
    static int maxProfit1(vector<int>& prices) {
        int n = (int)prices.size();
        // dp1[i] : 0...i范围上发生一次交易，不要求在i的时刻卖出，最大利润是多少
        vector<int> dp1(n, 0);
        for (int i = 1, min = prices[0]; i < n; i++) {
            min = std::min(min, prices[i]);
            dp1[i] = std::max(dp1[i - 1], prices[i] - min);
        }
        // dp2[i] : 0...i范围上发生两次交易，并且第二次交易在i时刻卖出，最大利润是多少
        vector<int> dp2(n, 0);
        int ans = 0;
        for (int i = 1; i < n; i++) {
            // 第二次交易一定要在i时刻卖出
            for (int j = 0; j <= i; j++) {
                // 枚举第二次交易的买入时机j <= i
                dp2[i] = std::max(dp2[i], dp1[j] + prices[i] - prices[j]);
            }
            ans = std::max(ans, dp2[i]);
        }
        return ans;
    }

    // 观察出优化枚举的方法
    // 引入best数组，需要分析能力
    static int maxProfit2(vector<int>& prices) {
        int n = (int)prices.size();
        // dp1[i] : 0...i范围上发生一次交易，不要求在i的时刻卖出，最大利润是多少
        vector<int> dp1(n, 0);
        for (int i = 1, min = prices[0]; i < n; i++) {
            min = std::min(min, prices[i]);
            dp1[i] = std::max(dp1[i - 1], prices[i] - min);
        }
        // best[i] : 0...i范围上，所有的dp1[i]-prices[i]，最大值是多少
        // 这是数组的设置完全是为了替代最后for循环的枚举行为
        vector<int> best(n, 0);
        best[0] = dp1[0] - prices[0];
        for (int i = 1; i < n; i++) {
            best[i] = std::max(best[i - 1], dp1[i] - prices[i]);
        }
        // dp2[i] : 0...i范围上发生两次交易，并且第二次交易在i时刻卖出，最大利润是多少
        vector<int> dp2(n, 0);
        int ans = 0;
        for (int i = 1; i < n; i++) {
            // 不需要枚举了
            // 因为，best[i]已经揭示了，0...i范围上，所有的dp1[i]-prices[i]，最大值是多少
            dp2[i] = best[i] + prices[i];
            ans = std::max(ans, dp2[i]);
        }
        return ans;
    }

    // 发现所有更新行为都可以放在一起
    // 并不需要写多个并列的for循环
    // 就是等义改写，不需要分析能力
    static int maxProfit3(vector<int>& prices) {
        int n = (int)prices.size();
        vector<int> dp1(n, 0);
        vector<int> best(n, 0);
        best[0] = -prices[0];
        vector<int> dp2(n, 0);
        int ans = 0;
        for (int i = 1, min = prices[0]; i < n; i++) {
            min = std::min(min, prices[i]);
            dp1[i] = std::max(dp1[i - 1], prices[i] - min);
            best[i] = std::max(best[i - 1], dp1[i] - prices[i]);
            dp2[i] = best[i] + prices[i];
            ans = std::max(ans, dp2[i]);
        }
        return ans;
    }

    // 发现只需要有限几个变量滚动更新下去就可以了
    // 空间压缩的版本
    // 就是等义改写，不需要分析能力
    static int maxProfit4(vector<int>& prices) {
        int dp1 = 0;
        int best = -prices[0];
        int ans = 0;
        for (int i = 1, min = prices[0]; i < (int)prices.size(); i++) {
            min = std::min(min, prices[i]);
            dp1 = std::max(dp1, prices[i] - min);
            best = std::max(best, dp1 - prices[i]);
            ans = std::max(ans, best + prices[i]); // ans = Math.max(ans, dp2);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 先读 n，再读 n 个价格，依次输出 4 个版本的结果
    int n;
    if (scanf("%d", &n) == 1 && n > 0) {
        vector<int> prices(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &prices[i]);
        }
        printf("%d %d %d %d\n", Code03_Stock3::maxProfit1(prices), Code03_Stock3::maxProfit2(prices),
               Code03_Stock3::maxProfit3(prices), Code03_Stock3::maxProfit4(prices));
    }
    return 0;
}
#endif