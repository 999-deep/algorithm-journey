// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code08_DistinctSubsequencesII
// 题目：不同的子序列 II（LeetCode 940）
//   求 s 的不同非空子序列个数，答案对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/distinct-subsequences-ii/
// 原文件  ：src/class066/Code08_DistinctSubsequencesII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_DistinctSubsequencesII.cpp -o Code08
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 不同的子序列 II
// 给定一个字符串 s，计算 s 的 不同非空子序列 的个数
// 因为结果可能很大，答案对 1000000007 取模
// 字符串的 子序列 是经由原字符串删除一些（也可能不删除）
// 字符但不改变剩余字符相对位置的一个新字符串
// 例如，"ace" 是 "abcde" 的一个子序列，但 "aec" 不是
// 测试链接 : https://leetcode.cn/problems/distinct-subsequences-ii/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code08_DistinctSubsequencesII {

    // 时间复杂度O(n)，n是字符串s的长度
    static int distinctSubseqII(string s) {
        int mod = 1000000007;
        // 原 Java: s.toCharArray()
        vector<char> str(s.begin(), s.end());
        // cnt[c] : 以字符 c 结尾的不同非空子序列个数
        long long cnt[26] = { 0 };
        long long all = 1, newAdd;
        for (char x : str) {
            newAdd = (all - cnt[x - 'a'] + mod) % mod;
            cnt[x - 'a'] = (cnt[x - 'a'] + newAdd) % mod;
            all = (all + newAdd) % mod;
        }
        return (int)((all - 1 + mod) % mod);
    }

};

#ifndef NO_MAIN
// 本地自测：输入字符串 s，输出不同非空子序列个数（已取模）
int main() {
    string s;
    if (!(cin >> s)) return 0;
    cout << Code08_DistinctSubsequencesII::distinctSubseqII(s) << '\n';
    return 0;
}
#endif