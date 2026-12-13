// ============================================================
// 第 077 集【必备】区间dp-下  ·  Code06_CountDifferentPalindromicSubsequences
// 题目：统计不同回文子序列
//   给定字符串 s，返回 s 中不同的非空回文子序列个数，答案对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/count-different-palindromic-subsequences/
// 原文件  ：src/class077/Code06_CountDifferentPalindromicSubsequences.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CountDifferentPalindromicSubsequences.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 统计不同回文子序列
// 给你一个字符串s，返回s中不同的非空回文子序列个数
// 由于答案可能很大，答案对 1000000007 取模
// 测试链接 : https://leetcode.cn/problems/count-different-palindromic-subsequences/

// 保留原 Java 类名
struct Code06_CountDifferentPalindromicSubsequences {

    // 时间复杂度O(n^2)
    static int countPalindromicSubsequences(const string& str) {
        if (str.empty()) {
            // 原 Java 会在 n == 0 时访问 dp[0][-1] 越界；题目保证串非空，这里补一行保护
            return 0;
        }
        int mod = 1000000007;
        int n = (int)str.size();
        vector<int> last(256, -1);
        // left[i] : i位置的左边和s[i]字符相等且最近的位置在哪，不存在就是-1
        vector<int> left(n, 0);
        for (int i = 0; i < n; i++) {
            left[i] = last[(unsigned char)str[i]];
            last[(unsigned char)str[i]] = i;
        }
        // right[i] : i位置的右边和s[i]字符相等且最近的位置在哪，不存在就是n
        vector<int> right(n, 0);
        fill(last.begin(), last.end(), n);
        for (int i = n - 1; i >= 0; i--) {
            right[i] = last[(unsigned char)str[i]];
            last[(unsigned char)str[i]] = i;
        }
        // dp[i][j] : i...j范围上有多少不同的回文子序列
        // 如果i>j，那么认为是无效范围dp[i][j] = 0
        // 原 Java 用 long[][]，这里用 long long，取模逻辑完全一致
        vector<vector<long long>> dp(n, vector<long long>(n, 0));
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }
        for (int i = n - 2, l, r; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (str[i] != str[j]) {
                    // a ..... b
                    // i       j
                    // 因为要取模，所以只要发生减操作就+mod，讲解041同余原理
                    dp[i][j] = dp[i][j - 1] + dp[i + 1][j] - dp[i + 1][j - 1] + mod;
                } else {
                    // s[i] == s[j]
                    // a......a
                    // i      j
                    l = right[i];
                    r = left[j];
                    if (l > r) {
                        // i...j的内部没有s[i]字符
                        // a....a
                        // i    j
                        // (i+1..j-1) + a(i+1..j-1)a + a + aa
                        dp[i][j] = dp[i + 1][j - 1] * 2 + 2;
                    } else if (l == r) {
                        // i...j的内部有一个s[i]字符
                        // a.....a......a
                        // i     lr     j
                        // (i+1..j-1) + a(i+1..j-1)a + aa
                        dp[i][j] = dp[i + 1][j - 1] * 2 + 1;
                    } else {
                        // i...j的内部不只一个s[i]字符
                        // a...a....这内部可能还有a但是不重要....a...a
                        // i   l                             r   j
                        // 因为要取模，所以只要发生减操作就+mod，讲解041同余原理
                        dp[i][j] = dp[i + 1][j - 1] * 2 - dp[l + 1][r - 1] + mod;
                    }
                }
                dp[i][j] %= mod;
            }
        }
        return (int)dp[0][n - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // 本地自测：一行字符串
    string str;
    if (!getline(cin, str)) {
        return 0;
    }
    while (!str.empty() && (str.back() == '\r' || str.back() == '\n')) {
        str.pop_back();
    }
    cout << Code06_CountDifferentPalindromicSubsequences::countPalindromicSubsequences(str) << '\n';
    return 0;
}
#endif