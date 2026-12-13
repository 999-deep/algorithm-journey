// ============================================================
// 第 076 集【必备】区间dp-上  ·  Code02_PredictTheWinner
// 题目：预测赢家（LeetCode 486）
//   两人轮流从数组两端取数，都取最优点，判断先手得分是否 >= 后手（平局算先手赢）。
// 题目链接：https://leetcode.cn/problems/predict-the-winner/
// 原文件  ：src/class076/Code02_PredictTheWinner.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PredictTheWinner.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           三版：暴力递归 -> 记忆化搜索 -> 严格位置依赖
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 预测赢家
// 给你一个整数数组 nums 。玩家 1 和玩家 2 基于这个数组设计了一个游戏
// 玩家 1 和玩家 2 轮流进行自己的回合，玩家 1 先手
// 开始时，两个玩家的初始分值都是 0
// 每一回合，玩家从数组的任意一端取一个数字
// 取到的数字将会从数组中移除，数组长度减1
// 玩家选中的数字将会加到他的得分上
// 当数组中没有剩余数字可取时游戏结束
// 如果玩家 1 能成为赢家，返回 true
// 如果两个玩家得分相等，同样认为玩家 1 是游戏的赢家，也返回 true
// 你可以假设每个玩家的玩法都会使他的分数最大化
// 测试链接 : https://leetcode.cn/problems/predict-the-winner/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_PredictTheWinner {

    // 暴力尝试
    static bool predictTheWinner1(vector<int>& nums) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        int n = (int)nums.size();
        int first = f1(nums, 0, n - 1);
        int second = sum - first;
        return first >= second;
    }

    // nums[l...r]范围上的数字进行游戏，轮到玩家1
    // 返回玩家1最终能获得多少分数，玩家1和玩家2都绝顶聪明
    static int f1(vector<int>& nums, int l, int r) {
        if (l == r) {
            return nums[l];
        }
        if (l == r - 1) {
            return max(nums[l], nums[r]);
        }
        // l....r 不只两个数
        // 可能性1 ：玩家1拿走nums[l] l+1...r
        int p1 = nums[l] + min(f1(nums, l + 2, r), f1(nums, l + 1, r - 1));
        // 可能性2 ：玩家1拿走nums[r] l...r-1
        int p2 = nums[r] + min(f1(nums, l + 1, r - 1), f1(nums, l, r - 2));
        return max(p1, p2);
    }

    // 记忆化搜索
    static bool predictTheWinner2(vector<int>& nums) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        int n = (int)nums.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        int first = f2(nums, 0, n - 1, dp);
        int second = sum - first;
        return first >= second;
    }

    static int f2(vector<int>& nums, int l, int r, vector<vector<int>>& dp) {
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        int ans;
        if (l == r) {
            ans = nums[l];
        } else if (l == r - 1) {
            ans = max(nums[l], nums[r]);
        } else {
            int p1 = nums[l] + min(f2(nums, l + 2, r, dp), f2(nums, l + 1, r - 1, dp));
            int p2 = nums[r] + min(f2(nums, l + 1, r - 1, dp), f2(nums, l, r - 2, dp));
            ans = max(p1, p2);
        }
        dp[l][r] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static bool predictTheWinner3(vector<int>& nums) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        int n = (int)nums.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = 0; i < n - 1; i++) {
            dp[i][i] = nums[i];
            dp[i][i + 1] = max(nums[i], nums[i + 1]);
        }
        dp[n - 1][n - 1] = nums[n - 1];
        for (int l = n - 3; l >= 0; l--) {
            for (int r = l + 2; r < n; r++) {
                dp[l][r] = max(
                        nums[l] + min(dp[l + 2][r], dp[l + 1][r - 1]),
                        nums[r] + min(dp[l + 1][r - 1], dp[l][r - 2]));
            }
        }
        int first = dp[0][n - 1];
        int second = sum - first;
        return first >= second;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：n，随后 n 个整数
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << (Code02_PredictTheWinner::predictTheWinner3(nums) ? "true" : "false") << "\n";
    return 0;
}
#endif