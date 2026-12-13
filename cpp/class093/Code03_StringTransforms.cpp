// ============================================================
// 第 093 集【必备】贪心经典题目专题5  ·  Code03_StringTransforms
// 题目：字符串转化（String Transforms Into Another String）
//   两个等长字符串 str1、str2。每次操作可以把 str1 中出现的
//   所有相同字母一起换成另一个小写字母，可以操作 0 次或多次，
//   问 str1 能否变成 str2。
// 题目链接：https://leetcode.cn/problems/string-transforms-into-another-string/
//           https://www.lintcode.com/problem/3869
// 原文件  ：src/class093/Code03_StringTransforms.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_StringTransforms.cpp -o Code03
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code03_StringTransforms 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_StringTransforms {

    static bool canConvert(const string& str1, const string& str2) {
        if (str1 == str2) {
            return true;
        }
        // map[x] : str2中字符x的词频
        int map[26] = {0};
        // kinds : str2中字符的种类数
        int kinds = 0;
        for (int i = 0; i < (int)str2.size(); i++) {
            if (map[str2[i] - 'a']++ == 0) {
                kinds++;
            }
        }
        if (kinds == 26) {
            return false;
        }
        // Arrays.fill(map, -1);
        // map[x] = y : str1中的字符x上次出现在str1中的y位置
        for (int i = 0; i < 26; i++) {
            map[i] = -1;
        }
        for (int i = 0, cur; i < (int)str1.size(); i++) {
            cur = str1[i] - 'a';
            if (map[cur] != -1 && str2[map[cur]] != str2[i]) {
                return false;
            }
            map[cur] = i;
        }
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    string str1, str2;
    while (cin >> str1 >> str2) {
        cout << (Code03_StringTransforms::canConvert(str1, str2) ? "true" : "false") << "\n";
    }
    return 0;
}
#endif