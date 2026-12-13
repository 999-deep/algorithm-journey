// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code07_LongestSubstringWithAtLeastKRepeating
// 题目：至少有 K 个重复字符的最长子串
//   找 s 的最长子串，使其中每个字符出现次数都不少于 k，不存在返回 0。
// 题目链接：https://leetcode.cn/problems/longest-substring-with-at-least-k-repeating-characters/
// 原文件  ：src/class049/Code07_LongestSubstringWithAtLeastKRepeating.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_LongestSubstringWithAtLeastKRepeating.cpp -o Code07
// 说明    ：LeetCode 模式，提交时把 Code07_LongestSubstringWithAtLeastKRepeating 改成 Solution。
//           外层枚举「窗口必须恰好含 require 种字符」，把「每种 >= k 次」变成可滑动窗口。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_LongestSubstringWithAtLeastKRepeating {

    // 原方法，保留方法名和变量名
    static int longestSubstring(string str, int k) {
        string s = str;
        int n = (int)s.size();
        int cnts[256] = {0};
        int ans = 0;
        // 每次要求子串必须含有require种字符，每种字符都必须>=k次，这样的最长子串是多长
        for (int require = 1; require <= 26; require++) {
            // 原 java: Arrays.fill(cnts, 0)
            fill(cnts, cnts + 256, 0);
            // collect : 窗口中一共收集到的种类数
            // satisfy : 窗口中达标的种类数(次数>=k)
            for (int l = 0, r = 0, collect = 0, satisfy = 0; r < n; r++) {
                unsigned char c = (unsigned char)s[r];
                cnts[c]++;
                if (cnts[c] == 1) {
                    collect++;
                }
                if (cnts[c] == k) {
                    satisfy++;
                }
                // l....r 种类超了！
                // l位置的字符，窗口中吐出来！
                while (collect > require) {
                    unsigned char d = (unsigned char)s[l];
                    if (cnts[d] == 1) {
                        collect--;
                    }
                    if (cnts[d] == k) {
                        satisfy--;
                    }
                    cnts[d]--;
                    l++;
                }
                // l.....r : 子串以r位置的字符结尾，且种类数不超的，最大长度！
                if (satisfy == require) {
                    ans = max(ans, r - l + 1);
                }
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读一个字符串和整数 k
    string s;
    int k;
    if (!(cin >> s >> k)) return 0;
    cout << Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s, k) << '\n';
    return 0;
}
#endif