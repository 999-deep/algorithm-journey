// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code07_EvenCountsLongestSubarray
// 题目：每个元音包含偶数次的最长子字符串
//   a/e/i/o/u 五个元音在子串中都出现偶数次，求最长子串长度。
// 题目链接：https://leetcode.cn/problems/find-the-longest-substring-containing-vowels-in-even-counts/
// 原文件  ：src/class046/Code07_EvenCountsLongestSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_EvenCountsLongestSubarray.cpp -o Code07
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 每个元音包含偶数次的最长子字符串
// 给你一个字符串 s ，请你返回满足以下条件的最长子字符串的长度
// 每个元音字母，即 'a'，'e'，'i'，'o'，'u'
// 在子字符串中都恰好出现了偶数次。
struct Code07_EvenCountsLongestSubarray {

    static int findTheLongestSubstring(string s) {
        int n = s.size();
        // 只有5个元音字符，状态就5位
        int map[32];
        // map[0...31] = -2
        // map[01100] = -2, 这个状态之前没出现过
        for (int i = 0; i < 32; i++) {
            map[i] = -2;
        }
        map[0] = -1;
        int ans = 0;
        for (int i = 0, status = 0, m; i < n; i++) {
            // status : 0....i-1字符串上，aeiou的奇偶性
            // s[i] = 当前字符
            // 情况1 : 当前字符不是元音，status不变
            // 情况2 : 当前字符是元音，a~u(0~4)，修改相应的状态
            m = move(s[i]);
            if (m != -1) {
                status ^= 1 << m;
            }
            // status:  0....i字符串上，aeiou的奇偶性
            // 同样的状态，之前最早出现在哪
            if (map[status] != -2) {
                ans = max(ans, i - map[status]);
            } else {
                map[status] = i;
            }
        }
        return ans;
    }

    // 注意：方法名 move 会遮蔽 std::move（类作用域优先于命名空间作用域），
    //      这里在成员函数里直接写 move(...) 调用的就是下面这个 move，和原 java 一致
    static int move(char cha) {
        switch (cha) {
            case 'a': return 0;
            case 'e': return 1;
            case 'i': return 2;
            case 'o': return 3;
            case 'u': return 4;
            default: return -1;
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 没有 main（LeetCode 接口题），这里补一个最小演示
    cout << "findTheLongestSubstring(\"eleetminicoworoep\") = "
         << Code07_EvenCountsLongestSubarray::findTheLongestSubstring("eleetminicoworoep")
         << " （期望 13）" << endl;
    cout << "findTheLongestSubstring(\"leetcodeisgreat\") = "
         << Code07_EvenCountsLongestSubarray::findTheLongestSubstring("leetcodeisgreat")
         << " （期望 5）" << endl;
    cout << "findTheLongestSubstring(\"bcbcbc\") = "
         << Code07_EvenCountsLongestSubarray::findTheLongestSubstring("bcbcbc")
         << " （期望 6）" << endl;
    return 0;
}
#endif