// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code03_DecodeWays
// 题目：解码方法（LeetCode 91）
//   'A'..'Z' 映射 "1".."26"，给只含数字的非空串 s，求解码方法总数；
//   "06" 这类带前导 0 的分组非法。
// 题目链接：https://leetcode.cn/problems/decode-ways/
// 原文件  ：src/class066/Code03_DecodeWays.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_DecodeWays.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           四个版本：暴力尝试、记忆化搜索、严格位置依赖 dp、dp + 空间压缩。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 解码方法
// 一条包含字母 A-Z 的消息通过以下映射进行了 编码 ：
// 'A' -> "1"
// 'B' -> "2"
// ...
// 'Z' -> "26"
// 要 解码 已编码的消息，所有数字必须基于上述映射的方法，反向映射回字母（可能有多种方法）
// 例如，"11106" 可以映射为："AAJF"、"KJF"
// 注意，消息不能分组为(1 11 06)，因为 "06" 不能映射为 "F"
// 这是由于 "6" 和 "06" 在映射中并不等价
// 给你一个只含数字的 非空 字符串 s ，请计算并返回 解码 方法的 总数
// 题目数据保证答案肯定是一个 32位 的整数
// 测试链接 : https://leetcode.cn/problems/decode-ways/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_DecodeWays {

    // 暴力尝试
    static int numDecodings1(string str) {
        // 原 Java: s.toCharArray()
        vector<char> s(str.begin(), str.end());
        return f1(s, 0);
    }

    // s : 数字字符串
    // s[i....]有多少种有效的转化方案
    static int f1(const vector<char>& s, int i) {
        if (i == (int)s.size()) {
            return 1;
        }
        int ans;
        if (s[i] == '0') {
            ans = 0;
        } else {
            ans = f1(s, i + 1);
            if (i + 1 < (int)s.size() && ((s[i] - '0') * 10 + s[i + 1] - '0') <= 26) {
                ans += f1(s, i + 2);
            }
        }
        return ans;
    }

    // 暴力尝试改记忆化搜索
    static int numDecodings2(string str) {
        vector<char> s(str.begin(), str.end());
        // 原 Java: new int[s.length()] 后 Arrays.fill(dp, -1)
        vector<int> dp(s.size(), -1);
        return f2(s, 0, dp);
    }

    static int f2(const vector<char>& s, int i, vector<int>& dp) {
        if (i == (int)s.size()) {
            return 1;
        }
        if (dp[i] != -1) {
            return dp[i];
        }
        int ans;
        if (s[i] == '0') {
            ans = 0;
        } else {
            ans = f2(s, i + 1, dp);
            if (i + 1 < (int)s.size() && ((s[i] - '0') * 10 + s[i + 1] - '0') <= 26) {
                ans += f2(s, i + 2, dp);
            }
        }
        dp[i] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int numDecodings3(string str) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        vector<int> dp(n + 1, 0);
        dp[n] = 1;
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] == '0') {
                dp[i] = 0;
            } else {
                dp[i] = dp[i + 1];
                if (i + 1 < (int)s.size() && ((s[i] - '0') * 10 + s[i + 1] - '0') <= 26) {
                    dp[i] += dp[i + 2];
                }
            }
        }
        return dp[0];
    }

    // 严格位置依赖的动态规划 + 空间压缩
    static int numDecodings4(string s) {
        int n = (int)s.size();
        // dp[i+1]
        int next = 1;
        // dp[i+2]
        int nextNext = 0;
        for (int i = n - 1, cur; i >= 0; i--) {
            if (s[i] == '0') {
                cur = 0;
            } else {
                cur = next;
                if (i + 1 < n && ((s[i] - '0') * 10 + s[i + 1] - '0') <= 26) {
                    cur += nextNext;
                }
            }
            nextNext = next;
            next = cur;
        }
        return next;
    }

};

#ifndef NO_MAIN
// 本地自测：输入一个数字串，输出解码方法数
int main() {
    string s;
    if (!(cin >> s)) return 0;
    cout << Code03_DecodeWays::numDecodings3(s) << '\n';
    return 0;
}
#endif