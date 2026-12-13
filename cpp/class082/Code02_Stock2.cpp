// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code02_Stock2
// 题目：买卖股票的最佳时机 II
//   可以无限次买卖（同一时刻最多持有一股，当天可买可卖），求最大利润。
// 题目链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-ii/
// 原文件  ：src/class082/Code02_Stock2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Stock2.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 买卖股票的最佳时机 II
// 给你一个整数数组 prices ，其中 prices[i] 表示某支股票第 i 天的价格
// 在每一天，你可以决定是否购买和/或出售股票
// 你在任何时候 最多 只能持有 一股 股票
// 你也可以先购买，然后在 同一天 出售
// 返回 你能获得的 最大 利润
// 测试链接 : https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-ii/

// 保留原 Java 类名
struct Code02_Stock2 {

    static int maxProfit(vector<int>& prices) {
        int ans = 0;
        for (int i = 1; i < (int)prices.size(); i++) {
            ans += std::max(prices[i] - prices[i - 1], 0);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 先读 n，再读 n 个价格，输出 maxProfit
    int n;
    if (scanf("%d", &n) == 1 && n > 0) {
        vector<int> prices(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &prices[i]);
        }
        printf("%d\n", Code02_Stock2::maxProfit(prices));
    }
    return 0;
}
#endif