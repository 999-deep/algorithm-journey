// ============================================================
// 第 093 集【必备】贪心经典题目专题5  ·  Code01_JumpGameII
// 题目：跳跃游戏 II
//   给定长度为 n 的数组 nums，初始在 0 下标，nums[i] 表示从 i
//   往右跳的最大距离，返回到达 n-1 下标的最少跳跃次数。
//   测试用例保证一定能到达。
// 题目链接：https://leetcode.cn/problems/jump-game-ii/
// 原文件  ：src/class093/Code01_JumpGameII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_JumpGameII.cpp -o Code01
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code01_JumpGameII 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_JumpGameII {

    static int jump(vector<int>& arr) {
        int n = arr.size();
        // 当前步以内，最右到哪
        int cur = 0;
        // 如果再一步，(当前步+1)以内，最右到哪
        int next = 0;
        // 一共需要跳几步
        int ans = 0;
        for (int i = 0; i < n; i++) {
            // 来到i下标
            // cur包括了i所在的位置，不用付出额外步数
            // cur没有包括i所在的位置，需要付出额外步数
            if (cur < i) {
                ans++;
                cur = next;
            }
            next = max(next, i + arr[i]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << Code01_JumpGameII::jump(arr) << "\n";
    }
    return 0;
}
#endif