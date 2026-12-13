// ============================================================
// 第 074 集【必备】背包dp-分组背包、完全背包  ·  Code05_WildcardMatching
// 题目：通配符匹配（LeetCode 44）
//   p 中 '?' 匹配任意 1 个字符，'*' 匹配任意字符串（含空串）。
//   返回 p 能否完整匹配 s。
// 题目链接：https://leetcode.cn/problems/wildcard-matching/
// 原文件  ：src/class074/Code05_WildcardMatching.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_WildcardMatching.cpp -o Code05
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_WildcardMatching {

    // 暴力递归
    static bool isMatch1(const string& str, const string& pat) {
        vector<char> s(str.begin(), str.end());
        vector<char> p(pat.begin(), pat.end());
        return f1(s, p, 0, 0);
    }

    // s[i....]能不能被p[j....]完全匹配出来
    static bool f1(const vector<char>& s, const vector<char>& p, int i, int j) {
        int n = s.size(), m = p.size();
        if (i == n) {
            // s没了
            if (j == m) {
                // 如果p也没了，返回true
                return true;
            } else {
                // 如果p[j]是*，可以消掉，然后看看p[j+1....]是不是都能消掉
                return p[j] == '*' && f1(s, p, i, j + 1);
            }
        } else if (j == m) {
            // s有
            // p没了
            return false;
        } else {
            if (p[j] != '*') {
                // s[i....]
                // p[j....]
                // 如果p[j]不是*，那么当前的字符必须能匹配：(s[i] == p[j] || p[j] == '?')
                // 同时，后续也必须匹配上：process1(s, p, i + 1, j + 1);
                return (s[i] == p[j] || p[j] == '?') && f1(s, p, i + 1, j + 1);
            } else {
                // s[i....]
                // p[j....]
                // 如果p[j]是*
                // 选择1: 反正当前p[j]是*，必然可以搞定s[i]，那么继续 : process1(s, p, i + 1, j)
                // 选择2: 虽然当前p[j]是*，但就是不让它搞定s[i]，那么继续 : process1(s, p, i, j + 1)
                // 两种选择有一个能走通，答案就是true；如果都搞不定，答案就是false
                return f1(s, p, i + 1, j) || f1(s, p, i, j + 1);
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
                ans = p[j] == '*' && f2(s, p, i, j + 1, dp);
            }
        } else if (j == m) {
            ans = false;
        } else {
            if (p[j] != '*') {
                ans = (s[i] == p[j] || p[j] == '?') && f2(s, p, i + 1, j + 1, dp);
            } else {
                ans = f2(s, p, i + 1, j, dp) || f2(s, p, i, j + 1, dp);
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
        for (int j = m - 1; j >= 0 && p[j] == '*'; j--) {
            dp[n][j] = true;
        }
        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                if (p[j] != '*') {
                    dp[i][j] = (s[i] == p[j] || p[j] == '?') && dp[i + 1][j + 1];
                } else {
                    dp[i][j] = dp[i + 1][j] || dp[i][j + 1];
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
    cout << (Code05_WildcardMatching::isMatch3(s, p) ? "true" : "false") << '\n';
    return 0;
}
#endif