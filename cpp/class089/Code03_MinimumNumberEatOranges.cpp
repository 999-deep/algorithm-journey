// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code03_MinimumNumberEatOranges
// 题目：吃掉 N 个橘子的最少天数
//   每天只能选一种吃法：吃 1 个；若 n 能被 2 整除可吃掉 n/2 个；
//   若 n 能被 3 整除可吃掉 2*(n/3) 个。求吃完 n 个的最少天数。
// 题目链接：https://leetcode.cn/problems/minimum-number-of-days-to-eat-n-oranges/
// 原文件  ：src/class089/Code03_MinimumNumberEatOranges.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumNumberEatOranges.cpp -o Code03
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code03_MinimumNumberEatOranges 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimumNumberEatOranges {

    // 所有的答案都填在这个表里
    // 这个表对所有的过程共用
    inline static unordered_map<int, int> dp;

    static int minDays(int n) {
        if (n <= 1) {
            return n;
        }
        auto it = dp.find(n);
        if (it != dp.end()) {
            return it->second;
        }
        // 1) 吃掉一个橘子
        // 2) 如果n能被2整除，吃掉一半的橘子，剩下一半
        // 3) 如果n能被3正数，吃掉三分之二的橘子，剩下三分之一
        // 因为方法2）和3），是按比例吃橘子，所以必然会非常快
        // 所以，决策如下：
        // 可能性1：为了使用2）方法，先把橘子吃成2的整数倍，然后直接干掉一半，剩下的n/2调用递归
        // 即，n % 2 + 1 + minDays(n/2)
        // 可能性2：为了使用3）方法，先把橘子吃成3的整数倍，然后直接干掉三分之二，剩下的n/3调用递归
        // 即，n % 3 + 1 + minDays(n/3)
        // 至于方法1)，完全是为了这两种可能性服务的，因为能按比例吃，肯定比一个一个吃快(显而易见的贪心)
        int ans = min(n % 2 + 1 + minDays(n / 2), n % 3 + 1 + minDays(n / 3));
        dp.emplace(n, ans);
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        cout << Code03_MinimumNumberEatOranges::minDays(n) << "\n";
    }
    return 0;
}
#endif