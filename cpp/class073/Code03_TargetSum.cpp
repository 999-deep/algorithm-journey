// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code03_TargetSum
// 题目：目标和（LeetCode 494）
//   给非负整数数组 nums 和整数 target，给每个数前面添 '+' 或 '-'，
//   返回运算结果等于 target 的不同表达式的数目。
// 题目链接：https://leetcode.cn/problems/target-sum/
// 原文件  ：src/class073/Code03_TargetSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TargetSum.cpp -o Code03
// 说明    ：LeetCode 模式。提交时把类名 Code03_TargetSum 改成 Solution。
//           本文件保留四个版本：暴力递归 / 记忆化搜索 / 平移 DP / 01背包转化。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_TargetSum {

    // 普通尝试，暴力递归版
    static int findTargetSumWays1(vector<int>& nums, int target) {
        return f1(nums, target, 0, 0);
    }

    // nums[0...i-1]范围上，已经形成的累加和是sum
    // nums[i...]范围上，每个数字可以标记+或者-
    // 最终形成累加和为target的不同表达式数目
    static int f1(const vector<int>& nums, int target, int i, int sum) {
        if (i == (int)nums.size()) {
            return sum == target ? 1 : 0;
        }
        return f1(nums, target, i + 1, sum + nums[i]) + f1(nums, target, i + 1, sum - nums[i]);
    }

    // 普通尝试，记忆化搜索版
    static int findTargetSumWays2(vector<int>& nums, int target) {
        // i, sum -> value（返回值 ）
        unordered_map<long long, int> dp;
        return f2(nums, target, 0, 0, dp);
    }

    // 因为累加和可以为负数
    // 所以缓存动态规划表用哈希表
    static int f2(const vector<int>& nums, int target, int i, int j, unordered_map<long long, int>& dp) {
        if (i == (int)nums.size()) {
            return j == target ? 1 : 0;
        }
        // (i, j) 拼成一个 long long 做 key，j 允许为负
        long long key = ((long long)i << 32) | (long long)(unsigned int)j;
        auto it = dp.find(key);
        if (it != dp.end()) {
            return it->second;
        }
        int ans = f2(nums, target, i + 1, j + nums[i], dp) + f2(nums, target, i + 1, j - nums[i], dp);
        dp[key] = ans;
        return ans;
    }

    // 普通尝试
    // 严格位置依赖的动态规划
    // 平移技巧
    static int findTargetSumWays3(vector<int>& nums, int target) {
        int s = 0;
        for (int num : nums) {
            s += num;
        }
        if (target < -s || target > s) {
            return 0;
        }
        int n = (int)nums.size();
        // -s ~ +s -> 2 * s + 1
        int m = 2 * s + 1;
        // 原本的dp[i][j]含义:
        // nums[0...i-1]范围上，已经形成的累加和是sum
        // nums[i...]范围上，每个数字可以标记+或者-
        // 最终形成累加和为target的不同表达式数目
        // 因为sum可能为负数，为了下标不出现负数，
        // "原本的dp[i][j]"由dp表中的dp[i][j + s]来表示
        // 也就是平移操作！
        // 一切"原本的dp[i][j]"一律平移到dp表中的dp[i][j + s]
        vector<vector<int>> dp(n + 1, vector<int>(m, 0));
        // 原本的dp[n][target] = 1，平移！
        dp[n][target + s] = 1;
        for (int i = n - 1; i >= 0; i--) {
            for (int j = -s; j <= s; j++) {
                if (j + nums[i] + s < m) {
                    // 原本是 : dp[i][j] = dp[i + 1][j + nums[i]]
                    // 平移！
                    dp[i][j + s] = dp[i + 1][j + nums[i] + s];
                }
                if (j - nums[i] + s >= 0) {
                    // 原本是 : dp[i][j] += dp[i + 1][j - nums[i]]
                    // 平移！
                    dp[i][j + s] += dp[i + 1][j - nums[i] + s];
                }
            }
        }
        // 原本应该返回dp[0][0]
        // 平移！
        // 返回dp[0][0 + s]
        return dp[0][s];
    }

    // 新思路，转化为01背包问题
    // 思考1:
    // 虽然题目说nums是非负数组，但即使nums中有负数比如[3,-4,2]
    // 因为能在每个数前面用+或者-号
    // 所以[3,-4,2]其实和[3,4,2]会达成一样的结果
    // 所以即使nums中有负数，也可以把负数直接变成正数，也不会影响结果
    // 思考2:
    // 如果nums都是非负数，并且所有数的累加和是sum
    // 那么如果target>sum，很明显没有任何方法可以达到target，可以直接返回0
    // 思考3:
    // nums内部的数组，不管怎么+和-，最终的结果都一定不会改变奇偶性
    // 所以，如果所有数的累加和是sum，并且与target的奇偶性不一样
    // 那么没有任何方法可以达到target，可以直接返回0
    // 思考4(最重要):
    // 比如说给定一个数组, nums = [1, 2, 3, 4, 5] 并且 target = 3
    // 其中一个方案是 : +1 -2 +3 -4 +5 = 3
    // 该方案中取了正的集合为A = {1，3，5}
    // 该方案中取了负的集合为B = {2，4}
    // 所以任何一种方案，都一定有 sum(A) - sum(B) = target
    // 现在我们来处理一下这个等式，把左右两边都加上sum(A) + sum(B)，那么就会变成如下：
    // sum(A) - sum(B) + sum(A) + sum(B) = target + sum(A) + sum(B)
    // 2 * sum(A) = target + 数组所有数的累加和
    // sum(A) = (target + 数组所有数的累加和) / 2
    // 也就是说，任何一个集合，只要累加和是(target + 数组所有数的累加和) / 2
    // 那么就一定对应一种target的方式
    // 比如非负数组nums，target = 1, nums所有数累加和是11
    // 求有多少方法组成1，其实就是求，有多少种子集累加和达到6的方法，(1+11)/2=6
    // 因为，子集累加和6 - 另一半的子集累加和5 = 1(target)
    // 所以有多少个累加和为6的不同集合，就代表有多少个target==1的表达式数量
    // 至此已经转化为01背包问题了
    static int findTargetSumWays4(vector<int>& nums, int target) {
        int sum = 0;
        for (int n : nums) {
            sum += n;
        }
        if (sum < target || ((target & 1) ^ (sum & 1)) == 1) {
            return 0;
        }
        return subsets(nums, (target + sum) >> 1);
    }

    // 求非负数组nums有多少个子序列累加和是t
    // 01背包问题(子集累加和严格是t) + 空间压缩
    // dp[i][j] = dp[i-1][j] + dp[i-1][j-nums[i]]
    static int subsets(const vector<int>& nums, int t) {
        if (t < 0) {
            return 0;
        }
        vector<int> dp(t + 1, 0);
        dp[0] = 1;
        for (int num : nums) { // i省略了
            for (int j = t; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        return dp[t];
    }
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main。
// 这里补一个最小自测入口（不计入题目逻辑），方便本地单独编译验证。
int main() {
    vector<int> a = {1, 1, 1, 1, 1};
    cout << Code03_TargetSum::findTargetSumWays1(a, 3) << '\n';
    cout << Code03_TargetSum::findTargetSumWays2(a, 3) << '\n';
    cout << Code03_TargetSum::findTargetSumWays3(a, 3) << '\n';
    cout << Code03_TargetSum::findTargetSumWays4(a, 3) << '\n';
    return 0;
}
#endif