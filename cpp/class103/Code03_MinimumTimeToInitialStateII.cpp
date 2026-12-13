// ============================================================
// 第 103 集【扩展】 Manacher算法、扩展KMP  ·  Code03_MinimumTimeToInitialStateII
// 题目：将单词恢复初始状态所需的最短时间 II
//   给你一个下标从 0 开始的字符串 word 和一个整数 k。
//   每一秒必须：移除 word 的前 k 个字符，在末尾添加 k 个任意字符
//   （添加的字符不必和移除的字符相同）。返回把 word 恢复到初始状态的最短时间，
//   该时间必须大于零。
// 题目链接：https://leetcode.cn/problems/minimum-time-to-revert-word-to-initial-state-ii/
// 原文件  ：src/class103/Code03_MinimumTimeToInitialStateII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumTimeToInitialStateII.cpp -o Code03
// 注意    ：这是 LeetCode 模式，提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimumTimeToInitialStateII {

    // leetcode增加了数据量
    // 所以把这个值改成10^6规模
    static const int MAXN = 1000001;

    inline static int z[MAXN];

    static int minimumTimeToInitialState(const string& word, int k) {
        int n = (int) word.size();
        zArray(word, n);
        // 第 t 秒之后剩下的串是 word[t*k .. n-1]，
        // 它能恢复成初始状态 <=> 它等于 word 的长度 n-t*k 的前缀
        for (int i = k; i < n; i += k) {
            if (z[i] == n - i) {
                return i / k;
            }
        }
        // 一次都匹配不上，就只能等整个串被换光，向上取整
        return (n + k - 1) / k;
    }

    static void zArray(const string& s, int n) {
        z[0] = n;
        for (int i = 1, c = 1, r = 1, len; i < n; i++) {
            len = r > i ? min(r - i, z[i - c]) : 0;
            while (i + len < n && s[i + len] == s[len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            z[i] = len;
        }
    }

};

// 本文件是 LeetCode 模式（原 java 没有 main）。
// 为了能单独编译验证，这里补了一个手测 main（#ifndef NO_MAIN 包住）：
// 读入 word 和 k，输出答案。提交 LeetCode 时删掉 main、把类名改成 Solution。
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string word;
    int k;
    if (!(cin >> word)) {
        return 0;
    }
    if (!(cin >> k)) {
        return 0;
    }
    cout << Code03_MinimumTimeToInitialStateII::minimumTimeToInitialState(word, k) << "\n";
    return 0;
}
#endif