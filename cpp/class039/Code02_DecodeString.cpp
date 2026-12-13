// ============================================================
// 第 039 集【必备】嵌套类问题的递归解题套路  ·  Code02_DecodeString
// 题目：含有嵌套的字符串解码（Decode String）
//   规则 k[encoded] 表示方括号里的 encoded 重复 k 次，可以任意嵌套；
//   输入保证合法，返回解码后的字符串。
// 题目链接：https://leetcode.cn/problems/decode-string/
// 原文件  ：src/class039/Code02_DecodeString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DecodeString.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DecodeString {

    inline static int where = 0;

    static string decodeString(const string& str) {
        where = 0;
        return f(str, 0);
    }

    // s[i....]开始计算，遇到字符串终止 或者 遇到 ] 停止
    // 返回 : 自己负责的这一段字符串的结果
    // 返回之间，更新全局变量where，为了上游函数知道从哪继续！
    static string f(const string& s, int i) {
        // 原 java 用 StringBuilder，C++ 直接拼 string
        string path;
        int cnt = 0;
        while (i < (int)s.size() && s[i] != ']') {
            if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z')) {
                path.push_back(s[i++]);
            } else if (s[i] >= '0' && s[i] <= '9') {
                cnt = cnt * 10 + s[i++] - '0';
            } else {
                // 遇到 [
                // cnt = 7 * ?
                path += get(cnt, f(s, i + 1));
                i = where + 1;
                cnt = 0;
            }
        }
        where = i;
        return path;
    }

    static string get(int cnt, const string& str) {
        string builder;
        for (int i = 0; i < cnt; i++) {
            builder += str;
        }
        return builder;
    }
};

#ifndef NO_MAIN
int main() {
    // 本地自测：读一行编码串，输出解码结果
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        cout << Code02_DecodeString::decodeString(line) << '\n';
    }
    return 0;
}
#endif