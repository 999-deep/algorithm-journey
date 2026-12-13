// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code06_LongestValidParentheses
// 题目：最长有效括号（LeetCode 32）
//   给只含 '(' 和 ')' 的字符串，求最长有效（格式正确且连续）括号子串的长度。
// 题目链接：https://leetcode.cn/problems/longest-valid-parentheses/
// 原文件  ：src/class066/Code06_LongestValidParentheses.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_LongestValidParentheses.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长有效括号
// 给你一个只包含 '(' 和 ')' 的字符串
// 找出最长有效（格式正确且连续）括号子串的长度。
// 测试链接 : https://leetcode.cn/problems/longest-valid-parentheses/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code06_LongestValidParentheses {

    // 时间复杂度O(n)，n是str字符串的长度
    static int longestValidParentheses(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        // dp[0...n-1]
        // dp[i] : 子串必须以i位置的字符结尾的情况下，往左整体有效的最大长度
        vector<int> dp(n, 0);
        int ans = 0;
        for (int i = 1, p; i < n; i++) {
            if (s[i] == ')') {
                p = i - dp[i - 1] - 1;
                //  ?         )
                //  p         i
                if (p >= 0 && s[p] == '(') {
                    dp[i] = dp[i - 1] + 2 + (p - 1 >= 0 ? dp[p - 1] : 0);
                }
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }

};

#ifndef NO_MAIN
// 本地自测：输入括号串，输出最长有效括号长度
int main() {
    string s;
    if (!(cin >> s)) return 0;
    cout << Code06_LongestValidParentheses::longestValidParentheses(s) << '\n';
    return 0;
}
#endif