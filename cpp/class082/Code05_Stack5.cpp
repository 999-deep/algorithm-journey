// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code05_Stack5
// 题目：买卖股票的最佳时机含手续费
//   可无限次买卖，每笔交易（一次买+一次卖）付一次手续费 fee，求最大利润。
// 题目链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/
// 原文件  ：src/class082/Code05_Stack5.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Stack5.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 买卖股票的最佳时机含手续费
// 给定一个整数数组 prices，其中 prices[i]表示第 i 天的股票价格
// 整数 fee 代表了交易股票的手续费用
// 你可以无限次地完成交易，但是你每笔交易都需要付手续费
// 如果你已经购买了一个股票，在卖出它之前你就不能再继续购买股票了。
// 返回获得利润的最大值
// 注意：这里的一笔交易指买入持有并卖出股票的整个过程，每笔交易你只需要为支付一次手续费
// 测试链接 : https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/

// 保留原 Java 类名
struct Code05_Stack5 {

    static int maxProfit(vector<int>& prices, int fee) {
        // prepare : 交易次数无限制情况下，获得收益的同时扣掉了一次购买和手续费之后，最好的情况
        int prepare = -prices[0] - fee;
        // done : 交易次数无限制情况下，能获得的最大收益
        int done = 0;
        for (int i = 1; i < (int)prices.size(); i++) {
            done = std::max(done, prepare + prices[i]);
            prepare = std::max(prepare, done - prices[i] - fee);
        }
        return done;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 先读 n fee，再读 n 个价格，输出 maxProfit
    int n, fee;
    if (scanf("%d %d", &n, &fee) == 2 && n > 0) {
        vector<int> prices(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &prices[i]);
        }
        printf("%d\n", Code05_Stack5::maxProfit(prices, fee));
    }
    return 0;
}
#endif