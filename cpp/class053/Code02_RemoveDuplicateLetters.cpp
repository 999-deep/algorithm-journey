// ============================================================
// 第 053 集【必备】单调栈-下  ·  Code02_RemoveDuplicateLetters
// 题目：去除重复字母（Remove Duplicate Letters）
//   去掉字符串里重复出现的字母，每个字母只留一次，
//   不能打乱其他字符的相对位置，要求返回结果字典序最小。
// 题目链接：https://leetcode.cn/problems/remove-duplicate-letters/
// 原文件  ：src/class053/Code02_RemoveDuplicateLetters.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_RemoveDuplicateLetters.cpp -o Code02
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_RemoveDuplicateLetters {

    static const int MAXN = 26;

    // 每种字符词频
    inline static int cnts[MAXN] = {0};

    // 每种字符目前有没有进栈
    inline static bool enter[MAXN] = {false};

    // 单调栈
    inline static char stack[MAXN];
    inline static int r = 0;

    static string removeDuplicateLetters(string str) {
        r = 0;
        fill(cnts, cnts + MAXN, 0);
        fill(enter, enter + MAXN, false);
        for (char cha : str) {
            cnts[cha - 'a']++;
        }
        for (char cur : str) {
            // 从左往右依次遍历字符，a -> 0 b -> 1 ... z -> 25
            // cur -> cur - 'a'
            if (!enter[cur - 'a']) {
                while (r > 0 && stack[r - 1] > cur && cnts[stack[r - 1] - 'a'] > 0) {
                    enter[stack[r - 1] - 'a'] = false;
                    r--;
                }
                stack[r++] = cur;
                enter[cur - 'a'] = true;
            }
            cnts[cur - 'a']--;
        }
        return string(stack, stack + r);
    }
};

#ifndef NO_MAIN
// 本地自测：读一个只含小写字母的串，输出去重后的字典序最小答案
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    cout << Code02_RemoveDuplicateLetters::removeDuplicateLetters(s) << '\n';
    return 0;
}
#endif