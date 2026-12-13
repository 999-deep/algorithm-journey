// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code04_PermutationWithoutRepetition
// 题目：LeetCode 47. 全排列 II（有重复项数组的去重全排列）
//   给可能含重复数字的数组 nums，返回所有不重复的全排列。
// 题目链接：https://leetcode.cn/problems/permutations-ii/
// 原文件  ：src/class038/Code04_PermutationWithoutRepetition.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PermutationWithoutRepetition.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
// 有重复项数组的去重全排列
// 测试链接 : https://leetcode.cn/problems/permutations-ii/
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_PermutationWithoutRepetition {

    static vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> ans;
        f(nums, 0, ans);
        return ans;
    }

    static void f(vector<int>& nums, int i, vector<vector<int>>& ans) {
        if (i == (int) nums.size()) {
            vector<int> cur;
            cur.reserve(nums.size());
            for (int num : nums) {
                cur.push_back(num);
            }
            ans.push_back(cur);
        } else {
            unordered_set<int> set;
            for (int j = i; j < (int) nums.size(); j++) {
                // nums[j]没有来到过i位置，才会去尝试
                if (!set.count(nums[j])) {
                    set.insert(nums[j]);
                    swap(nums, i, j);
                    f(nums, i + 1, ans);
                    swap(nums, i, j);
                }
            }
        }
    }

    static void swap(vector<int>& nums, int i, int j) {
        int tmp = nums[i];
        nums[i] = nums[j];
        nums[j] = tmp;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 没有 main（LeetCode 接口题），这里给一个本地调试入口：
    // 输入 n 和 n 个数，输出不重复全排列的个数，再逐行输出每个排列。
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    vector<vector<int>> ans = Code04_PermutationWithoutRepetition::permuteUnique(nums);
    cout << ans.size() << '\n';
    for (const vector<int>& cur : ans) {
        for (size_t j = 0; j < cur.size(); j++) {
            cout << cur[j] << (j + 1 == cur.size() ? '\n' : ' ');
        }
        if (cur.empty()) {
            cout << '\n';
        }
    }
    return 0;
}
#endif