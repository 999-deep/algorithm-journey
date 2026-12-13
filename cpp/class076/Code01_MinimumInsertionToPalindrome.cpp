// ============================================================
// 第 076 集【必备】区间dp-上  ·  Code01_MinimumInsertionToPalindrome
// 题目：让字符串成为回文串的最少插入次数（LeetCode 1312）
//   每次可以在任意位置插入任意字符，求让 s 变成回文串的最少操作次数。
// 题目链接：https://leetcode.cn/problems/minimum-insertion-steps-to-make-a-string-palindrome/
// 原文件  ：src/class076/Code01_MinimumInsertionToPalindrome.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumInsertionToPalindrome.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           四版：暴力递归 -> 记忆化搜索 -> 严格位置依赖 -> 空间压缩
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 让字符串成为回文串的最少插入次数
// 给你一个字符串 s
// 每一次操作你都可以在字符串的任意位置插入任意字符
// 请你返回让s成为回文串的最少操作次数
// 测试链接 : https://leetcode.cn/problems/minimum-insertion-steps-to-make-a-string-palindrome/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_MinimumInsertionToPalindrome {

    // 暴力尝试
    static int minInsertions1(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        return f1(s, 0, n - 1);
    }

    // s[l....r]这个范围上的字符串，整体都变成回文串
    // 返回至少插入几个字符
    static int f1(vector<char>& s, int l, int r) {
        // l <= r
        if (l == r) {
            return 0;
        }
        if (l + 1 == r) {
            return s[l] == s[r] ? 0 : 1;
        }
        // l...r不只两个字符
        if (s[l] == s[r]) {
            return f1(s, l + 1, r - 1);
        } else {
            return min(f1(s, l, r - 1), f1(s, l + 1, r)) + 1;
        }
    }

    // 记忆化搜索
    static int minInsertions2(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return f2(s, 0, n - 1, dp);
    }

    static int f2(vector<char>& s, int l, int r, vector<vector<int>>& dp) {
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        int ans;
        if (l == r) {
            ans = 0;
        } else if (l + 1 == r) {
            ans = s[l] == s[l + 1] ? 0 : 1;
        } else {
            if (s[l] == s[r]) {
                ans = f2(s, l + 1, r - 1, dp);
            } else {
                ans = min(f2(s, l, r - 1, dp), f2(s, l + 1, r, dp)) + 1;
            }
        }
        dp[l][r] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int minInsertions3(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int l = 0; l < n - 1; l++) {
            dp[l][l + 1] = s[l] == s[l + 1] ? 0 : 1;
        }
        for (int l = n - 3; l >= 0; l--) {
            for (int r = l + 2; r < n; r++) {
                if (s[l] == s[r]) {
                    dp[l][r] = dp[l + 1][r - 1];
                } else {
                    dp[l][r] = min(dp[l][r - 1], dp[l + 1][r]) + 1;
                }
            }
        }
        return dp[0][n - 1];
    }

    // 空间压缩
    // 本题有关空间压缩的实现，可以参考讲解067，题目4，最长回文子序列问题的讲解
    // 这两个题空间压缩写法高度相似
    // 因为之前的课多次讲过空间压缩的内容，所以这里不再赘述
    static int minInsertions4(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        if (n < 2) {
            return 0;
        }
        vector<int> dp(n, 0);
        dp[n - 1] = s[n - 2] == s[n - 1] ? 0 : 1;
        // 原 Java 在 for 的初始化表达式里声明 leftDown/backUp，C++ 提到循环外，语义相同
        int leftDown, backUp;
        for (int l = n - 3; l >= 0; l--) {
            leftDown = dp[l + 1];
            dp[l + 1] = s[l] == s[l + 1] ? 0 : 1;
            for (int r = l + 2; r < n; r++) {
                backUp = dp[r];
                if (s[l] == s[r]) {
                    dp[r] = leftDown;
                } else {
                    dp[r] = min(dp[r - 1], dp[r]) + 1;
                }
                leftDown = backUp;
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
    cout << Code01_MinimumInsertionToPalindrome::minInsertions4(s) << "\n";
    return 0;
}
#endif