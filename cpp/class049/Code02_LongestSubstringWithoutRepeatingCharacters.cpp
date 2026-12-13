// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code02_LongestSubstringWithoutRepeatingCharacters
// 题目：无重复字符的最长子串
//   给定字符串 s，找出不含重复字符的最长子串的长度。
// 题目链接：https://leetcode.cn/problems/longest-substring-without-repeating-characters/
// 原文件  ：src/class049/Code02_LongestSubstringWithoutRepeatingCharacters.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LongestSubstringWithoutRepeatingCharacters.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 Code02_LongestSubstringWithoutRepeatingCharacters 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LongestSubstringWithoutRepeatingCharacters {

    // 原方法，保留方法名和变量名
    static int lengthOfLongestSubstring(string str) {
        string s = str;
        int n = (int)s.size();
        // char -> int -> 0 ~ 255
        // 每一种字符上次出现的位置
        int last[256];
        // 所有字符都没有上次出现的位置
        memset(last, -1, sizeof(last));
        // 不含有重复字符的 最长子串 的长度
        int ans = 0;
        for (int l = 0, r = 0; r < n; r++) {
            // 原 java 的 char 是 16 位，但 last 只有 256 槽，按字节取下标（ASCII 范围内等价）
            unsigned char c = (unsigned char)s[r];
            l = max(l, last[c] + 1);
            ans = max(ans, r - l + 1);
            // 更新当前字符上一次出现的位置
            last[c] = r;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读一个不含空格的字符串
    string s;
    if (!(cin >> s)) return 0;
    cout << Code02_LongestSubstringWithoutRepeatingCharacters::lengthOfLongestSubstring(s) << '\n';
    return 0;
}
#endif