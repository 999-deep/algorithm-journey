// ============================================================
// 第 063 集【必备】双向广搜  ·  Code03_ClosestSubsequenceSum
// 题目：最接近目标值的子序列和
//   给你一个整数数组 nums 和一个目标值 goal
//   你需要从 nums 中选出一个子序列，使子序列元素总和最接近 goal
//   也就是说，如果子序列元素和为 sum ，你需要 最小化绝对差 abs(sum - goal)
//   返回 abs(sum - goal) 可能的 最小值
//   注意，数组的子序列是通过移除原始数组中的某些元素（可能全部或无）而形成的数组。
//   数据量描述:
//   1 <= nums.length <= 40
//   -10^7 <= nums[i] <= 10^7
//   -10^9 <= goal <= 10^9
// 题目链接：https://leetcode.cn/problems/closest-subsequence-sum/
// 原文件  ：src/class063/Code03_ClosestSubsequenceSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ClosestSubsequenceSum.cpp -o Code03
// 提交 LeetCode 时把结构体名 Code03_ClosestSubsequenceSum 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_ClosestSubsequenceSum {

    static const int MAXN = 1 << 20;

    inline static int lsum[MAXN];

    inline static int rsum[MAXN];

    inline static int fill;

    // 原 java 会原地排序 nums。这里按值传参，避免改掉调用方的数组，逻辑完全一致。
    static int minAbsDifference(vector<int> nums, int goal) {
        int n = (int)nums.size();
        long long min = 0;
        long long max = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] >= 0) {
                max += nums[i];
            } else {
                min += nums[i];
            }
        }
        if (max < goal) {
            return (int)llabs(max - goal);
        }
        if (min > goal) {
            return (int)llabs(min - goal);
        }
        // 原始数组排序，为了后面递归的时候，还能剪枝
        // 常数优化
        sort(nums.begin(), nums.end());
        fill = 0;
        collect(nums, 0, n >> 1, 0, lsum);
        int lsize = fill;
        fill = 0;
        collect(nums, n >> 1, n, 0, rsum);
        int rsize = fill;
        sort(lsum, lsum + lsize);
        sort(rsum, rsum + rsize);
        int ans = (int)llabs((long long)goal);
        for (int i = 0, j = rsize - 1; i < lsize; i++) {
            while (j > 0 && llabs((long long)goal - lsum[i] - rsum[j - 1]) <=
                                    llabs((long long)goal - lsum[i] - rsum[j])) {
                j--;
            }
            ans = std::min(ans, (int)llabs((long long)goal - lsum[i] - rsum[j]));
        }
        return ans;
    }

    static void collect(const vector<int>& nums, int i, int e, int s, int* sum) {
        if (i == e) {
            sum[fill++] = s;
        } else {
            // nums[i.....]这一组，相同的数字有几个
            int j = i + 1;
            while (j < e && nums[j] == nums[i]) {
                j++;
            }
            // nums[ 1 1 1 1 1 2....
            //       i         j
            for (int k = 0; k <= j - i; k++) {
                // k = 0个
                // k = 1个
                // k = 2个
                collect(nums, j, e, s + k * nums[i], sum);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code03 是 LeetCode 模式，没有原 main；
    // 这里给一个便于本地手测的输入格式：
    //   n goal / 然后 n 个整数
    // 输出最小绝对差。
    int n, goal;
    if (!(cin >> n >> goal)) {
        return 0;
    }
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << Code03_ClosestSubsequenceSum::minAbsDifference(nums, goal) << "\n";
    return 0;
}
#endif