// ============================================================
// 第 067 集【必备】从递归入手二维动态规划  ·  Code03_LongestCommonSubsequence
// 题目：最长公共子序列（LeetCode 1143）
//   给定两个字符串 text1 和 text2，返回它们最长公共子序列的长度；
//   不存在公共子序列时返回 0。
// 题目链接：https://leetcode.cn/problems/longest-common-subsequence/
// 原文件  ：src/class067/Code03_LongestCommonSubsequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LongestCommonSubsequence.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           五版：下标尝试 -> 长度尝试 -> 记忆化 -> 严格位置依赖 -> 空间压缩
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长公共子序列
// 给定两个字符串text1和text2
// 返回这两个字符串的最长 公共子序列 的长度
// 如果不存在公共子序列，返回0
// 两个字符串的 公共子序列 是这两个字符串所共同拥有的子序列
// 测试链接 : https://leetcode.cn/problems/longest-common-subsequence/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_LongestCommonSubsequence {

    static int longestCommonSubsequence1(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        int m = (int)s2.size();
        return f1(s1, s2, n - 1, m - 1);
    }

    // s1[0....i1]与s2[0....i2]最长公共子序列长度
    static int f1(vector<char>& s1, vector<char>& s2, int i1, int i2) {
        if (i1 < 0 || i2 < 0) {
            return 0;
        }
        int p1 = f1(s1, s2, i1 - 1, i2 - 1);
        int p2 = f1(s1, s2, i1 - 1, i2);
        int p3 = f1(s1, s2, i1, i2 - 1);
        int p4 = s1[i1] == s2[i2] ? (p1 + 1) : 0;
        return max(max(p1, p2), max(p3, p4));
    }

    // 为了避免很多边界讨论
    // 很多时候往往不用下标来定义尝试，而是用长度来定义尝试
    // 因为长度最短是0，而下标越界的话讨论起来就比较麻烦
    static int longestCommonSubsequence2(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        int m = (int)s2.size();
        return f2(s1, s2, n, m);
    }

    // s1[前缀长度为len1]对应s2[前缀长度为len2]
    // 最长公共子序列长度
    static int f2(vector<char>& s1, vector<char>& s2, int len1, int len2) {
        if (len1 == 0 || len2 == 0) {
            return 0;
        }
        int ans;
        if (s1[len1 - 1] == s2[len2 - 1]) {
            ans = f2(s1, s2, len1 - 1, len2 - 1) + 1;
        } else {
            ans = max(f2(s1, s2, len1 - 1, len2), f2(s1, s2, len1, len2 - 1));
        }
        return ans;
    }

    // 记忆化搜索
    static int longestCommonSubsequence3(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        int m = (int)s2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
        return f3(s1, s2, n, m, dp);
    }

    static int f3(vector<char>& s1, vector<char>& s2, int len1, int len2, vector<vector<int>>& dp) {
        if (len1 == 0 || len2 == 0) {
            return 0;
        }
        if (dp[len1][len2] != -1) {
            return dp[len1][len2];
        }
        int ans;
        if (s1[len1 - 1] == s2[len2 - 1]) {
            ans = f3(s1, s2, len1 - 1, len2 - 1, dp) + 1;
        } else {
            ans = max(f3(s1, s2, len1 - 1, len2, dp), f3(s1, s2, len1, len2 - 1, dp));
        }
        dp[len1][len2] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int longestCommonSubsequence4(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        int m = (int)s2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1));
        for (int len1 = 1; len1 <= n; len1++) {
            for (int len2 = 1; len2 <= m; len2++) {
                if (s1[len1 - 1] == s2[len2 - 1]) {
                    dp[len1][len2] = 1 + dp[len1 - 1][len2 - 1];
                } else {
                    dp[len1][len2] = max(dp[len1 - 1][len2], dp[len1][len2 - 1]);
                }
            }
        }
        return dp[n][m];
    }

    // 严格位置依赖的动态规划 + 空间压缩
    static int longestCommonSubsequence5(string str1, string str2) {
        vector<char> s1, s2;
        if (str1.size() >= str2.size()) {
            s1 = vector<char>(str1.begin(), str1.end());
            s2 = vector<char>(str2.begin(), str2.end());
        } else {
            s1 = vector<char>(str2.begin(), str2.end());
            s2 = vector<char>(str1.begin(), str1.end());
        }
        int n = (int)s1.size();
        int m = (int)s2.size();
        vector<int> dp(m + 1);
        for (int len1 = 1; len1 <= n; len1++) {
            int leftUp = 0, backup;
            for (int len2 = 1; len2 <= m; len2++) {
                backup = dp[len2];
                if (s1[len1 - 1] == s2[len2 - 1]) {
                    dp[len2] = 1 + leftUp;
                } else {
                    dp[len2] = max(dp[len2], dp[len2 - 1]);
                }
                leftUp = backup;
            }
        }
        return dp[m];
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：两行，分别是 str1 和 str2
int main() {
    string a, b;
    if (!(cin >> a >> b)) return 0;
    cout << Code03_LongestCommonSubsequence::longestCommonSubsequence5(a, b) << "\n";
    return 0;
}
#endif