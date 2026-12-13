// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code02_Combinations
// 题目：LeetCode 90. 子集 II（含重复元素的数组，返回不重复的组合）
//   给整数数组 nums（可能有重复元素），返回它所有可能的组合，
//   答案不能包含重复的组合，组合内部不看顺序。
// 题目链接：https://leetcode.cn/problems/subsets-ii/
// 原文件  ：src/class038/Code02_Combinations.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Combinations.cpp -o Code02
// 提交 LeetCode 时把类名 Code02_Combinations 改成 Solution。
// ============================================================
// 给你一个整数数组 nums ，其中可能包含重复元素，请你返回该数组所有可能的组合
// 答案 不能 包含重复的组合。返回的答案中，组合可以按 任意顺序 排列
// 注意其实要求返回的不是子集，因为子集一定是不包含相同元素的，要返回的其实是不重复的组合
// 比如输入：nums = [1,2,2]
// 输出：[[],[1],[1,2],[1,2,2],[2],[2,2]]
// 测试链接 : https://leetcode.cn/problems/subsets-ii/
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_Combinations {

    static vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        vector<vector<int>> ans;
        sort(nums.begin(), nums.end());
        vector<int> path(nums.size() + 1);
        f(nums, 0, path, 0, ans);
        return ans;
    }

    static void f(const vector<int>& nums, int i, vector<int>& path, int size,
                  vector<vector<int>>& ans) {
        if (i == (int) nums.size()) {
            ans.push_back(vector<int>(path.begin(), path.begin() + size));
        } else {
            // 下一组的第一个数的位置
            int j = i + 1;
            while (j < (int) nums.size() && nums[i] == nums[j]) {
                j++;
            }
            // 当前数x，要0个
            f(nums, j, path, size, ans);
            // 当前数x，要1个、要2个、要3个...都尝试
            for (; i < j; i++) {
                path[size++] = nums[i];
                f(nums, j, path, size, ans);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 没有 main（LeetCode 接口题），这里给一个本地调试入口：
    // 输入 n 和 n 个数，输出组合个数，再逐行输出每个组合。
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
    vector<vector<int>> ans = Code02_Combinations::subsetsWithDup(nums);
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