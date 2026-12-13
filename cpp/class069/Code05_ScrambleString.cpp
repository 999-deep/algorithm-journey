// ============================================================
// 第 069 集【必备】从递归入手三维动态规划  ·  Code05_ScrambleString
// 题目：扰乱字符串
//   按「随机下标切成 x+y，可交换也可不交换，再对两段递归扰乱」的规则扰乱 s
//   给你两个长度相等的字符串 s1 和 s2，判断 s2 是否是 s1 的扰乱字符串
// 题目链接：https://leetcode.cn/problems/scramble-string/
// 原文件  ：src/class069/Code05_ScrambleString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ScrambleString.cpp -o Code05
// 提交 LeetCode 时把结构体名 Code05_ScrambleString 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ScrambleString {

    static bool isScramble1(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        return f1(s1, 0, n - 1, s2, 0, n - 1);
    }

    // s1[l1....r1]
    // s2[l2....r2]
    // 保证l1....r1与l2....r2
    // 是不是扰乱串的关系
    static bool f1(vector<char>& s1, int l1, int r1, vector<char>& s2, int l2, int r2) {
        if (l1 == r1) {
            // s1[l1..r1]
            // s2[l2..r2]
            return s1[l1] == s2[l2];
        }
        // s1[l1..i][i+1....r1]
        // s2[l2..j][j+1....r2]
        // 不交错去讨论扰乱关系
        for (int i = l1, j = l2; i < r1; i++, j++) {
            if (f1(s1, l1, i, s2, l2, j) && f1(s1, i + 1, r1, s2, j + 1, r2)) {
                return true;
            }
        }
        // 交错去讨论扰乱关系
        // s1[l1..........i][i+1...r1]
        // s2[l2...j-1][j..........r2]
        for (int i = l1, j = r2; i < r1; i++, j--) {
            if (f1(s1, l1, i, s2, j, r2) && f1(s1, i + 1, r1, s2, l2, j - 1)) {
                return true;
            }
        }
        return false;
    }

    // 依然暴力尝试，只不过四个可变参数，变成了三个
    static bool isScramble2(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        return f2(s1, s2, 0, 0, n);
    }

    static bool f2(vector<char>& s1, vector<char>& s2, int l1, int l2, int len) {
        if (len == 1) {
            return s1[l1] == s2[l2];
        }
        // s1[l1.......]  len
        // s2[l2.......]  len
        // 左 : k个   右: len - k 个
        for (int k = 1; k < len; k++) {
            if (f2(s1, s2, l1, l2, k) && f2(s1, s2, l1 + k, l2 + k, len - k)) {
                return true;
            }
        }
        // 交错！
        for (int i = l1 + 1, j = l2 + len - 1, k = 1; k < len; i++, j--, k++) {
            if (f2(s1, s2, l1, j, k) && f2(s1, s2, i, l2, len - k)) {
                return true;
            }
        }
        return false;
    }

    static bool isScramble3(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        // dp[l1][l2][len] : int 0 -> 没展开过
        // dp[l1][l2][len] : int -1 -> 展开过，返回的结果是false
        // dp[l1][l2][len] : int 1 -> 展开过，返回的结果是true
        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(n, vector<int>(n + 1, 0)));
        return f3(s1, s2, 0, 0, n, dp);
    }

    static bool f3(vector<char>& s1, vector<char>& s2, int l1, int l2, int len,
                   vector<vector<vector<int>>>& dp) {
        if (len == 1) {
            return s1[l1] == s2[l2];
        }
        if (dp[l1][l2][len] != 0) {
            return dp[l1][l2][len] == 1;
        }
        bool ans = false;
        for (int k = 1; k < len; k++) {
            if (f3(s1, s2, l1, l2, k, dp) && f3(s1, s2, l1 + k, l2 + k, len - k, dp)) {
                ans = true;
                break;
            }
        }
        if (!ans) {
            for (int i = l1 + 1, j = l2 + len - 1, k = 1; k < len; i++, j--, k++) {
                if (f3(s1, s2, l1, j, k, dp) && f3(s1, s2, i, l2, len - k, dp)) {
                    ans = true;
                    break;
                }
            }
        }
        dp[l1][l2][len] = ans ? 1 : -1;
        return ans;
    }

    static bool isScramble4(string str1, string str2) {
        vector<char> s1(str1.begin(), str1.end());
        vector<char> s2(str2.begin(), str2.end());
        int n = (int)s1.size();
        vector<vector<vector<bool>>> dp(
            n, vector<vector<bool>>(n, vector<bool>(n + 1, false)));
        // 填写len=1层，所有的格子
        for (int l1 = 0; l1 < n; l1++) {
            for (int l2 = 0; l2 < n; l2++) {
                dp[l1][l2][1] = s1[l1] == s2[l2];
            }
        }
        for (int len = 2; len <= n; len++) {
            // 注意如下的边界条件 : l1 <= n - len l2 <= n - len
            for (int l1 = 0; l1 <= n - len; l1++) {
                for (int l2 = 0; l2 <= n - len; l2++) {
                    for (int k = 1; k < len; k++) {
                        if (dp[l1][l2][k] && dp[l1 + k][l2 + k][len - k]) {
                            dp[l1][l2][len] = true;
                            break;
                        }
                    }
                    if (!dp[l1][l2][len]) {
                        for (int i = l1 + 1, j = l2 + len - 1, k = 1; k < len; i++, j--, k++) {
                            if (dp[l1][j][k] && dp[i][l2][len - k]) {
                                dp[l1][l2][len] = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
        return dp[0][0][n];
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code05 是 LeetCode 模式，没有原 main；
    // 本地手测输入：两个字符串 s1 s2，输出 true / false。
    string s1, s2;
    if (!(cin >> s1 >> s2)) {
        return 0;
    }
    cout << (Code05_ScrambleString::isScramble4(s1, s2) ? "true" : "false") << "\n";
    return 0;
}
#endif