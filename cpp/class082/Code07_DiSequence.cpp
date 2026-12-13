// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  Code07_DiSequence
// 题目：DI 序列的有效排列
//   给长度 n 的串 s（字符 'D'/'I'），数 0..n 的排列 perm 中满足
//   s[i]=='D' 则 perm[i]>perm[i+1]、s[i]=='I' 则 perm[i]<perm[i+1] 的个数，模 1e9+7。
// 题目链接：https://leetcode.cn/problems/valid-permutations-for-di-sequence/
// 原文件  ：src/class082/Code07_DiSequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_DiSequence.cpp -o Code07
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           保留原作者的 3 个版本：递归 → dp 枚举 → dp + 前缀和优化。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// DI序列的有效排列
// 给定一个长度为n的字符串s，其中s[i]是:
// "D"意味着减少，"I"意味着增加
// 有效排列是对有n+1个在[0,n]范围内的整数的一个排列perm，使得对所有的i：
// 如果 s[i] == 'D'，那么 perm[i] > perm[i+1]
// 如果 s[i] == 'I'，那么 perm[i] < perm[i+1]
// 返回有效排列的perm的数量
// 因为答案可能很大，答案对 1000000007 取模
// 测试链接 : https://leetcode.cn/problems/valid-permutations-for-di-sequence/

// 保留原 Java 类名
struct Code07_DiSequence {

    static int numPermsDISequence1(const string& s) {
        return f(s, 0, (int)s.size() + 1, (int)s.size() + 1);
    }

    // 猜法很妙！
    // 一共有n个数字，位置范围0~n-1
    // 当前来到i位置，i-1位置的数字已经确定，i位置的数字还没确定
    // i-1位置和i位置的关系，是s[i-1] : D、I
    // 0~i-1范围上是已经使用过的数字，i个
    // 还没有使用过的数字中，比i-1位置的数字小的，有less个
    // 还没有使用过的数字中，比i-1位置的数字大的，有n - i - less个
    // 返回后续还有多少种有效的排列
    static int f(const string& s, int i, int less, int n) {
        int ans = 0;
        if (i == n) {
            ans = 1;
        } else if (i == 0 || s[i - 1] == 'D') {
            for (int nextLess = 0; nextLess < less; nextLess++) {
                ans += f(s, i + 1, nextLess, n);
            }
        } else {
            for (int nextLess = less, k = 1; k <= n - i - less; k++, nextLess++) {
                ans += f(s, i + 1, nextLess, n);
            }
        }
        return ans;
    }

    static int numPermsDISequence2(const string& str) {
        const int mod = 1000000007;
        int n = (int)str.size() + 1;
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int less = 0; less <= n; less++) {
            dp[n][less] = 1;
        }
        for (int i = n - 1; i >= 0; i--) {
            for (int less = 0; less <= n; less++) {
                if (i == 0 || str[i - 1] == 'D') {
                    for (int nextLess = 0; nextLess < less; nextLess++) {
                        dp[i][less] = (dp[i][less] + dp[i + 1][nextLess]) % mod;
                    }
                } else {
                    for (int nextLess = less, k = 1; k <= n - i - less; k++, nextLess++) {
                        dp[i][less] = (dp[i][less] + dp[i + 1][nextLess]) % mod;
                    }
                }
            }
        }
        return dp[0][n];
    }

    // 通过观察方法2，得到优化枚举的方法
    static int numPermsDISequence3(const string& str) {
        const int mod = 1000000007;
        int n = (int)str.size() + 1;
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int less = 0; less <= n; less++) {
            dp[n][less] = 1;
        }
        for (int i = n - 1; i >= 0; i--) {
            if (i == 0 || str[i - 1] == 'D') {
                dp[i][1] = dp[i + 1][0];
                for (int less = 2; less <= n; less++) {
                    dp[i][less] = (dp[i][less - 1] + dp[i + 1][less - 1]) % mod;
                }
            } else {
                dp[i][n - i - 1] = dp[i + 1][n - i - 1];
                for (int less = n - i - 2; less >= 0; less--) {
                    dp[i][less] = (dp[i][less + 1] + dp[i + 1][less]) % mod;
                }
            }
        }
        return dp[0][n];
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 读一个只含 'D'/'I' 的串（长度 <= 9，因为版本1 是纯递归），输出 3 个版本的结果
    string s;
    if (cin >> s) {
        printf("%d %d %d\n", Code07_DiSequence::numPermsDISequence1(s), Code07_DiSequence::numPermsDISequence2(s),
               Code07_DiSequence::numPermsDISequence3(s));
    }
    return 0;
}
#endif