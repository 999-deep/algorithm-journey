// ============================================================
// 第 075 集【必备】背包dp-多重背包、混合背包  ·  Code01_BoundedKnapsack
// 题目：宝物筛选（多重背包，不优化枚举）
//   一共有 n 种货物，背包容量为 t，每种货物的价值 v[i]、重量 w[i]、数量 c[i] 都给出，
//   返回选择货物不超过背包容量的情况下，能得到的最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1776
// 原文件  ：src/class075/Code01_BoundedKnapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BoundedKnapsack.cpp -o Code01
// 说明    ：ACM 模式，提交洛谷时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 多重背包不进行枚举优化
// 宝物筛选
// 一共有n种货物, 背包容量为t
// 每种货物的价值(v[i])、重量(w[i])、数量(c[i])都给出
// 请返回选择货物不超过背包容量的情况下，能得到的最大的价值
// 测试链接 : https://www.luogu.com.cn/problem/P1776
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code01_BoundedKnapsack {

    static const int MAXN = 101;
    static const int MAXW = 40001;

    inline static int v[MAXN];
    inline static int w[MAXN];
    inline static int c[MAXN];
    inline static int dp[MAXW];

    inline static int n, t;

    // 严格位置依赖的动态规划
    // 时间复杂度O(n * t * 每种商品的平均个数)
    static int compute1() {
        // dp[0][....] = 0，表示没有货物的情况下，背包容量不管是多少，最大价值都是0
        vector<vector<int>> dp(n + 1, vector<int>(t + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= t; j++) {
                dp[i][j] = dp[i - 1][j];
                for (int k = 1; k <= c[i] && w[i] * k <= j; k++) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j - k * w[i]] + k * v[i]);
                }
            }
        }
        return dp[n][t];
    }

    // 空间压缩
    // 部分测试用例超时
    // 因为没有优化枚举
    // 时间复杂度O(n * t * 每种商品的平均个数)
    // 注意：原 Java 里 dp 是全局数组，这里同样只分配一次；
    //       多组数据复用同一个 dp 需要调用方自己清空（P1776 只有一组数据，不受影响）。
    static int compute2() {
        for (int i = 1; i <= n; i++) {
            for (int j = t; j >= 0; j--) {
                for (int k = 1; k <= c[i] && w[i] * k <= j; k++) {
                    dp[j] = max(dp[j], dp[j - k * w[i]] + k * v[i]);
                }
            }
        }
        return dp[t];
    }

    // 原 Java main 的输入输出逻辑（抽成 run 便于 tests.cpp 直接喂字符串输入）
    static void run(istream& in, ostream& out) {
        while (in >> n) {
            in >> t;
            for (int i = 1; i <= n; i++) {
                in >> v[i] >> w[i] >> c[i];
            }
            out << compute2() << '\n';
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code01_BoundedKnapsack::run(cin, cout);
    return 0;
}
#endif
