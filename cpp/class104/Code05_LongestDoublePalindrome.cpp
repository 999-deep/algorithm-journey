// ============================================================
// 第 104 集【扩展】 Manacher算法相关题目  ·  Code05_LongestDoublePalindrome
// 题目：最长双回文串长度（洛谷 P4555）
//   输入字符串 s，求 s 的最长双回文子串 t 的长度；
//   双回文子串就是可以分成两个回文串（两段都非空）的字符串，
//   比如 "aabb" 可以分成 "aa"、"bb"。
// 题目链接：https://www.luogu.com.cn/problem/P4555
// 原文件  ：src/class104/Code05_LongestDoublePalindrome.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_LongestDoublePalindrome.cpp -o Code05
// 说明    ：ACM 模式，提交时把 struct 名改成 Main（原 java 注释也这么写）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_LongestDoublePalindrome {

    static const int MAXN = 100002;

    inline static char ss[MAXN << 1];
    inline static int p[MAXN << 1];

    // left[j]：以加工串下标 j 为右边界（j 一定命中 '#'）的最长回文长度
    // right[j]：以加工串下标 j 为左边界（j 一定命中 '#'）的最长回文长度
    // 注意这两个名字在原 java 里就叫 left / right，C++ 里成员名会遮蔽 std::left / std::right，没问题
    inline static int left[MAXN << 1];
    inline static int right[MAXN << 1];

    inline static int n;

    static int compute(const string& s) {
        manacher(s);
        // 从左往右扫：i 为中心，i + p[i] 是它的回文右边界
        // j 是还没被覆盖到的 '#' 分界点，逐个填 left[j]
        for (int i = 0, j = 0; i < n; i++) {
            while (i + p[i] > j) {
                left[j] = j - i;
                j += 2;
            }
        }
        // 从右往左扫，同理填 right[]
        for (int i = n - 1, j = n - 1; i >= 0; i--) {
            while (i - p[i] < j) {
                right[j] = i - j;
                j -= 2;
            }
        }
        int ans = 0;
        // 在 '#' 处断开，左边取 left[i]、右边取 right[i]
        // i 从 2 开始、到 n-3 结束，保证两段都非空
        for (int i = 2; i <= n - 3; i += 2) {
            ans = std::max(ans, left[i] + right[i]);
        }
        return ans;
    }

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
// 原 java main：读一个串（一行），输出最长双回文子串长度
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    cout << Code05_LongestDoublePalindrome::compute(s) << "\n";
    return 0;
}
#endif