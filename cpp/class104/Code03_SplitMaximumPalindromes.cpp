// ============================================================
// 第 104 集【扩展】 Manacher算法相关题目  ·  Code03_SplitMaximumPalindromes
// 题目：不重叠回文子串的最多数目
//   给定字符串 str 和正数 k，可以随意把 str 切成多个子串，
//   要求挑出的回文子串长度 >= k 且彼此不重合，返回最多的个数。
// 题目链接：https://leetcode.cn/problems/maximum-number-of-non-overlapping-palindrome-substrings/
// 原文件  ：src/class104/Code03_SplitMaximumPalindromes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SplitMaximumPalindromes.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_SplitMaximumPalindromes {

    static const int MAXN = 2001;

    inline static char ss[MAXN << 1];
    inline static int p[MAXN << 1];
    inline static int n;

    // 时间复杂度O(n)
    // 贪心：每次找「结束位置最靠前」的、长度 >= k 的回文串，
    // 拿走它，再从它右边继续找。这就是区间调度的贪心。
    static int maxPalindromes(const string& str, int k) {
        manacherss(str);
        int ans = 0;
        int next = 0;
        while ((next = find(next, k)) != -1) {
            ans++;
        }
        return ans;
    }

    static void manacherss(const string& a) {
        n = (int)a.size() * 2 + 1;
        for (int i = 0, j = 0; i < n; i++) {
            ss[i] = (i & 1) == 0 ? '#' : a[j++];
        }
    }

    // 扩展串ss从l位置开始往右寻找回文，且ss[l]一定是'#'
    // 一旦有某个中心的回文半径>k，马上返回最右下标
    // 表示找到了距离l最近且长度>=k的回文串
    // 返回的这个最右下标一定要命中'#'
    // 如果没有命中返回(最右下标+1)，让其一定命中'#'
    // 如果不存在距离l最近且长度>=k的回文串，返回-1
    static int find(int l, int k) {
        for (int i = l, c = l, r = l, len; i < n; i++) {
            len = r > i ? min(p[2 * c - i], r - i) : 1;
            // 注意这里的下界是 l 而不是 0：左边已经用掉的区域不能再扩
            while (i + len < n && i - len >= l && ss[i + len] == ss[i - len]) {
                if (++len > k) {
                    // 半径超过 k 说明长度够了（长度 k 或 k+1 的回文一定存在）
                    // 回文右边界落在 i+k，若它不是 '#' 就往右挪一格凑到 '#'
                    return i + k + (ss[i + k] != '#' ? 1 : 0);
                }
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            p[i] = len;
        }
        return -1;
    }
};

#ifndef NO_MAIN
// LeetCode 没有 main，这里补一个手测入口：读 "串 k"，输出最多划分数
int main() {
    string s;
    int k;
    while (cin >> s >> k) {
        cout << Code03_SplitMaximumPalindromes::maxPalindromes(s, k) << "\n";
    }
    return 0;
}
#endif