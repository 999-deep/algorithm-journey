// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code03_MinimumWindowSubstring
// 题目：最小覆盖子串（Minimum Window Substring）
//   在 s 中找涵盖 t 所有字符（含重复个数）的最短子串，不存在返回空串。
// 题目链接：https://leetcode.cn/problems/minimum-window-substring/
// 原文件  ：src/class049/Code03_MinimumWindowSubstring.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumWindowSubstring.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 Code03_MinimumWindowSubstring 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimumWindowSubstring {

    // 原方法，保留方法名和变量名
    static string minWindow(string str, string tar) {
        string s = str;
        string t = tar;
        // 每种字符的欠债情况
        // cnts[i] = 负数，代表字符i有负债
        // cnts[i] = 正数，代表字符i有盈余
        int cnts[256] = {0};
        for (char cha : t) {
            cnts[(unsigned char)cha]--;
        }
        // 最小覆盖子串的长度
        int len = INT_MAX;
        // 从哪个位置开头，发现的最小覆盖子串
        int start = 0;
        // 总债务
        int debt = (int)t.size();
        int n = (int)s.size();
        for (int l = 0, r = 0; r < n; r++) {
            // 窗口右边界向右，给出字符
            if (cnts[(unsigned char)s[r]]++ < 0) {
                debt--;
            }
            if (debt == 0) {
                // 窗口左边界向右，拿回字符
                while (cnts[(unsigned char)s[l]] > 0) {
                    cnts[(unsigned char)s[l++]]--;
                }
                // 以r位置结尾的达标窗口，更新答案
                if (r - l + 1 < len) {
                    len = r - l + 1;
                    start = l;
                }
            }
        }
        return len == INT_MAX ? "" : str.substr(start, len);
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 s 和 t（都不含空格）
    string s, t;
    if (!(cin >> s >> t)) return 0;
    string ans = Code03_MinimumWindowSubstring::minWindow(s, t);
    cout << (ans.empty() ? string("") : ans) << '\n';
    return 0;
}
#endif