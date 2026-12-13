// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code06_TopKMinimumSubsequenceSum
// 题目：非负数组前 k 个最小的子序列累加和
//   nums 含 n 个非负数，返回所有子序列中累加和最小的前 k 个（含空集）。
//   1 <= n <= 10^5，1 <= nums[i] <= 10^6，1 <= k <= 10^5。
//   注意这个数据量，用 01 背包的解法是不行的，时间复杂度太高了。
// 题目链接：（课上题目，无外链）对数器验证
// 原文件  ：src/class073/Code06_TopKMinimumSubsequenceSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_TopKMinimumSubsequenceSum.cpp -o Code06
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_TopKMinimumSubsequenceSum {

    // 暴力方法
    // 为了验证
    static vector<int> topKSum1(vector<int>& nums, int k) {
        vector<int> allSubsequences;
        f1(nums, 0, 0, allSubsequences);
        sort(allSubsequences.begin(), allSubsequences.end());
        vector<int> ans(k);
        for (int i = 0; i < k; i++) {
            ans[i] = allSubsequences[i];
        }
        return ans;
    }

    // 暴力方法
    // 得到所有子序列的和
    static void f1(const vector<int>& nums, int index, int sum, vector<int>& ans) {
        if (index == (int)nums.size()) {
            ans.push_back(sum);
        } else {
            f1(nums, index + 1, sum, ans);
            f1(nums, index + 1, sum + nums[index], ans);
        }
    }

    // 01背包来实现
    // 这种方法此时不是最优解
    // 因为n很大，数值也很大，那么可能的累加和就更大
    // 时间复杂度太差
    static vector<int> topKSum2(vector<int>& nums, int k) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        // dp[i][j]
        // 1) dp[i-1][j]
        // 2) dp[i-1][j-nums[i]
        vector<int> dp(sum + 1, 0);
        dp[0] = 1;
        for (int num : nums) {
            for (int j = sum; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        vector<int> ans(k, 0);
        int index = 0;
        for (int j = 0; j <= sum && index < k; j++) {
            for (int i = 0; i < dp[j] && index < k; i++) {
                ans[index++] = j;
            }
        }
        return ans;
    }

    // 正式方法
    // 用堆来做是最优解，时间复杂度O(n * log n) + O(k * log k)
    // 注：原 Java 用 int 存累加和，n 到 10^5、nums[i] 到 10^6 时和会超过 int，
    //     这里改成 long long（答案与堆里的键都用 long long），算法逻辑不变。
    static vector<long long> topKSum3(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        // (子序列的最右下标，子序列的累加和)
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> heap;
        heap.push({(long long)nums[0], 0});
        vector<long long> ans(k, 0);
        for (int i = 1; i < k; i++) {
            pair<long long, int> cur = heap.top();
            heap.pop();
            int right = cur.second;
            long long sum = cur.first;
            ans[i] = sum;
            if (right + 1 < (int)nums.size()) {
                heap.push({sum - nums[right] + nums[right + 1], right + 1});
                heap.push({sum + nums[right + 1], right + 1});
            }
        }
        return ans;
    }

    // 为了测试
    static vector<int> randomArray(int len, int value) {
        vector<int> ans(len);
        for (int i = 0; i < len; i++) {
            ans[i] = (int)(rand() % value);
        }
        return ans;
    }

    // 为了测试
    static bool equals(const vector<int>& ans1, const vector<int>& ans2) {
        if (ans1.size() != ans2.size()) {
            return false;
        }
        for (size_t i = 0; i < ans1.size(); i++) {
            if (ans1[i] != ans2[i]) {
                return false;
            }
        }
        return true;
    }

    // 为了测试（topKSum3 返回 long long 版本）
    static bool equals(const vector<int>& ans1, const vector<long long>& ans2) {
        if (ans1.size() != ans2.size()) {
            return false;
        }
        for (size_t i = 0; i < ans1.size(); i++) {
            if ((long long)ans1[i] != ans2[i]) {
                return false;
            }
        }
        return true;
    }
};

#ifndef NO_MAIN
// 为了测试
// 对数器（原 Java 的 main）
int main() {
    int n = 15;
    int v = 40;
    int testTime = 5000;
    srand(2026);
    cout << "测试开始" << '\n';
    for (int i = 0; i < testTime; i++) {
        int len = (int)(rand() % n) + 1;
        vector<int> nums = Code06_TopKMinimumSubsequenceSum::randomArray(len, v);
        int k = (int)(rand() % ((1 << len) - 1)) + 1;
        vector<int> ans1 = Code06_TopKMinimumSubsequenceSum::topKSum1(nums, k);
        vector<int> ans2 = Code06_TopKMinimumSubsequenceSum::topKSum2(nums, k);
        vector<long long> ans3 = Code06_TopKMinimumSubsequenceSum::topKSum3(nums, k);
        if (!Code06_TopKMinimumSubsequenceSum::equals(ans1, ans2) ||
            !Code06_TopKMinimumSubsequenceSum::equals(ans1, ans3)) {
            cout << "出错了！" << '\n';
        }
    }
    cout << "测试结束" << '\n';
    return 0;
}
#endif