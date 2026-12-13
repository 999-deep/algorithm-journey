// ============================================================
// 第 074 集【必备】背包dp-分组背包、完全背包  ·  Code04_RegularExpressionMatching
// 题目：正则表达式匹配（LeetCode 10）
//   p 中 '.' 匹配任意 1 个字符，'*' 让其前面那个字符出现任意次（含 0 次）。
//   返回 p 能否完整匹配 s。p 不以 '*' 开头，也没有相邻 '*'。
// 题目链接：https://leetcode.cn/problems/regular-expression-matching/
// 原文件  ：src/class074/Code04_RegularExpressionMatching.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_RegularExpressionMatching.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_RegularExpressionMatching {

    static bool isMatch1(const string& str, const string& pat) {
        vector<char> s(str.begin(), str.end());
        vector<char> p(pat.begin(), pat.end());
        return f1(s, p, 0, 0);
    }

    // s[i....]能不能被p[j....]完全匹配出来
    // p[j]这个字符，一定不是'*'
    static bool f1(const vector<char>& s, const vector<char>& p, int i, int j) {
        int n = s.size(), m = p.size();
        if (i == n) {
            // s没了
            if (j == m) {
                // 如果p也没了，返回true
                return true;
            } else {
                // p还剩下一些后缀
                // 如果p[j+1]是*，那么p[j..j+1]可以消掉，然后看看p[j+2....]是不是都能消掉
                return j + 1 < m && p[j + 1] == '*' && f1(s, p, i, j + 2);
            }
        } else if (j == m) {
            // s有后缀
            // p没后缀了
            return false;
        } else {
            // s有后缀
            // p有后缀
            if (j + 1 == m || p[j + 1] != '*') {
                // s[i....]
                // p[j....]
                // 如果p[j+1]不是*，那么当前的字符必须能匹配：(s[i] == p[j] || p[j] == '?')
                // 同时，后续也必须匹配上：process1(s, p, i + 1, j + 1);
                return (s[i] == p[j] || p[j] == '.') && f1(s, p, i + 1, j + 1);
            } else {
                // 如果p[j+1]是*
                // 完全背包！
                // s[i....]
                // p[j....]
                // 选择1: 当前p[j..j+1]是x*，就是不让它搞定s[i]，那么继续 : process1(s, p, i, j + 2)
                bool p1 = f1(s, p, i, j + 2);
                // 选择2: 当前p[j..j+1]是x*，如果可以搞定s[i]，那么继续 : process1(s, p, i + 1, j)
                // 如果可以搞定s[i] : (s[i] == p[j] || p[j] == '.')
                // 继续匹配 : process1(s, p, i + 1, j)
                bool p2 = (s[i] == p[j] || p[j] == '.') && f1(s, p, i + 1, j);
                // 两个选择，有一个可以搞定就返回true，都无法搞定返回false
                return p1 || p2;
            }
        }
    }

    // 记忆化搜索
    static bool isMatch2(const string& str, const string& pat) {
        vector<char> s(str.begin(), str.end());
        vector<char> p(pat.begin(), pat.end());
        int n = s.size();
        int m = p.size();
        // dp[i][j] == 0，表示没算过
        // dp[i][j] == 1，表示算过，答案是true
        // dp[i][j] == 2，表示算过，答案是false
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        return f2(s, p, 0, 0, dp);
    }

    static bool f2(const vector<char>& s, const vector<char>& p, int i, int j, vector<vector<int>>& dp) {
        int n = s.size(), m = p.size();
        if (dp[i][j] != 0) {
            return dp[i][j] == 1;
        }
        bool ans;
        if (i == n) {
            if (j == m) {
                ans = true;
            } else {
                ans = j + 1 < m && p[j + 1] == '*' && f2(s, p, i, j + 2, dp);
            }
        } else if (j == m) {
            ans = false;
        } else {
            if (j + 1 == m || p[j + 1] != '*') {
                ans = (s[i] == p[j] || p[j] == '.') && f2(s, p, i + 1, j + 1, dp);
            } else {
                ans = f2(s, p, i, j + 2, dp) || ((s[i] == p[j] || p[j] == '.') && f2(s, p, i + 1, j, dp));
            }
        }
        dp[i][j] = ans ? 1 : 2;
        return ans;
    }

    // 严格位置依赖的动态规划
    static bool isMatch3(const string& str, const string& pat) {
        vector<char> s(str.begin(), str.end());
        vector<char> p(pat.begin(), pat.end());
        int n = s.size();
        int m = p.size();
        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
        dp[n][m] = true;
        for (int j = m - 1; j >= 0; j--) {
            dp[n][j] = j + 1 < m && p[j + 1] == '*' && dp[n][j + 2];
        }
        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                if (j + 1 == m || p[j + 1] != '*') {
                    dp[i][j] = (s[i] == p[j] || p[j] == '.') && dp[i + 1][j + 1];
                } else {
                    dp[i][j] = dp[i][j + 2] || ((s[i] == p[j] || p[j] == '.') && dp[i + 1][j]);
                }
            }
        }
        return dp[0][0];
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 无 main（LeetCode 模式），这里读入两行：s 与 p
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, p;
    if (!(cin >> s >> p)) {
        return 0;
    }
    cout << (Code04_RegularExpressionMatching::isMatch3(s, p) ? "true" : "false") << '\n';
    return 0;
}
#endif