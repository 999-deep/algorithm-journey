// ============================================================
// 第 081 集【必备】状压dp-下  ·  Code01_NumberOfWaysWearDifferentHats
// 题目：每个人戴不同帽子的方案数
//   n 个人、40 种帽子，hats[i] 是第 i 个人喜欢的帽子，每人一顶且互不相同，求方案数。
// 题目链接：https://leetcode.cn/problems/number-of-ways-to-wear-different-hats-to-each-other
// 原文件  ：src/class081/Code01_NumberOfWaysWearDifferentHats.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_NumberOfWaysWearDifferentHats.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 每个人戴不同帽子的方案数
// 总共有 n 个人和 40 种不同的帽子，帽子编号从 1 到 40
// 给你一个整数列表的列表 hats ，其中 hats[i] 是第 i 个人所有喜欢帽子的列表
// 请你给每个人安排一顶他喜欢的帽子，确保每个人戴的帽子跟别人都不一样，并返回方案数
// 由于答案可能很大，答案对 1000000007 取模
// 测试链接 : https://leetcode.cn/problems/number-of-ways-to-wear-different-hats-to-each-other

// 保留原 Java 类名
struct Code01_NumberOfWaysWearDifferentHats {

    static const int MOD = 1000000007;

    static int numberWays(vector<vector<int>>& arr) {
        // 帽子颜色的最大值
        int m = 0;
        for (const vector<int>& person : arr) {
            for (int hat : person) {
                m = max(m, hat);
            }
        }
        int n = (int)arr.size();
        // 1 ~ m 帽子，能满足哪些人，状态信息 -> int
        vector<int> hats(m + 1, 0);
        for (int pi = 0; pi < n; pi++) {
            for (int hat : arr[pi]) {
                hats[hat] |= 1 << pi;
            }
        }
        vector<vector<int>> dp(m + 1, vector<int>(1 << n, -1));
        return f2(hats, m, n, 1, 0, dp);
    }

    // m : 帽子颜色的最大值, 1 ~ m
    // n : 人的数量，0 ~ n-1
    // i : 来到了什么颜色的帽子
    // s : n个人，谁没满足状态就是0，谁满足了状态就是1
    // dp : 记忆化搜索的表
    // 返回 : 有多少种方法
    static int f1(const vector<int>& hats, int m, int n, int i, int s, vector<vector<int>>& dp) {
        if (s == (1 << n) - 1) {
            return 1;
        }
        // 还有人没满足
        if (i == m + 1) {
            return 0;
        }
        if (dp[i][s] != -1) {
            return dp[i][s];
        }
        // 可能性1 : i颜色的帽子，不分配给任何人
        int ans = f1(hats, m, n, i + 1, s, dp);
        // 可能性2 : i颜色的帽子，分配给可能的每一个人
        int cur = hats[i];
        // 用for循环从0 ~ n-1枚举每个人
        for (int p = 0; p < n; p++) {
            if ((cur & (1 << p)) != 0 && (s & (1 << p)) == 0) {
                ans = (ans + f1(hats, m, n, i + 1, s | (1 << p), dp)) % MOD;
            }
        }
        dp[i][s] = ans;
        return ans;
    }

    static int f2(const vector<int>& hats, int m, int n, int i, int s, vector<vector<int>>& dp) {
        if (s == (1 << n) - 1) {
            return 1;
        }
        if (i == m + 1) {
            return 0;
        }
        if (dp[i][s] != -1) {
            return dp[i][s];
        }
        int ans = f2(hats, m, n, i + 1, s, dp);
        int cur = hats[i];
        // 不用for循环枚举
        // 从当前帽子中依次提取能满足的人
        // 提取出二进制状态中最右侧的1，讲解030-异或运算，题目5，Brian Kernighan算法
        // cur :
        // 0 0 0 1 1 0 1 0
        // -> 0 0 0 0 0 0 1 0
        // -> 0 0 0 0 1 0 0 0
        // -> 0 0 0 1 0 0 0 0
        int rightOne;
        while (cur != 0) {
            rightOne = cur & -cur;
            if ((s & rightOne) == 0) {
                ans = (ans + f2(hats, m, n, i + 1, s | rightOne, dp)) % MOD;
            }
            cur ^= rightOne;
        }
        dp[i][s] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 输入 n，然后 n 行「k h1 ... hk」，输出 numberWays
    int n;
    if (scanf("%d", &n) == 1) {
        vector<vector<int>> arr(n);
        for (int i = 0; i < n; i++) {
            int k;
            scanf("%d", &k);
            arr[i].resize(k);
            for (int j = 0; j < k; j++) {
                scanf("%d", &arr[i][j]);
            }
        }
        printf("%d\n", Code01_NumberOfWaysWearDifferentHats::numberWays(arr));
    }
    return 0;
}
#endif