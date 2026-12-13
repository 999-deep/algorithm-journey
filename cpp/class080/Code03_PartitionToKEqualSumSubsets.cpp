// ============================================================
// 第 080 集【必备】状压dp-上  ·  Code03_PartitionToKEqualSumSubsets
// 题目：划分为k个相等的子集（Partition to K Equal Sum Subsets）
//   判断能否把数组分成 k 个和相等的子集。给了状压 dp 与纯暴力剪枝两版。
// 题目链接：https://leetcode.cn/problems/partition-to-k-equal-sum-subsets/
// 原文件  ：src/class080/Code03_PartitionToKEqualSumSubsets.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PartitionToKEqualSumSubsets.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution；
//           类里有两版实现（canPartitionKSubsets1 状压dp、canPartitionKSubsets2 暴力剪枝），都要保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 划分为k个相等的子集
// 给定一个整数数组  nums 和一个正整数 k，
// 找出是否有可能把这个数组分成 k 个非空子集，其总和都相等。
// 测试链接 : https://leetcode.cn/problems/partition-to-k-equal-sum-subsets/

// 保留原 Java 类名
struct Code03_PartitionToKEqualSumSubsets {

    // 状压dp的解法
    // 这是最正式的解
    static bool canPartitionKSubsets1(vector<int>& nums, int k) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        if (sum % k != 0) {
            return false;
        }
        int n = (int)nums.size();
        vector<int> dp(1 << n, 0);
        return f1(nums, sum / k, (1 << n) - 1, 0, k, dp);
    }

    // 就是题目2的递归函数
    static bool f1(vector<int>& nums, int limit, int status, int cur, int rest, vector<int>& dp) {
        if (rest == 0) {
            return status == 0;
        }
        if (dp[status] != 0) {
            return dp[status] == 1;
        }
        bool ans = false;
        for (int i = 0; i < (int)nums.size(); i++) {
            if ((status & (1 << i)) != 0 && cur + nums[i] <= limit) {
                if (cur + nums[i] == limit) {
                    ans = f1(nums, limit, status ^ (1 << i), 0, rest - 1, dp);
                } else {
                    ans = f1(nums, limit, status ^ (1 << i), cur + nums[i], rest, dp);
                }
                if (ans) {
                    break;
                }
            }
        }
        dp[status] = ans ? 1 : -1;
        return ans;
    }

    // 纯暴力的递归（不做任何动态规划），利用良好的剪枝策略，可以做到非常好的效率
    // 但这并不是正式的解，如果数据设计的很苛刻，是通过不了的
    static bool canPartitionKSubsets2(vector<int>& nums, int k) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        if (sum % k != 0) {
            return false;
        }
        int n = (int)nums.size();
        sort(nums.begin(), nums.end());
        vector<int> group(k, 0);
        return f2(group, sum / k, nums, n - 1);
    }

    // group里面是各个集合已经有的累加和
    // 随着递归的展开，group里的累加和会变化
    // 所以这是一个带路径的递归，而且路径信息比较复杂(group数组)
    // 无法改成动态规划，但是利用剪枝策略可以通过
    // group[0....index]这些数字，填入每个集合，一定要都使用
    // 每个集合的累加和一定都要是target，返回能不能做到
    static bool f2(vector<int>& group, int target, vector<int>& nums, int index) {
        if (index < 0) {
            return true;
        }
        int num = nums[index];
        int len = (int)group.size();
        for (int i = 0; i < len; i++) {
            if (group[i] + num <= target) {
                // 当前数字num放进i号集合
                group[i] += num;
                if (f2(group, target, nums, index - 1)) {
                    return true;
                }
                // 递归完成后将路径还原
                group[i] -= num;
                while (i + 1 < (int)group.size() && group[i] == group[i + 1]) {
                    i++;
                }
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 第一行 n k，第二行 n 个数，输出两版结果
    int n, k;
    if (scanf("%d %d", &n, &k) == 2) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &nums[i]);
        }
        printf("%s %s\n",
               Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(nums, k) ? "true" : "false",
               Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets2(nums, k) ? "true" : "false");
    }
    return 0;
}
#endif