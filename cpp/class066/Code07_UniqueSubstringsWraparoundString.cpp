// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code07_UniqueSubstringsWraparoundString
// 题目：环绕字符串中唯一的子字符串（LeetCode 467）
//   base 是 "abc...xyz" 无限环绕的串，求 s 中有多少不同非空子串也在 base 中出现。
// 题目链接：https://leetcode.cn/problems/unique-substrings-in-wraparound-string/
// 原文件  ：src/class066/Code07_UniqueSubstringsWraparoundString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_UniqueSubstringsWraparoundString.cpp -o Code07
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 环绕字符串中唯一的子字符串
// 定义字符串 base 为一个 "abcdefghijklmnopqrstuvwxyz" 无限环绕的字符串
// 所以 base 看起来是这样的：
// "..zabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcd.."
// 给你一个字符串 s ，请你统计并返回 s 中有多少 不同非空子串 也在 base 中出现
// 测试链接 : https://leetcode.cn/problems/unique-substrings-in-wraparound-string/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code07_UniqueSubstringsWraparoundString {

    // 时间复杂度O(n)，n是字符串s的长度，字符串base长度为正无穷
    static int findSubstringInWraproundString(string str) {
        int n = (int)str.size();
        vector<int> s(n, 0);
        // abcde...z -> 0, 1, 2, 3, 4....25
        for (int i = 0; i < n; i++) {
            s[i] = str[i] - 'a';
        }
        // dp[0] : s中必须以'a'的子串，最大延伸长度是多少，延伸一定要跟据base串的规则
        vector<int> dp(26, 0);
        // s : c d e....
        //     2 3 4
        dp[s[0]] = 1;
        for (int i = 1, cur, pre, len = 1; i < n; i++) {
            cur = s[i];
            pre = s[i - 1];
            // pre cur
            if ((pre == 25 && cur == 0) || pre + 1 == cur) {
                // (前一个字符是'z' && 当前字符是'a') || 前一个字符比当前字符的ascii码少1
                len++;
            } else {
                len = 1;
            }
            dp[cur] = max(dp[cur], len);
        }
        int ans = 0;
        for (int i = 0; i < 26; i++) {
            ans += dp[i];
        }
        return ans;
    }

};

#ifndef NO_MAIN
// 本地自测：输入字符串 s，输出不同非空子串个数
int main() {
    string s;
    if (!(cin >> s)) return 0;
    cout << Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString(s) << '\n';
    return 0;
}
#endif