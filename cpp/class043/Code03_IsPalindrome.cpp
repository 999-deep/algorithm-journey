// ============================================================
// 第 043 集【必备】根据数据量猜解法的技巧-天字第一号重要技巧  ·  Code03_IsPalindrome
// 题目：回文数
//   判断一个整数是不是回文数。负数一律不是回文数（如 -121 从右往左读是 121-）。
// 题目链接：https://leetcode.cn/problems/palindrome-number/
// 原文件  ：src/class043/Code03_IsPalindrome.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_IsPalindrome.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把类名 Code03_IsPalindrome 改成 Solution，
//           方法名 isPalindrome 不变。
//           这是超级回文数里那个小函数，本身也是一道题；用 offset 从两头往中间收，
//           不转字符串、不反转整个数（反转会溢出）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 提交 LeetCode 时把下面的 struct 名 Code03_IsPalindrome 改成 Solution 即可
struct Code03_IsPalindrome {

    static bool isPalindrome(int num) {
        if (num < 0) {
            return false;
        }
        int offset = 1;
        // 注意这么写是为了防止溢出
        while (num / offset >= 10) {
            offset *= 10;
        }
        // 首尾判断
        while (num != 0) {
            if (num / offset != num % 10) {
                return false;
            }
            num = (num % offset) / 10;
            offset /= 100;
        }
        return true;
    }
};

#ifndef NO_MAIN
// 原 java 没有 main（LeetCode 模式）。这里补一个最小自测入口，不参与提交：
// 读整数直到 EOF，每个输出 true / false。
int main() {
    int x;
    while (cin >> x) {
        cout << (Code03_IsPalindrome::isPalindrome(x) ? "true" : "false") << "\n";
    }
    return 0;
}
#endif