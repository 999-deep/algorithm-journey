// ============================================================
// 第 071 集【必备】子数组最大累加和问题与扩展-下  ·  Code02_MaxSumDividedBy7
// 题目：子序列累加和必须被7整除的最大累加和
//   给定一个非负数组 nums，可以任意选择数字组成子序列，
//   但子序列的累加和必须被 7 整除，返回最大累加和。
// 题目链接：对数器验证（无外链）
// 原文件  ：src/class071/Code02_MaxSumDividedBy7.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaxSumDividedBy7.cpp -o Code02
// 说明    ：本题不是 LeetCode 题，maxSum1 是暴力、maxSum2 是 O(n) 正式方法，
//           main 是原作者的随机对数器（原样保留）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MaxSumDividedBy7 {

    // 暴力方法
    // 为了验证
    static int maxSum1(const vector<int>& nums) {
        // nums形成的所有子序列的累加和都求出来
        // 其中%7==0的那些累加和中，返回最大的
        // 就是如下f函数的功能
        return f(nums, 0, 0);
    }

    static int f(const vector<int>& nums, int i, int s) {
        if (i == (int)nums.size()) {
            return s % 7 == 0 ? s : 0;
        }
        return max(f(nums, i + 1, s), f(nums, i + 1, s + nums[i]));
    }

    // 正式方法
    // 时间复杂度O(n)
    static int maxSum2(const vector<int>& nums) {
        int n = (int)nums.size();
        // dp[i][j] : nums[0...i-1]
        // nums前i个数形成的子序列一定要做到，子序列累加和%7 == j
        // 这样的子序列最大累加和是多少
        // 注意 : dp[i][j] == -1代表不存在这样的子序列
        vector<vector<int>> dp(n + 1, vector<int>(7, 0));
        dp[0][0] = 0;
        for (int j = 1; j < 7; j++) {
            dp[0][j] = -1;
        }
        for (int i = 1, x, cur, need; i <= n; i++) {
            x = nums[i - 1];
            cur = nums[i - 1] % 7;
            for (int j = 0; j < 7; j++) {
                dp[i][j] = dp[i - 1][j];
                // 这里求need是核心
                need = cur <= j ? (j - cur) : (j - cur + 7);
                // 或者如下这种写法也对
                // need = (7 + j - cur) % 7;
                if (dp[i - 1][need] != -1) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][need] + x);
                }
            }
        }
        return dp[n][0];
    }

    // 为了测试
    // 生成随机数组
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)(rand() % v);
        }
        return ans;
    }

    // 为了测试
    // 对数器
    static int mainTest() {
        int n = 15;
        int v = 30;
        int testTime = 20000;
        int fail = 0;
        cout << "测试开始" << endl;
        for (int i = 0; i < testTime; i++) {
            int len = (int)(rand() % n) + 1;
            vector<int> nums = randomArray(len, v);
            int ans1 = maxSum1(nums);
            int ans2 = maxSum2(nums);
            if (ans1 != ans2) {
                cout << "出错了!" << endl;
                fail++;
            }
        }
        cout << "测试结束" << endl;
        return fail;
    }

};

#ifndef NO_MAIN
int main() {
    srand((unsigned)time(nullptr));
    return Code02_MaxSumDividedBy7::mainTest();
}
#endif