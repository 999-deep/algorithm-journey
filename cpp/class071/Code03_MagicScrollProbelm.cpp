// ============================================================
// 第 071 集【必备】子数组最大累加和问题与扩展-下  ·  Code03_MagicScrollProbelm
// 题目：魔法卷轴
//   给定一个数组 nums，其中可能有正、负、0。每个魔法卷轴可以把 nums 中
//   连续的一段全变成 0。一共只有 2 个魔法卷轴，用不用、用几个随意，
//   返回数组尽可能大的累加和。
// 题目链接：对数器验证（无外链）
// 原文件  ：src/class071/Code03_MagicScrollProbelm.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MagicScrollProbelm.cpp -o Code03
// 说明    ：类名保留原样（原 java 就把 Problem 拼成了 Probelm）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MagicScrollProbelm {

    // 暴力方法
    // 为了测试
    static int maxSum1(const vector<int>& nums) {
        int p1 = 0;
        for (int num : nums) {
            p1 += num;
        }
        int n = (int)nums.size();
        int p2 = mustOneScroll(nums, 0, n - 1);
        int p3 = INT_MIN;
        for (int i = 1; i < n; i++) {
            p3 = max(p3, mustOneScroll(nums, 0, i - 1) + mustOneScroll(nums, i, n - 1));
        }
        return max(p1, max(p2, p3));
    }

    // 暴力方法
    // 为了测试
    // nums[l...r]范围上一定要用一次卷轴情况下的最大累加和
    static int mustOneScroll(const vector<int>& nums, int l, int r) {
        int ans = INT_MIN;
        // l...r范围上包含a...b范围
        // 如果a...b范围上的数字都变成0
        // 返回剩下数字的累加和
        // 所以枚举所有可能的a...b范围
        // 相当暴力，但是正确
        for (int a = l; a <= r; a++) {
            for (int b = a; b <= r; b++) {
                // l...a...b...r
                int curAns = 0;
                for (int i = l; i < a; i++) {
                    curAns += nums[i];
                }
                for (int i = b + 1; i <= r; i++) {
                    curAns += nums[i];
                }
                ans = max(ans, curAns);
            }
        }
        return ans;
    }

    // 正式方法
    // 时间复杂度O(n)
    static int maxSum2(const vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) {
            return 0;
        }
        // 情况1 : 完全不使用卷轴
        int p1 = 0;
        for (int num : nums) {
            p1 += num;
        }
        // prefix[i] : 0~i范围上一定要用1次卷轴的情况下，0~i范围上整体最大累加和多少
        vector<int> prefix(n, 0);
        // 每一步的前缀和
        int sum = nums[0];
        // maxPresum : 之前所有前缀和的最大值
        int maxPresum = max(0, nums[0]);
        for (int i = 1; i < n; i++) {
            prefix[i] = max(prefix[i - 1] + nums[i], maxPresum);
            sum += nums[i];
            maxPresum = max(maxPresum, sum);
        }
        // 情况二 : 必须用1次卷轴
        int p2 = prefix[n - 1];
        // suffix[i] : i~n-1范围上一定要用1次卷轴的情况下，i~n-1范围上整体最大累加和多少
        vector<int> suffix(n, 0);
        sum = nums[n - 1];
        maxPresum = max(0, sum);
        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = max(nums[i] + suffix[i + 1], maxPresum);
            sum += nums[i];
            maxPresum = max(maxPresum, sum);
        }
        // 情况二 : 必须用2次卷轴
        int p3 = INT_MIN;
        for (int i = 1; i < n; i++) {
            // 枚举所有的划分点i
            // 0~i-1 左
            // i~n-1 右
            p3 = max(p3, prefix[i - 1] + suffix[i]);
        }
        return max(p1, max(p2, p3));
    }

    // 为了测试
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)(rand() % (v * 2 + 1)) - v;
        }
        return ans;
    }

    // 为了测试
    static int mainTest() {
        int n = 50;
        int v = 100;
        int testTime = 10000;
        int fail = 0;
        cout << "测试开始" << endl;
        for (int i = 0; i < testTime; i++) {
            int len = (int)(rand() % n);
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
    return Code03_MagicScrollProbelm::mainTest();
}
#endif