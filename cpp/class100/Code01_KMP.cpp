// ============================================================
// 第 100 集【扩展】KMP算法原理和代码详解  ·  Code01_KMP
// 题目：找出字符串中第一个匹配项的下标（LeetCode 28）
//   s1 是主串，s2 是模式串，返回 s2 在 s1 中第一次出现的起始下标，不存在返回 -1。
//   要求 O(n + m)：靠 next 数组记录「模式串每个前缀的最长真前后缀长度」，
//   失配时 y 跳到 next[y] 而不是回到 0，主串指针 x 永不回退。
// 题目链接：https://leetcode.cn/problems/find-the-index-of-the-first-occurrence-in-a-string/
// 原文件  ：src/class100/Code01_KMP.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_KMP.cpp -o Code01
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_KMP {

    // 原方法签名 strStr(String s1, String s2)
    static int strStr(const string &s1, const string &s2) {
        // return s1.indexOf(s2);
        return kmp(s1, s2);
    }

    // KMP算法
    // 原 java 是 kmp(char[] s1, char[] s2)，C++ 用 const string& 承载同一份字符序列，
    // 字符下标语义完全一致（s1[x] / s2[y] 都是单字符比较）。
    static int kmp(const string &s1, const string &s2) {
        // s1中当前比对的位置是x
        // s2中当前比对的位置是y
        int n = (int)s1.size(), m = (int)s2.size(), x = 0, y = 0;
        // 原版没有处理空模式串（LeetCode 保证 needle.length >= 1，所以没暴露），
        // 但 nextArray 里 m == 1 才返回 {-1}，m == 0 会去写 next[1] 越界。
        // 这里补一句保护：空模式串按「在下标 0 处匹配」返回 0。
        if (m == 0) {
            return 0;
        }
        // O(m)
        vector<int> next = nextArray(s2, m);
        // O(n)
        while (x < n && y < m) {
            if (s1[x] == s2[y]) {
                x++;
                y++;
            } else if (y == 0) {
                x++;
            } else {
                y = next[y];
            }
        }
        return y == m ? x - y : -1;
    }

    // 得到next数组
    // next[i] = s2[0..i-1] 这个前缀的最长「真前缀 == 真后缀」长度；
    // next[0] = -1 是人为哨兵，next[1] = 0。
    static vector<int> nextArray(const string &s, int m) {
        if (m == 1) {
            return vector<int>{-1};
        }
        vector<int> next(m);
        next[0] = -1;
        next[1] = 0;
        // i表示当前要求next值的位置
        // cn表示当前要和前一个字符比对的下标
        int i = 2, cn = 0;
        while (i < m) {
            if (s[i - 1] == s[cn]) {
                next[i++] = ++cn;
            } else if (cn > 0) {
                cn = next[cn];
            } else {
                next[i++] = 0;
            }
        }
        return next;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 没有 main（LeetCode 模式），补一个手测入口
    cout << Code01_KMP::strStr("sadbutsad", "sad") << "\n";      // 0
    cout << Code01_KMP::strStr("leetcode", "leeto") << "\n";     // -1
    cout << Code01_KMP::strStr("aabaabaaf", "aabaaf") << "\n";   // 3
    cout << Code01_KMP::strStr("aaaaa", "bba") << "\n";          // -1
    return 0;
}
#endif