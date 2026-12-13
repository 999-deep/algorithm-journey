// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code01_Stock1
// 题目：买卖股票的最佳时机
//   只能选一天买入、之后的另一天卖出，求最大利润；不能盈利返回 0。
// 题目链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/
// 原文件  ：src/class082/Code01_Stock1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Stock1.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 买卖股票的最佳时机
// 给定一个数组 prices ，它的第 i 个元素 prices[i] 表示一支给定股票第 i 天的价格
// 你只能选择 某一天 买入这只股票，并选择在 未来的某一个不同的日子 卖出该股票
// 设计一个算法来计算你所能获取的最大利润
// 返回你可以从这笔交易中获取的最大利润
// 如果你不能获取任何利润，返回 0
// 测试链接 : https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/

// 保留原 Java 类名
struct Code01_Stock1 {

    static int maxProfit(vector<int>& prices) {
        int ans = 0;
        for (int i = 1, min = prices[0]; i < (int)prices.size(); i++) {
            // min : 0...i范围上的最小值
            min = std::min(min, prices[i]);
            ans = std::max(ans, prices[i] - min);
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
        printf("%d\n", Code01_Stock1::maxProfit(prices));
    }
    return 0;
}
#endif