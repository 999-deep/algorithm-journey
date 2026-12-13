// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code06_Stack6
// 题目：买卖股票的最佳时机含冷冻期
//   可无限次买卖，卖出后第二天不能买入（冷冻 1 天），求最大利润。
// 题目链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-cooldown/
// 原文件  ：src/class082/Code06_Stack6.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Stack6.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           保留原作者的数组版 + 滚动变量版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 买卖股票的最佳时机含冷冻期
// 给定一个整数数组prices，其中第  prices[i] 表示第 i 天的股票价格
// 设计一个算法计算出最大利润
// 在满足以下约束条件下，你可以尽可能地完成更多的交易（多次买卖一支股票）:
// 卖出股票后，你无法在第二天买入股票 (即冷冻期为 1 天)
// 注意：你不能同时参与多笔交易（你必须在再次购买前出售掉之前的股票）
// 测试链接 : https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-cooldown/

// 保留原 Java 类名
struct Code06_Stack6 {

    static int maxProfit1(vector<int>& prices) {
        int n = (int)prices.size();
        if (n < 2) {
            return 0;
        }
        // prepare[i] : 0...i范围上，可以做无限次交易，获得收益的同时一定要扣掉一次购买，所有情况中的最好情况
        vector<int> prepare(n, 0);
        // done[i] : 0...i范围上，可以做无限次交易，能获得的最大收益
        vector<int> done(n, 0);
        prepare[1] = std::max(-prices[0], -prices[1]);
        done[1] = std::max(0, prices[1] - prices[0]);
        for (int i = 2; i < n; i++) {
            done[i] = std::max(done[i - 1], prepare[i - 1] + prices[i]);
            prepare[i] = std::max(prepare[i - 1], done[i - 2] - prices[i]);
        }
        return done[n - 1];
    }

    // 只是把方法1做了变量滚动更新(空间压缩)
    // 并没有新的东西
    static int maxProfit2(vector<int>& prices) {
        int n = (int)prices.size();
        if (n < 2) {
            return 0;
        }
        // prepare : prepare[i-1]
        int prepare = std::max(-prices[0], -prices[1]);
        // done2 : done[i-2]
        int done2 = 0;
        // done1 : done[i-1]
        int done1 = std::max(0, prices[1] - prices[0]);
        for (int i = 2, curDone; i < n; i++) {
            // curDone : done[i]
            curDone = std::max(done1, prepare + prices[i]);
            // prepare : prepare[i-1] -> prepare[i]
            prepare = std::max(prepare, done2 - prices[i]);
            done2 = done1;
            done1 = curDone;
        }
        return done1;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 先读 n，再读 n 个价格，输出两个版本的结果
    int n;
    if (scanf("%d", &n) == 1 && n > 0) {
        vector<int> prices(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &prices[i]);
        }
        printf("%d %d\n", Code06_Stack6::maxProfit1(prices), Code06_Stack6::maxProfit2(prices));
    }
    return 0;
}
#endif