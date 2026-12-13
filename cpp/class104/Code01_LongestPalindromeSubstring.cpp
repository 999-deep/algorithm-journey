// ============================================================
// 第 104 集【扩展】 Manacher算法相关题目  ·  Code01_LongestPalindromeSubstring
// 题目：最长回文子串
//   找到字符串 s 中最长的回文子串并返回
// 题目链接：https://leetcode.cn/problems/longest-palindromic-substring/
// 原文件  ：src/class104/Code01_LongestPalindromeSubstring.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LongestPalindromeSubstring.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_LongestPalindromeSubstring {

    static const int MAXN = 1001;

    // 原 java：public static char[] ss = new char[MAXN << 1];
    //         public static int[]  p  = new int[MAXN << 1];
    inline static char ss[MAXN << 1];
    inline static int p[MAXN << 1];

    // 原 java 的三个静态变量：n（加工串长度）、max（最长回文长度）、end（答案在原串里的右边界）
    // 注意：这里刻意保留 max / end 这两个名字（Java 风格），C++ 里成员名会遮蔽 std::max / std::end，
    //      所以在成员函数里访问它们没有任何歧义，只有需要调 std::max 时才写全名。
    inline static int n, max, end;

    static string longestPalindrome(const string& s) {
        manacher(s);
        // 加工串的下标 i 在原串里对应 i / 2
        // 所以答案在原串里是 [end - max, end)
        return s.substr(end - max, max);
    }

    static void manacher(const string& str) {
        manacherss(str);
        max = end = 0;
        for (int i = 0, c = 0, r = 0, len; i < n; i++) {
            // 回文半径的初始下界：i 在回文右边界内就从对称位置抄过来
            len = r > i ? min(p[2 * c - i], r - i) : 1;
            while (i + len < n && i - len >= 0 && ss[i + len] == ss[i - len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            // len 是加工串里的半径，len - 1 才是原串里的回文长度
            // i + len - 1 是加工串里的右边界，再 / 2 就是原串的右开边界 end
            if (len > max) {
                max = len - 1;
                end = (i + len - 1) / 2;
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
// LeetCode 没有 main，这里补一个手测入口：读一个串，输出它的最长回文子串
int main() {
    string s;
    while (cin >> s) {
        cout << Code01_LongestPalindromeSubstring::longestPalindrome(s) << "\n";
    }
    return 0;
}
#endif