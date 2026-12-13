// ============================================================
// 第 043 集【必备】根据数据量猜解法的技巧-天字第一号重要技巧
//   ·  Code02_SuperPalindromesCPP1
// 题目：超级回文数的数目（C++ 版本一，对应 superpalindromesInRange1）
//   如果一个正整数自身是回文数，而且它也是一个回文数的平方，那么我们称这个数为超级回文数。
//   给定两个正整数 L 和 R（以字符串形式表示），返回 [L, R] 中的超级回文数的数目。
// 题目链接：https://leetcode.cn/problems/super-palindromes/
// 原文件  ：src/class043/Code02_SuperPalindromesCPP1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SuperPalindromesCPP1.cpp -o CPP1
// 说明    ：原 java 文件整个文件都是注释（课上给的、可直接提交的 C++ 代码），
//           这里把注释里的 class Solution 还原成可编译的 struct，逻辑一字未改；
//           提交 LeetCode 时把 struct 名 Code02_SuperPalindromesCPP1 改成 Solution。
//           如下实现是课上讲的 superpalindromesInRange1 方法的 C++ 版本，提交如下代码可以直接通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 提交 LeetCode 时把下面的 struct 名改成 Solution 即可
struct Code02_SuperPalindromesCPP1 {

public:
    static int superpalindromesInRange(const string& left, const string& right) {
        long long l = stoll(left);
        long long r = stoll(right);
        long long limit = static_cast<long long>(sqrt((double) r));
        long long seed = 1;
        long long num = 0;
        int ans = 0;
        do {
            num = evenEnlarge(seed);
            if (num <= limit && safeSquare(num) && check(num * num, l, r)) {
                ans++;
            }
            num = oddEnlarge(seed);
            if (num <= limit && safeSquare(num) && check(num * num, l, r)) {
                ans++;
            }
            seed++;
        } while (num < limit);

        return ans;
    }

private:
    static bool safeSquare(long long num) {
        return num <= static_cast<long long>(sqrt(numeric_limits<long long>::max()));
    }

    static long long evenEnlarge(long long seed) {
        long long ans = seed;
        while (seed != 0) {
            ans = ans * 10 + seed % 10;
            seed /= 10;
        }
        return ans;
    }

    static long long oddEnlarge(long long seed) {
        long long ans = seed;
        seed /= 10;
        while (seed != 0) {
            ans = ans * 10 + seed % 10;
            seed /= 10;
        }
        return ans;
    }

    static bool check(long long ans, long long l, long long r) {
        return ans >= l && ans <= r && isPalindrome(ans);
    }

    static bool isPalindrome(long long num) {
        long long offset = 1;
        while (num / offset >= 10) {
            offset *= 10;
        }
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
// 原 java 没有 main（LeetCode 模式）。这里补一个最小自测入口，不参与提交。
int main() {
    string l, r;
    while (cin >> l >> r) {
        cout << Code02_SuperPalindromesCPP1::superpalindromesInRange(l, r) << "\n";
    }
    return 0;
}
#endif