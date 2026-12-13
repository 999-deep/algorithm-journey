// ============================================================
// 第 104 集【扩展】 Manacher算法相关题目  ·  Code02_NumberOfPalindromeSubstrings
// 题目：回文子串数量
//   返回字符串 s 的回文子串数量（相同内容但位置不同算多个）
// 题目链接：https://leetcode.cn/problems/palindromic-substrings/
// 原文件  ：src/class104/Code02_NumberOfPalindromeSubstrings.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NumberOfPalindromeSubstrings.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_NumberOfPalindromeSubstrings {

    static const int MAXN = 1001;

    inline static char ss[MAXN << 1];
    inline static int p[MAXN << 1];
    inline static int n;

    static int countSubstrings(const string& s) {
        manacher(s);
        int ans = 0;
        // 加工串里每个中心的半径 len 对应 (len / 2) 个回文子串
        // 奇数长度中心（偶数下标 '#'）和偶数长度中心（奇数下标 字符）都满足这个式子
        for (int i = 0; i < n; i++) {
            ans += p[i] / 2;
        }
        return ans;
    }

    // 这一份 manacher 不记录最大值，只把半径表 p[] 建出来
    static void manacher(const string& str) {
        manacherss(str);
        for (int i = 0, c = 0, r = 0, len; i < n; i++) {
            len = r > i ? min(p[2 * c - i], r - i) : 1;
            while (i + len < n && i - len >= 0 && ss[i + len] == ss[i - len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            p[i] = len;
        }
    }

    static void manacherss(const string& a) {
        n = (int)a.size() * 2 + 1;
        for (int i = 0, j = 0; i < n; i++) {
            ss[i] = (i & 1) == 0 ? '#' : a[j++];
        }
    }
};

#ifndef NO_MAIN
// LeetCode 没有 main，这里补一个手测入口：读一个串，输出回文子串数量
int main() {
    string s;
    while (cin >> s) {
        cout << Code02_NumberOfPalindromeSubstrings::countSubstrings(s) << "\n";
    }
    return 0;
}
#endif