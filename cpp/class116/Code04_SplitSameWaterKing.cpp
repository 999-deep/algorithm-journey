// ============================================================
// 第 116 集【扩展】摩尔投票大加强，线段树里捉海王  ·  Code04_SplitSameWaterKing
// 题目：划分左右使其水王数相同
//   给定大小为 n 的数组 nums，水王数是出现次数大于 n/2 的数。
//   返回一个划分点下标 i，使得 nums[0..i] 的水王数等于 nums[i+1..n-1]
//   的水王数；不存在返回 -1（题目保证整个数组存在水王数）。
// 题目链接：https://leetcode.cn/problems/minimum-index-of-a-valid-split/
// 原文件  ：src/class116/Code04_SplitSameWaterKing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SplitSameWaterKing.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct Code04_SplitSameWaterKing 改名成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_SplitSameWaterKing {

    // 原 java 参数是 List<Integer>，C++ 用 vector<int>，语义一致
    static int minimumIndex(vector<int>& nums) {
        int cand = 0;
        int hp = 0;
        for (int num : nums) {
            if (hp == 0) {
                cand = num;
                hp = 1;
            } else if (cand == num) {
                hp++;
            } else {
                hp--;
            }
        }
        hp = 0;
        for (int num : nums) {
            if (num == cand) {
                hp++;
            }
        }
        int n = (int)nums.size();
        // lc : 水王数左侧出现的词频
        // rc : 水王数右侧出现的词频
        for (int i = 0, lc = 0, rc = hp; i < n - 1; i++) {
            if (nums[i] == cand) {
                lc++;
                rc--;
            }
            if (lc > (i + 1) / 2 && rc > (n - i - 1) / 2) {
                // 找到了划分点直接返回
                return i;
            }
        }
        // 不存在这样的划分点返回-1
        return -1;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << Code04_SplitSameWaterKing::minimumIndex(nums) << "\n";
    return 0;
}
#endif