// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code02_MinimumCostForTickets
// 题目：最低票价（LeetCode 983）
//   days 是这一年要旅行的日子，三种通行证（1 天 / 7 天 / 30 天）价格为 costs[0..2]，
//   求覆盖 days 里每一天所需的最低消费。
// 题目链接：https://leetcode.cn/problems/minimum-cost-for-tickets/
// 原文件  ：src/class066/Code02_MinimumCostForTickets.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MinimumCostForTickets.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           三个版本：暴力尝试、记忆化搜索、严格位置依赖 dp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最低票价
// 在一个火车旅行很受欢迎的国度，你提前一年计划了一些火车旅行
// 在接下来的一年里，你要旅行的日子将以一个名为 days 的数组给出
// 每一项是一个从 1 到 365 的整数
// 火车票有 三种不同的销售方式
// 一张 为期1天 的通行证售价为 costs[0] 美元
// 一张 为期7天 的通行证售价为 costs[1] 美元
// 一张 为期30天 的通行证售价为 costs[2] 美元
// 通行证允许数天无限制的旅行
// 例如，如果我们在第 2 天获得一张 为期 7 天 的通行证
// 那么我们可以连着旅行 7 天(第2~8天)
// 返回 你想要完成在给定的列表 days 中列出的每一天的旅行所需要的最低消费
// 测试链接 : https://leetcode.cn/problems/minimum-cost-for-tickets/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_MinimumCostForTickets {

    // 无论提交什么方法都带着这个数组      0  1  2
    inline static int durations[3] = { 1, 7, 30 };

    // 暴力尝试
    static int mincostTickets1(vector<int>& days, vector<int>& costs) {
        return f1(days, costs, 0);
    }

    // days[i..... 最少花费是多少
    static int f1(vector<int>& days, vector<int>& costs, int i) {
        if (i == (int)days.size()) {
            // 后续已经无旅行了
            return 0;
        }
        // i下标 : 第days[i]天，有一场旅行
        // i.... 最少花费是多少
        int ans = INT_MAX;
        for (int k = 0, j = i; k < 3; k++) {
            // k是方案编号 : 0 1 2
            while (j < (int)days.size() && days[i] + durations[k] > days[j]) {
                // 因为方案2持续的天数最多，30天
                // 所以while循环最多执行30次
                // 枚举行为可以认为是O(1)
                j++;
            }
            ans = min(ans, costs[k] + f1(days, costs, j));
        }
        return ans;
    }

    // 暴力尝试改记忆化搜索
    // 从顶到底的动态规划
    static int mincostTickets2(vector<int>& days, vector<int>& costs) {
        int n = (int)days.size();
        // 原 Java: 每个位置都初始化成 Integer.MAX_VALUE
        vector<int> dp(n, INT_MAX);
        return f2(days, costs, 0, dp);
    }

    static int f2(vector<int>& days, vector<int>& costs, int i, vector<int>& dp) {
        if (i == (int)days.size()) {
            return 0;
        }
        if (dp[i] != INT_MAX) {
            return dp[i];
        }
        int ans = INT_MAX;
        for (int k = 0, j = i; k < 3; k++) {
            while (j < (int)days.size() && days[i] + durations[k] > days[j]) {
                j++;
            }
            ans = min(ans, costs[k] + f2(days, costs, j, dp));
        }
        dp[i] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    // 从底到顶的动态规划
    static const int MAXN = 366;

    inline static int dp[MAXN];

    static int mincostTickets3(vector<int>& days, vector<int>& costs) {
        int n = (int)days.size();
        // 原 Java: Arrays.fill(dp, 0, n + 1, Integer.MAX_VALUE)
        for (int i = 0; i <= n; i++) {
            dp[i] = INT_MAX;
        }
        dp[n] = 0;
        for (int i = n - 1; i >= 0; i--) {
            for (int k = 0, j = i; k < 3; k++) {
                while (j < (int)days.size() && days[i] + durations[k] > days[j]) {
                    j++;
                }
                dp[i] = min(dp[i], costs[k] + dp[j]);
            }
        }
        return dp[0];
    }

};

#ifndef NO_MAIN
// 本地自测：先读 n，再读 costs 三个数，最后读 n 个旅行日
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> costs(3), days(n);
    for (int i = 0; i < 3; i++) {
        cin >> costs[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> days[i];
    }
    cout << Code02_MinimumCostForTickets::mincostTickets3(days, costs) << '\n';
    return 0;
}
#endif