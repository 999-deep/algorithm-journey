// ============================================================
// 第 116 集【扩展】摩尔投票大加强，线段树里捉海王  ·  Code05_MoreThanNK
// 题目：出现次数大于 n/k 的数
//   给定大小为 n 的数组 nums 和一个较小的正数 k，水王数是出现次数
//   大于 n/k 的数，返回所有水王数（没有则返回空列表）。
// 题目链接：https://leetcode.cn/problems/majority-element-ii/
// 原文件  ：src/class116/Code05_MoreThanNK.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MoreThanNK.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct Code05_MoreThanNK 改名成 Solution
//           LeetCode 229 只要求 > n/3，所以 majorityElement 固定传 k=3；
//           majority(nums, k) 是本题的通用版（k 个候选的摩尔投票）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MoreThanNK {

    static vector<int> majorityElement(vector<int>& nums) {
        return majority(nums, 3);
    }

    static vector<int> majority(vector<int>& nums, int k) {
        // 原 java: int[][] cands = new int[--k][2];
        // 先把 k 减到 k-1，再用它开表：最多 k-1 个不同的数能超过 n/k
        --k;
        vector<array<int, 2>> cands(k, {0, 0});
        for (int num : nums) {
            update(cands, k, num);
        }
        vector<int> ans;
        collect(cands, k, nums, (int)nums.size(), ans);
        return ans;
    }

    static void update(vector<array<int, 2>>& cands, int k, int num) {
        for (int i = 0; i < k; i++) {
            if (cands[i][0] == num && cands[i][1] > 0) {
                cands[i][1]++;
                return;
            }
        }
        for (int i = 0; i < k; i++) {
            if (cands[i][1] == 0) {
                cands[i][0] = num;
                cands[i][1] = 1;
                return;
            }
        }
        for (int i = 0; i < k; i++) {
            if (cands[i][1] > 0) {
                cands[i][1]--;
            }
        }
    }

    static void collect(vector<array<int, 2>>& cands, int k, vector<int>& nums, int n, vector<int>& ans) {
        for (int i = 0, cur, real; i < k; i++) {
            if (cands[i][1] > 0) {
                cur = cands[i][0];
                real = 0;
                for (int num : nums) {
                    if (cur == num) {
                        real++;
                    }
                }
                if (real > n / (k + 1)) {
                    ans.push_back(cur);
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    vector<int> ans = Code05_MoreThanNK::majority(nums, k);
    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 == ans.size() ? '\n' : ' ');
    }
    if (ans.empty()) cout << "\n";
    return 0;
}
#endif