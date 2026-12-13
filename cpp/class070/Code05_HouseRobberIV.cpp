// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  Code05_HouseRobberIV
// 题目：打家劫舍 IV（LeetCode 2560）
//   一排房屋 nums[i] 的钱数，不能偷相邻房屋，需要至少偷 k 间，
//   能力 = 单间偷到的最大金额，求最小能力值。
// 题目链接：https://leetcode.cn/problems/house-robber-iv/
// 原文件  ：src/class070/Code05_HouseRobberIV.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_HouseRobberIV.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 打家劫舍 IV
// 沿街有一排连续的房屋。每间房屋内都藏有一定的现金
// 现在有一位小偷计划从这些房屋中窃取现金
// 由于相邻的房屋装有相互连通的防盗系统，所以小偷不会窃取相邻的房屋
// 小偷的 窃取能力 定义为他在窃取过程中能从单间房屋中窃取的 最大金额
// 给你一个整数数组 nums 表示每间房屋存放的现金金额
// 第i间房屋中放有nums[i]的钱数
// 另给你一个整数k，表示小偷需要窃取至少 k 间房屋
// 返回小偷需要的最小窃取能力值
// 测试链接 : https://leetcode.cn/problems/house-robber-iv/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code05_HouseRobberIV {

    static int minCapability(vector<int>& nums, int k) {
        int n = nums.size(), l = nums[0], r = nums[0];
        for (int i = 1; i < n; i++) {
            l = min(l, nums[i]);
            r = max(r, nums[i]);
        }
        // l....r
        // 二分写法沿用原版 (l + r) / 2；本题数据范围下不会溢出，
        // 若数据范围放大到 int 上限附近，应改成 l + (r - l) / 2
        int m, ans = 0;
        while (l <= r) {
            m = (l + r) / 2;
            if (mostRob1(nums, n, m) >= k) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // 盗贼能力为ability时
    // 返回盗贼最多能窃取多少间房屋
    // 注意限制 : 不能窃取相邻房屋
    static int mostRob1(vector<int>& nums, int n, int ability) {
        if (n == 1) {
            return nums[0] <= ability ? 1 : 0;
        }
        if (n == 2) {
            return (nums[0] <= ability || nums[1] <= ability) ? 1 : 0;
        }
        vector<int> dp(n);
        dp[0] = nums[0] <= ability ? 1 : 0;
        dp[1] = (nums[0] <= ability || nums[1] <= ability) ? 1 : 0;
        for (int i = 2; i < n; i++) {
            dp[i] = max(dp[i - 1], (nums[i] <= ability ? 1 : 0) + dp[i - 2]);
        }
        return dp[n - 1];
    }

    // 继续空间压缩优化
    static int mostRob2(vector<int>& nums, int n, int ability) {
        if (n == 1) {
            return nums[0] <= ability ? 1 : 0;
        }
        if (n == 2) {
            return (nums[0] <= ability || nums[1] <= ability) ? 1 : 0;
        }
        int prepre = nums[0] <= ability ? 1 : 0;
        int pre = (nums[0] <= ability || nums[1] <= ability) ? 1 : 0;
        for (int i = 2, cur; i < n; i++) {
            cur = max(pre, (nums[i] <= ability ? 1 : 0) + prepre);
            prepre = pre;
            pre = cur;
        }
        return pre;
    }

    // 继续贪心优化
    // 能偷就偷，偷完跳过下一间；贪心得到的间数就是最大间数
    static int mostRob3(vector<int>& nums, int n, int ability) {
        int ans = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] <= ability) {
                ans++;
                i++;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
// 本地自测：n k，然后 n 个数
int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << Code05_HouseRobberIV::minCapability(nums, k) << '\n';
    return 0;
}
#endif