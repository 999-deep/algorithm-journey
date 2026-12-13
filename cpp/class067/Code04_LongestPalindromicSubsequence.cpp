// ============================================================
// 第 067 集【必备】从递归入手二维动态规划  ·  Code04_LongestPalindromicSubsequence
// 题目：最长回文子序列（LeetCode 516）
//   给你一个字符串 s，找出其中最长的回文子序列，并返回该序列的长度。
// 题目链接：https://leetcode.cn/problems/longest-palindromic-subsequence/
// 原文件  ：src/class067/Code04_LongestPalindromicSubsequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LongestPalindromicSubsequence.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           四版：区间递归 -> 记忆化 -> 区间 dp -> 空间压缩（本集唯一「区间」模型）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长回文子序列
// 给你一个字符串 s ，找出其中最长的回文子序列，并返回该序列的长度
// 测试链接 : https://leetcode.cn/problems/longest-palindromic-subsequence/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_LongestPalindromicSubsequence {

    // 最长回文子序列问题可以转化成最长公共子序列问题
    // 不过这里讲述区间动态规划的思路
    // 区间dp还会有单独的视频做详细讲述
    static int longestPalindromeSubseq1(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        return f1(s, 0, n - 1);
    }

    // s[l...r]最长回文子序列长度
    // l <= r
    static int f1(vector<char>& s, int l, int r) {
        if (l == r) {
            return 1;
        }
        if (l + 1 == r) {
            return s[l] == s[r] ? 2 : 1;
        }
        if (s[l] == s[r]) {
            return 2 + f1(s, l + 1, r - 1);
        } else {
            return max(f1(s, l + 1, r), f1(s, l, r - 1));
        }
    }

    static int longestPalindromeSubseq2(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        vector<vector<int>> dp(n, vector<int>(n));
        return f2(s, 0, n - 1, dp);
    }

    static int f2(vector<char>& s, int l, int r, vector<vector<int>>& dp) {
        if (l == r) {
            return 1;
        }
        if (l + 1 == r) {
            return s[l] == s[r] ? 2 : 1;
        }
        if (dp[l][r] != 0) {
            return dp[l][r];
        }
        int ans;
        if (s[l] == s[r]) {
            ans = 2 + f2(s, l + 1, r - 1, dp);
        } else {
            ans = max(f2(s, l + 1, r, dp), f2(s, l, r - 1, dp));
        }
        dp[l][r] = ans;
        return ans;
    }

    static int longestPalindromeSubseq3(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        vector<vector<int>> dp(n, vector<int>(n));
        for (int l = n - 1; l >= 0; l--) {
            dp[l][l] = 1;
            if (l + 1 < n) {
                dp[l][l + 1] = s[l] == s[l + 1] ? 2 : 1;
            }
            for (int r = l + 2; r < n; r++) {
                if (s[l] == s[r]) {
                    dp[l][r] = 2 + dp[l + 1][r - 1];
                } else {
                    dp[l][r] = max(dp[l + 1][r], dp[l][r - 1]);
                }
            }
        }
        return dp[0][n - 1];
    }

    static int longestPalindromeSubseq4(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        vector<int> dp(n);
        // 原 Java 在 for 的初始化表达式里声明 leftDown，C++ 提到循环外，语义相同
        int leftDown = 0, backup;
        for (int l = n - 1; l >= 0; l--) {
            // dp[l] : 想象中的dp[l][l]
            dp[l] = 1;
            if (l + 1 < n) {
                leftDown = dp[l + 1];
                // dp[l+1] : 想象中的dp[l][l+1]
                dp[l + 1] = s[l] == s[l + 1] ? 2 : 1;
            }
            for (int r = l + 2; r < n; r++) {
                backup = dp[r];
                if (s[l] == s[r]) {
                    dp[r] = 2 + leftDown;
                } else {
                    dp[r] = max(dp[r], dp[r - 1]);
                }
                leftDown = backup;
            }
        }
        return dp[n - 1];
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：一行字符串 s
int main() {
    string s;
    if (!(cin >> s)) return 0;
    cout << Code04_LongestPalindromicSubsequence::longestPalindromeSubseq4(s) << "\n";
    return 0;
}
#endif