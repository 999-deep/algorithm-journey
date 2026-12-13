// ============================================================
// 第 068 集【必备】见识更多二维动态规划题目  ·  Code05_MinimumDeleteBecomeSubstring
// 题目：删除至少几个字符可以变成另一个字符串的子串
//   给两个字符串 s1、s2，返回 s1 至少删除多少个字符，能让剩下的串是 s2 的子串。
// 题目链接：本题原 java 无外链（对数器验证）
// 原文件  ：src/class068/Code05_MinimumDeleteBecomeSubstring.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MinimumDeleteBecomeSubstring.cpp -o Code05
// 说明    ：原 java 的 main 就是对数器，保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 删除至少几个字符可以变成另一个字符串的子串
// 给定两个字符串s1和s2
// 返回s1至少删除多少字符可以成为s2的子串
// 对数器验证
struct Code05_MinimumDeleteBecomeSubstring {

    // 暴力方法
    // 为了验证
    static int minDelete1(const string& s1, const string& s2) {
        vector<string> list;
        string path;
        f(s1, 0, path, list);
        // 排序 : 长度大的子序列先考虑
        // 因为如果长度大的子序列是s2的子串
        // 那么需要删掉的字符数量 = s1的长度 - s1子序列长度
        // 子序列长度越大，需要删掉的字符数量就越少
        // 所以长度大的子序列先考虑
        sort(list.begin(), list.end(), [](const string& a, const string& b) {
            return b.size() < a.size();
            });
        for (const string& str : list) {
            if (s2.find(str) != string::npos) {
                // 检查s2中，是否包含当前的s1子序列str
                return (int)s1.size() - (int)str.size();
            }
        }
        return (int)s1.size();
    }

    // 生成s1字符串的所有子序列串
    static void f(const string& s1, int i, string& path, vector<string>& list) {
        if (i == (int)s1.size()) {
            list.push_back(path);
        } else {
            // 不要 s1[i]
            f(s1, i + 1, path, list);
            // 要 s1[i]
            path.push_back(s1[i]);
            f(s1, i + 1, path, list);
            path.pop_back();
        }
    }

    // 正式方法，动态规划
    // 已经展示太多次从递归到动态规划了
    // 直接写动态规划吧
    // 也不做空间压缩了，因为千篇一律
    // 有兴趣的同学自己试试
    static int minDelete2(const string& str1, const string& str2) {
        const string& s1 = str1;
        const string& s2 = str2;
        int n = (int)s1.size();
        int m = (int)s2.size();
        // dp[len1][len2] :
        // s1[前缀长度为i]至少删除多少字符，可以变成s2[前缀长度为j]的任意后缀串
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) {
            dp[i][0] = i;
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = dp[i - 1][j] + 1;
                }
            }
        }
        int ans = INT_MAX;
        for (int j = 0; j <= m; j++) {
            ans = min(ans, dp[n][j]);
        }
        return ans;
    }

    // 为了验证
    // 生成长度为n，有v种字符的随机字符串
    static string randomString(mt19937& rng, int n, int v) {
        string ans(n, 'a');
        for (int i = 0; i < n; i++) {
            ans[i] = (char)('a' + (int)(rng() % (unsigned)v));
        }
        return ans;
    }

};

#ifndef NO_MAIN
// 为了验证
// 对数器
int main() {
    // 测试的数据量比较小
    // 那是因为数据量大了，暴力方法过不了
    // 但是这个数据量足够说明正式方法是正确的
    int n = 12;
    int v = 3;
    int testTime = 20000;
    mt19937 rng(68);
    cout << "测试开始" << '\n';
    for (int i = 0; i < testTime; i++) {
        int len1 = (int)(rng() % (unsigned)n) + 1;
        int len2 = (int)(rng() % (unsigned)n) + 1;
        string s1 = Code05_MinimumDeleteBecomeSubstring::randomString(rng, len1, v);
        string s2 = Code05_MinimumDeleteBecomeSubstring::randomString(rng, len2, v);
        int ans1 = Code05_MinimumDeleteBecomeSubstring::minDelete1(s1, s2);
        int ans2 = Code05_MinimumDeleteBecomeSubstring::minDelete2(s1, s2);
        if (ans1 != ans2) {
            cout << "出错了!" << '\n';
        }
    }
    cout << "测试结束" << '\n';
    return 0;
}
#endif