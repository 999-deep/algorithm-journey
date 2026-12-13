// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code02_BuyGoodsHaveDiscount
// 题目：夏季特惠（LeetCode 题目 tJau2o）
//   预算 x，n 个游戏的原价 a_i、现价 b_i、快乐值 w_i。
//   只要「获得的总优惠金额 >= 超过预算的总金额」，心理上就不吃亏，
//   在心理不吃亏的前提下，求能获得的最大快乐值。
// 题目链接：https://leetcode.cn/problems/tJau2o/
// 原文件  ：src/class073/Code02_BuyGoodsHaveDiscount.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_BuyGoodsHaveDiscount.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_BuyGoodsHaveDiscount {

    static const int MAXN = 501;
    static const int MAXX = 100001;

    // 对于"一定要买的商品"，直接买！
    // 只把"需要考虑的商品"放入cost、val数组
    inline static int cost[MAXN];
    inline static long long val[MAXN];

    inline static int n, m, x;

    // 单组数据求解（原写死在 main 里的过程，抽成函数便于对拍；输入输出逻辑不变）
    // items[i] = {原价pre, 现价cur, 快乐值happy}
    static long long run(int nIn, int xIn, const vector<array<long long, 3>>& items) {
        n = nIn;
        x = xIn;
        m = 1;
        long long ans = 0;
        long long happy = 0;
        for (int i = 0; i < n; i++) {
            // 原价
            long long pre = items[i][0];
            // 现价
            long long cur = items[i][1];
            // 快乐值
            happy = items[i][2];
            long long well = pre - cur - cur;
            // 如下是一件"一定要买的商品"
            // 预算 = 100，商品原价 = 10，打折后 = 3
            // 那么好处(well) = (10 - 3) - 3 = 4
            // 所以，可以认为这件商品把预算增加到了104！一定要买！
            // 如下是一件"需要考虑的商品"
            // 预算 = 104，商品原价 = 10，打折后 = 8
            // 那么好处(well) = (10 - 8) - 8 = -6
            // 所以，可以认为这件商品就花掉6元！
            // 也就是说以后花的不是打折后的值，是"坏处"
            if (well >= 0) {
                x += (int)well;
                ans += happy;
            } else {
                cost[m] = (int)(-well);
                val[m++] = happy;
            }
        }
        ans += compute();
        return ans;
    }

    static long long compute() {
        // 原版用固定长度 MAXX 的全局 dp 数组，
        // 但 x 会随"一定要买的商品"变大，超过 MAXX 就越界，
        // 这里按当前 x 动态开（语义与 Arrays.fill(dp, 0, x + 1, 0) 一致）
        vector<long long> dp(x + 1, 0);
        // 【修正原版 bug】原 Java 写的是 for (int i = 1; i <= m; i++)，
        // 但 m 是"下一个空位"（真正可用的商品是 1 ~ m-1），i == m 那一格是未赋值/上一组数据残留的。
        // 首组数据时 cost[m] 和 val[m] 恰好都是 0，所以看不出问题；多组数据时会把上一组的值
        // 当成一件 cost 很小、价值很大的商品带进来，答案偏大。这里改成 i < m。
        for (int i = 1; i < m; i++) {
            for (int j = x; j >= cost[i]; j--) {
                dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
            }
        }
        return dp[x];
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main 的输入输出逻辑：多组数据读到 EOF
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java main 直接访问类内静态成员；C++ 的 main 在类外，这里取引用保持写法一致
    int& n = Code02_BuyGoodsHaveDiscount::n;
    int& x = Code02_BuyGoodsHaveDiscount::x;
    while (cin >> n >> x) {
        vector<array<long long, 3>> items(n);
        for (int i = 0; i < n; i++) {
            // 原价、现价、快乐值
            long long pre, cur, happy;
            cin >> pre >> cur >> happy;
            items[i] = {pre, cur, happy};
        }
        cout << Code02_BuyGoodsHaveDiscount::run(n, x, items) << '\n';
    }
    return 0;
}
#endif