// ============================================================
// 第 077 集【必备】区间dp-下  ·  Code05_MinimumCostToMergeStones
// 题目：合并石头的最低成本
//   n 堆石头排成一排，每次必须把连续 k 堆合并成一堆，成本为这 k 堆的总数，
//   求合并成一堆的最低成本；无法合并则返回 -1。
// 题目链接：https://leetcode.cn/problems/minimum-cost-to-merge-stones/
// 原文件  ：src/class077/Code05_MinimumCostToMergeStones.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MinimumCostToMergeStones.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 合并石头的最低成本
// 有 n 堆石头排成一排，第 i 堆中有 stones[i] 块石头
// 每次 移动 需要将 连续的 k 堆石头合并为一堆，而这次移动的成本为这 k 堆中石头的总数
// 返回把所有石头合并成一堆的最低成本
// 如果无法合并成一堆返回-1
// 测试链接 : https://leetcode.cn/problems/minimum-cost-to-merge-stones/

// 保留原 Java 类名
struct Code05_MinimumCostToMergeStones {

    // 时间复杂度O(n^3)
    // 优化策略来自于观察
    // l.....r最终会变成几份其实是注定的，根本就无法改变
    // 那么也就知道，满足(n - 1) % (k - 1) == 0的情况下，
    // 0....n-1最终一定是1份，也无法改变
    // 如果l.....r最终一定是1份
    // 那么要保证l.....m最终一定是1份，m+1...r最终一定是k-1份
    // 如果l.....r最终一定是p份（p>1）
    // 那么要保证l.....m最终一定是1份，那么m+1...r最终一定是p-1份
    // 怎么保证的？枚举行为中，m += k-1很重要！
    // m每次跳k-1！
    // 如果l.....r最终一定是1份
    // 就一定能保证l.....m最终一定是1份
    // 也一定能保证m+1...r最终一定是k-1份
    // 不要忘了，加上最后合并成1份的代价
    // 如果l.....r最终一定是p份
    // 就一定能保证l.....m最终一定是1份
    // 也一定能保证m+1...r最终一定是p-1份
    // 不用加上最后合并成1份的代价
    static int mergeStones(vector<int>& stones, int k) {
        int n = (int)stones.size();
        if (k == 1) {
            // 原 Java 在这里会对 (k - 1) 取模，k == 1 时直接除零异常。
            // 题目保证 k >= 2；这里给一个安全出口，k == 1 时本来就不需要任何合并。
            return 0;
        }
        if ((n - 1) % (k - 1) != 0) {
            return -1;
        }
        vector<int> presum(n + 1, 0);
        // 多补了一个0位置，l...r累加和 : presum[r+1] - presum[l]
        for (int i = 0, j = 1, sum = 0; i < n; i++, j++) {
            sum += stones[i];
            presum[j] = sum;
        }
        // dp[l][r] : l...r范围上的石头，合并到不能再合并（份数是确定的），最小代价是多少
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int l = n - 2, ans; l >= 0; l--) {
            for (int r = l + 1; r < n; r++) {
                ans = INT_MAX;
                for (int m = l; m < r; m += k - 1) {
                    ans = min(ans, dp[l][m] + dp[m + 1][r]);
                }
                if ((r - l) % (k - 1) == 0) {
                    // 最终一定能划分成一份，那么就再加合并代价
                    ans += presum[r + 1] - presum[l];
                }
                dp[l][r] = ans;
            }
        }
        return dp[0][n - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // 本地自测：n k，然后 n 堆石头
    int n, k;
    if (!(cin >> n >> k)) {
        return 0;
    }
    vector<int> stones(n);
    for (int i = 0; i < n; i++) {
        cin >> stones[i];
    }
    cout << Code05_MinimumCostToMergeStones::mergeStones(stones, k) << '\n';
    return 0;
}
#endif