// ============================================================
// 第 068 集【必备】见识更多二维动态规划题目  ·  Code03_InterleavingString
// 题目：交错字符串（LeetCode 97）
//   给定三个字符串 s1、s2、s3，验证 s3 是否由 s1 和 s2 交错组成
//   （交错：s3 中 s1、s2 的字符各自保持原有相对顺序）。
// 题目链接：https://leetcode.cn/problems/interleaving-string/
// 原文件  ：src/class068/Code03_InterleavingString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_InterleavingString.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 交错字符串
// 给定三个字符串 s1、s2、s3
// 请帮忙验证s3是否由s1和s2交错组成
// 测试链接 : https://leetcode.cn/problems/interleaving-string/
struct Code03_InterleavingString {

    // 已经展示太多次从递归到动态规划了
    // 直接写动态规划吧
    static bool isInterleave1(const string& str1, const string& str2, const string& str3) {
        if ((int)str1.size() + (int)str2.size() != (int)str3.size()) {
            return false;
        }
        const string& s1 = str1;
        const string& s2 = str2;
        const string& s3 = str3;
        int n = (int)s1.size();
        int m = (int)s2.size();
        // dp[i][j]:
        // s1[前缀长度为i]和s2[前缀长度为j]，能否交错组成出s3[前缀长度为i+j]
        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
        dp[0][0] = true;
        for (int i = 1; i <= n; i++) {
            if (s1[i - 1] != s3[i - 1]) {
                break;
            }
            dp[i][0] = true;
        }
        for (int j = 1; j <= m; j++) {
            if (s2[j - 1] != s3[j - 1]) {
                break;
            }
            dp[0][j] = true;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                dp[i][j] = (s1[i - 1] == s3[i + j - 1] && dp[i - 1][j]) || (s2[j - 1] == s3[i + j - 1] && dp[i][j - 1]);
            }
        }
        return dp[n][m];
    }

    // 空间压缩
    static bool isInterleave2(const string& str1, const string& str2, const string& str3) {
        if ((int)str1.size() + (int)str2.size() != (int)str3.size()) {
            return false;
        }
        const string& s1 = str1;
        const string& s2 = str2;
        const string& s3 = str3;
        int n = (int)s1.size();
        int m = (int)s2.size();
        vector<bool> dp(m + 1, false);
        dp[0] = true;
        for (int j = 1; j <= m; j++) {
            if (s2[j - 1] != s3[j - 1]) {
                break;
            }
            dp[j] = true;
        }
        for (int i = 1; i <= n; i++) {
            dp[0] = s1[i - 1] == s3[i - 1] && dp[0];
            for (int j = 1; j <= m; j++) {
                dp[j] = (s1[i - 1] == s3[i + j - 1] && dp[j]) || (s2[j - 1] == s3[i + j - 1] && dp[j - 1]);
            }
        }
        return dp[m];
    }

};

#ifndef NO_MAIN
// 本地自测：读三个字符串，输出 1 / 0
int main() {
    string s1, s2, s3;
    if (!(cin >> s1 >> s2 >> s3)) return 0;
    cout << (Code03_InterleavingString::isInterleave2(s1, s2, s3) ? 1 : 0) << '\n';
    return 0;
}
#endif