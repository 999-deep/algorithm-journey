// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code05_ReplaceTheSubstringForBalancedString
// 题目：替换子串得到平衡字符串
//   只含 QWER、长度为 n 的字符串，四种字符各出现 n/4 次即平衡；
//   问最少替换多长的子串能让它平衡（自身平衡返回 0）。
// 题目链接：https://leetcode.cn/problems/replace-the-substring-for-balanced-string/
// 原文件  ：src/class049/Code05_ReplaceTheSubstringForBalancedString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ReplaceTheSubstringForBalancedString.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 Code05_ReplaceTheSubstringForBalancedString 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ReplaceTheSubstringForBalancedString {

    // 原方法，保留方法名和变量名
    static int balancedString(string str) {
        int n = (int)str.size();
        vector<int> s(n);
        int cnts[4] = {0};
        for (int i = 0; i < n; i++) {
            char c = str[i];
            s[i] = c == 'W' ? 1 : (c == 'E' ? 2 : (c == 'R' ? 3 : 0));
            cnts[s[i]]++;
        }
        int debt = 0;
        for (int i = 0; i < 4; i++) {
            if (cnts[i] < n / 4) {
                cnts[i] = 0;
            } else {
                cnts[i] = n / 4 - cnts[i];
                debt -= cnts[i];
            }
        }
        if (debt == 0) {
            return 0;
        }
        int ans = INT_MAX;
        for (int l = 0, r = 0; r < n; r++) {
            if (cnts[s[r]]++ < 0) {
                debt--;
            }
            if (debt == 0) {
                while (cnts[s[l]] > 0) {
                    cnts[s[l++]]--;
                }
                ans = min(ans, r - l + 1);
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读一个只含 QWER 的字符串
    string s;
    if (!(cin >> s)) return 0;
    cout << Code05_ReplaceTheSubstringForBalancedString::balancedString(s) << '\n';
    return 0;
}
#endif