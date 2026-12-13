// ============================================================
// 第 084 集【必备】数位 dp - 上  ·  Code04_NumbersWithRepeatedDigits
// 题目：至少有 1 位重复的数字个数（LeetCode 1012）
//   给定正整数 n，返回在 [1, n] 范围内至少有 1 位重复数字的正整数个数。
// 题目链接：https://leetcode.cn/problems/numbers-with-repeated-digits/
// 原文件  ：src/class084/Code04_NumbersWithRepeatedDigits.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_NumbersWithRepeatedDigits.cpp -o Code04dup
// 提交 LeetCode 时把结构体名 Code04_NumbersWithRepeatedDigits 改成 Solution。
// 说明：numDupDigitsAtMostN = n - countSpecialNumbers(n)，
//       而 countSpecialNumbers 与 Code04_CountSpecialIntegers 是同一份逻辑（原 Java 就是复制过来的），
//       这里按原样保留，不在两个文件之间做复用。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_NumbersWithRepeatedDigits {

    static int numDupDigitsAtMostN(int n) {
        return n - countSpecialNumbers(n);
    }

    static int countSpecialNumbers(int n) {
        int len = 1;
        int offset = 1;
        int tmp = n / 10;
        while (tmp > 0) {
            len++;
            offset *= 10;
            tmp /= 10;
        }
        vector<int> cnt(len);
        cnt[0] = 1;
        for (int i = 1, k = 10 - len + 1; i < len; i++, k++) {
            cnt[i] = cnt[i - 1] * k;
        }
        int ans = 0;
        if (len >= 2) {
            ans = 9;
            for (int i = 2, a = 9, b = 9; i < len; i++, b--) {
                a *= b;
                ans += a;
            }
        }
        int first = n / offset;
        ans += (first - 1) * cnt[len - 1];
        ans += f(cnt, n, len - 1, offset / 10, 1 << first);
        return ans;
    }

    static int f(vector<int>& cnt, int num, int len, int offset, int status) {
        if (len == 0) {
            return 1;
        }
        int ans = 0;
        int first = (num / offset) % 10;
        for (int cur = 0; cur < first; cur++) {
            if ((status & (1 << cur)) == 0) {
                ans += cnt[len - 1];
            }
        }
        if ((status & (1 << first)) == 0) {
            ans += f(cnt, num, len - 1, offset / 10, status | (1 << first));
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        cout << Code04_NumbersWithRepeatedDigits::numDupDigitsAtMostN(n) << "\n";
    }
    return 0;
}
#endif