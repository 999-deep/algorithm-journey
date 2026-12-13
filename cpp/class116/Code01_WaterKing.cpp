// ============================================================
// 第 116 集【扩展】摩尔投票大加强，线段树里捉海王  ·  Code01_WaterKing
// 题目：出现次数大于 n/2 的数（水王数）
//   给定大小为 n 的数组 nums，返回出现次数大于 n/2 的数；
//   不存在这样的数返回 -1。
// 题目链接：https://leetcode.cn/problems/majority-element/
// 原文件  ：src/class116/Code01_WaterKing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_WaterKing.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct Code01_WaterKing 改名成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_WaterKing {

    // 摩尔投票：一次删掉两个不同的数，剩下的候选再验一次真身
    static int majorityElement(vector<int>& nums) {
        int cand = 0;
        int hp = 0;
        for (int num : nums) {
            if (hp == 0) {
                cand = num;
                hp = 1;
            } else if (num != cand) {
                hp--;
            } else {
                hp++;
            }
        }
        if (hp == 0) {
            return -1;
        }
        // 复用hp，统计真实出现的次数
        hp = 0;
        for (int num : nums) {
            if (num == cand) {
                hp++;
            }
        }
        return hp > (int)nums.size() / 2 ? cand : -1;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << Code01_WaterKing::majorityElement(nums) << "\n";
    return 0;
}
#endif