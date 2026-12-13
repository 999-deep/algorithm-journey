// ============================================================
// 第 094 集【必备】贪心经典题目专题6  ·  Code02_LargestPalindromicNumber
// 题目：最大回文数字（LeetCode 2384）
//   给一个只由 0~9 组成的字符串 num，用其中（可以不用完）的数字重新排列，
//   拼出最大的回文整数，以字符串返回，不含前导零，至少用一位数字。
// 题目链接：https://leetcode.cn/problems/largest-palindromic-number/
// 原文件  ：src/class094/Code02_LargestPalindromicNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LargestPalindromicNumber.cpp -o Code02
// ============================================================
// 【提交格式】LeetCode 模式：提交时把类名 Code02_LargestPalindromicNumber 改成 Solution。
//   本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名。
// 【思路】回文数由「左半边 + 可选的中点 + 左半边的逆序」构成，要让数值最大：
//   1) 先从 '9' 往 '1' 扫，每种数字取 cnt/2 个放进左半边（左半边必须大数字在前）；
//      顺手记下最大的、出现奇数次的数字当候选中点。
//   2) 如果 '1'~'9' 一个都凑不出成对的（leftSize == 0）：
//      没有任何 1~9 出现过 → 只能返回 "0"；
//      否则返回那个最大的单次数字（mid）。
//   3) 左半边已经建立，才能把 '0' 成对塞到左半边末尾（否则会有前导零）。
//      此时若还没有中点且 0 的个数是奇数，就把 '0' 当中间那一位。
//   4) 左半边逆序拷贝成右半边。
// 【C++ 移植要点】Java 用 char[] 打表 + new String(ans, 0, len)，C++ 用
//   std::string 的 assign 区间构造；cnts 下标直接用 '0'~'9' 的 ASCII
//   （48~57），所以数组开 58 即可，与 Java 完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LargestPalindromicNumber {

    static string largestPalindromic(string num) {
        int n = (int)num.length();
        // '0' ~ '9'字符对应整数为48 ~ 57
        int cnts[58] = {0};
        for (char a : num) {
            cnts[(int)a]++;
        }
        string ans(n, '\0');
        int leftSize = 0;
        char mid = 0;
        for (char i = '9'; i >= '1'; i--) {
            if ((cnts[(int)i] & 1) == 1 && mid == 0) {
                mid = i;
            }
            for (int j = cnts[(int)i] / 2; j > 0; j--) {
                ans[leftSize++] = i;
            }
        }
        if (leftSize == 0) { // '1'~'9'每一种字符出现次数 <= 1
            if (mid == 0) { // '1'~'9'每一种字符出现次数 == 0
                return "0";
            } else { // '1'~'9'有若干字符出现次数 == 1，其中最大的字符是mid
                return string(1, mid);
            }
        }
        // '1'~'9'有若干字符出现次数 >= 2，左部分已经建立，再考虑把'0'字符填进来
        for (int j = cnts['0'] / 2; j > 0; j--) {
            ans[leftSize++] = '0';
        }
        int len = leftSize;
        // 把中点安插进去
        if (mid == 0 && (cnts['0'] & 1) == 1) {
            mid = '0';
        }
        if (mid != 0) {
            ans[len++] = mid;
        }
        // 左部分逆序拷贝给右部分
        for (int i = leftSize - 1; i >= 0; i--) {
            ans[len++] = ans[i];
        }
        return ans.substr(0, len);
    }
};

#ifndef NO_MAIN
// 本地自测入口（LeetCode 原题没有 main）：读一个数字串，输出最大回文数字
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string num;
    if (!(cin >> num)) {
        return 0;
    }
    cout << Code02_LargestPalindromicNumber::largestPalindromic(num) << "\n";
    return 0;
}
#endif