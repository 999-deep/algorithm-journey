// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code05_DependentKnapsack
// 题目：有依赖的背包(模版)（洛谷 P1064 金明的预算方案）
//   物品分主件和附件，每个主件最多 2 个附件，附件不能单独买。
//   每件物品有价格 v、重要度 p、归属 q，花费 v，收益 v*p。
//   给定 m 件商品和总钱数 n，求不违反购买规则的最大收益。
// 题目链接：https://www.luogu.com.cn/problem/P1064
// 题目链接：https://www.nowcoder.com/practice/f9c6f980eeec43ef85be20755ddbeaf4
// 原文件  ：src/class073/Code05_DependentKnapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DependentKnapsack.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_DependentKnapsack {

    static const int MAXN = 33001;
    static const int MAXM = 61;

    inline static int cost[MAXM];
    inline static int val[MAXM];
    inline static bool king[MAXM];
    inline static int fans[MAXM];
    inline static int follows[MAXM][2];
    inline static int dp[MAXN];

    inline static int n, m;

    static void clean() {
        for (int i = 1; i <= m; i++) {
            fans[i] = 0;
        }
    }

    // 严格位置依赖的动态规划
    static int compute1() {
        // dp[0][....] = 0 : 无商品的时候
        vector<vector<int>> dp2(m + 1, vector<int>(n + 1, 0));
        // p : 上次展开的主商品编号
        int p = 0;
        for (int i = 1, fan1, fan2; i <= m; i++) {
            if (king[i]) {
                for (int j = 0; j <= n; j++) {
                    // dp[i][j] : 0...i范围上，只关心主商品，并且进行展开
                    //            花费不超过j的情况下，获得的最大收益
                    // 可能性1 : 不考虑当前主商品
                    dp2[i][j] = dp2[p][j];
                    if (j - cost[i] >= 0) {
                        // 可能性2 : 考虑当前主商品，只要主
                        dp2[i][j] = max(dp2[i][j], dp2[p][j - cost[i]] + val[i]);
                    }
                    // fan1 : 如果有附1商品，编号给fan1，如果没有，fan1 == -1
                    // fan2 : 如果有附2商品，编号给fan2，如果没有，fan2 == -1
                    fan1 = fans[i] >= 1 ? follows[i][0] : -1;
                    fan2 = fans[i] >= 2 ? follows[i][1] : -1;
                    if (fan1 != -1 && j - cost[i] - cost[fan1] >= 0) {
                        // 可能性3 : 主 + 附1
                        dp2[i][j] = max(dp2[i][j], dp2[p][j - cost[i] - cost[fan1]] + val[i] + val[fan1]);
                    }
                    if (fan2 != -1 && j - cost[i] - cost[fan2] >= 0) {
                        // 可能性4 : 主 + 附2
                        dp2[i][j] = max(dp2[i][j], dp2[p][j - cost[i] - cost[fan2]] + val[i] + val[fan2]);
                    }
                    if (fan1 != -1 && fan2 != -1 && j - cost[i] - cost[fan1] - cost[fan2] >= 0) {
                        // 可能性5 : 主 + 附1 + 附2
                        dp2[i][j] = max(dp2[i][j],
                                        dp2[p][j - cost[i] - cost[fan1] - cost[fan2]] + val[i] + val[fan1] + val[fan2]);
                    }
                }
                p = i;
            }
        }
        return dp2[p][n];
    }

    // 空间压缩
    static int compute2() {
        fill(dp, dp + n + 1, 0);
        for (int i = 1, fan1, fan2; i <= m; i++) {
            if (king[i]) {
                for (int j = n; j >= cost[i]; j--) {
                    dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
                    fan1 = fans[i] >= 1 ? follows[i][0] : -1;
                    fan2 = fans[i] >= 2 ? follows[i][1] : -1;
                    if (fan1 != -1 && j - cost[i] - cost[fan1] >= 0) {
                        dp[j] = max(dp[j], dp[j - cost[i] - cost[fan1]] + val[i] + val[fan1]);
                    }
                    if (fan2 != -1 && j - cost[i] - cost[fan2] >= 0) {
                        dp[j] = max(dp[j], dp[j - cost[i] - cost[fan2]] + val[i] + val[fan2]);
                    }
                    if (fan1 != -1 && fan2 != -1 && j - cost[i] - cost[fan1] - cost[fan2] >= 0) {
                        dp[j] = max(dp[j],
                                    dp[j - cost[i] - cost[fan1] - cost[fan2]] + val[i] + val[fan1] + val[fan2]);
                    }
                }
            }
        }
        return dp[n];
    }

    // 单组数据求解（原写死在 main 里的读入+建图过程，抽成函数便于对拍；输入输出逻辑不变）
    // items[i] = {价格v, 重要度p, 归属q}，下标 1~m
    static int run(int nIn, int mIn, const vector<array<int, 3>>& items) {
        n = nIn;
        m = mIn;
        clean();
        for (int i = 1; i <= m; i++) {
            int v = items[i][0], p = items[i][1], q = items[i][2];
            cost[i] = v;
            val[i] = v * p;
            king[i] = q == 0;
            if (q != 0) {
                follows[q][fans[q]++] = i;
            }
        }
        return compute2();
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main 的输入输出逻辑：多组数据读到 EOF
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java main 直接访问类内静态成员；C++ 的 main 在类外，这里取引用保持写法一致
    int& n = Code05_DependentKnapsack::n;
    int& m = Code05_DependentKnapsack::m;
    while (cin >> n >> m) {
        vector<array<int, 3>> items(m + 1);
        for (int i = 1, v, p, q; i <= m; i++) {
            cin >> v >> p >> q;
            items[i] = {v, p, q};
        }
        cout << Code05_DependentKnapsack::run(n, m, items) << '\n';
    }
    return 0;
}
#endif