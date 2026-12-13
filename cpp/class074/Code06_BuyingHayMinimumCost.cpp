// ============================================================
// 第 074 集【必备】背包dp-分组背包、完全背包  ·  Code06_BuyingHayMinimumCost
// 题目：购买足量干草的最小花费（USACO Buying Hay / 洛谷 P2918）
//   n 个公司，买 1 次花 cost[i] 得 val[i] 磅干草，可买任意次，
//   至少凑够 h 磅，求最小花费（完全背包 + 容量向上扩充）。
// 题目链接：https://www.luogu.com.cn/problem/P2918
// 原文件  ：src/class074/Code06_BuyingHayMinimumCost.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_BuyingHayMinimumCost.cpp -o Code06
// 提交洛谷时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_BuyingHayMinimumCost {

    static const int MAXN = 101;

    static const int MAXM = 55001;

    inline static int val[MAXN];

    inline static int cost[MAXN];

    inline static int dp[MAXM];

    inline static int n, h, maxv, m;

    // dp[i][j] : 1...i里挑公司，购买严格j磅干草，需要的最少花费
    // 1) dp[i-1][j]
    // 2) dp[i][j-val[i]] + cost[i]
    // 两种可能性中选最小
    // 但是关于j需要进行一定的扩充，原因视频里讲了
    static int compute1() {
        const int INF = INT_MAX;
        vector<vector<int>> table(n + 1, vector<int>(m + 1, INF));
        // Arrays.fill(dp[0], 1, m + 1, Integer.MAX_VALUE) 只把 1..m 置 INF，第 0 列留 0
        fill(table[0].begin() + 1, table[0].begin() + m + 1, INF);
        table[0][0] = 0;
        for (int i = 1; i <= n; i++) {
            table[i][0] = 0;
            for (int j = 0; j <= m; j++) {
                table[i][j] = table[i - 1][j];
                if (j - val[i] >= 0 && table[i][j - val[i]] != INF) {
                    table[i][j] = min(table[i][j], table[i][j - val[i]] + cost[i]);
                }
            }
        }
        int ans = INT_MAX;
        // >= h
        // h h+1 h+2 ... m
        for (int j = h; j <= m; j++) {
            ans = min(ans, table[n][j]);
        }
        return ans;
    }

    // 空间压缩
    static int compute2() {
        const int INF = INT_MAX;
        fill(dp + 1, dp + m + 1, INF);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = val[i]; j <= m; j++) {
                if (dp[j - val[i]] != INF) {
                    dp[j] = min(dp[j], dp[j - val[i]] + cost[i]);
                }
            }
        }
        int ans = INT_MAX;
        for (int j = h; j <= m; j++) {
            ans = min(ans, dp[j]);
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code06_BuyingHayMinimumCost::n >> Code06_BuyingHayMinimumCost::h) {
        int n = Code06_BuyingHayMinimumCost::n;
        int h = Code06_BuyingHayMinimumCost::h;
        Code06_BuyingHayMinimumCost::maxv = 0;
        for (int i = 1; i <= n; i++) {
            cin >> Code06_BuyingHayMinimumCost::val[i] >> Code06_BuyingHayMinimumCost::cost[i];
            Code06_BuyingHayMinimumCost::maxv =
                max(Code06_BuyingHayMinimumCost::maxv, Code06_BuyingHayMinimumCost::val[i]);
        }
        // 最核心的一句
        // 包含重要分析
        Code06_BuyingHayMinimumCost::m = h + Code06_BuyingHayMinimumCost::maxv;
        cout << Code06_BuyingHayMinimumCost::compute2() << '\n';
    }
    return 0;
}
#endif