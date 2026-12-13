// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  Code05_DivideArrayIncreasingSequences
// 题目：将数组分成几个递增序列
//   给定有序正整数数组 nums 和 K，判断能否分成若干个长度至少 K 的不相交递增子序列。
// 题目链接：https://leetcode.cn/problems/divide-array-into-increasing-sequences/
// 原文件  ：src/class092/Code05_DivideArrayIncreasingSequences.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DivideArrayIncreasingSequences.cpp -o Code05
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_DivideArrayIncreasingSequences {

    static bool canDivideIntoSubsequences(vector<int>& nums, int k) {
        int cnt = 1;
        // maxCnt : 最大词频
        int maxCnt = 1;
        // 在有序数组中，求某个数的最大词频
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i - 1] != nums[i]) {
                maxCnt = max(maxCnt, cnt);
                cnt = 1;
            } else {
                cnt++;
            }
        }
        maxCnt = max(maxCnt, cnt);
        // 向下取整如果满足 >= k
        // 那么所有的递增子序列长度一定 >= k
        return (int)nums.size() / maxCnt >= k;
    }
};

#ifndef NO_MAIN
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << (Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(nums, k) ? "true" : "false") << "\n";
    return 0;
}
#endif