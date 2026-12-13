// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code03_Permutations
// 题目：LeetCode 46. 全排列（没有重复项数字的全排列）
//   给一个不含重复数字的数组 nums，返回它的所有全排列，顺序任意。
// 题目链接：https://leetcode.cn/problems/permutations/
// 原文件  ：src/class038/Code03_Permutations.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Permutations.cpp -o Code03
// 提交 LeetCode 时把类名 Code03_Permutations 改成 Solution。
// ============================================================
// 没有重复项数字的全排列
// 测试链接 : https://leetcode.cn/problems/permutations/
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_Permutations {

    static vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        f(nums, 0, ans);
        return ans;
    }

    // nums[0, i) 是已经定下来的前缀，nums[i...] 是还没决定的后缀
    static void f(vector<int>& nums, int i, vector<vector<int>>& ans) {
        if (i == (int) nums.size()) {
            vector<int> cur;
            cur.reserve(nums.size());
            for (int num : nums) {
                cur.push_back(num);
            }
            ans.push_back(cur);
        } else {
            for (int j = i; j < (int) nums.size(); j++) {
                swap(nums, i, j);
                f(nums, i + 1, ans);
                swap(nums, i, j); // 特别重要，课上进行了详细的图解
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
    // 原 Java 的 main：固定 {1,2,3}，逐行打印每个排列
    int nums[] = {1, 2, 3};
    vector<int> arr(nums, nums + 3);
    vector<vector<int>> ans = Code03_Permutations::permute(arr);
    for (const vector<int>& list : ans) {
        for (int num : list) {
            cout << num << " ";
        }
        cout << '\n';
    }
    return 0;
}
#endif