// ============================================================
// 第 084 集【必备】数位 dp - 上  ·  Code01_CountNumbersWithUniqueDigits
// 题目：统计各位数字都不同的数字个数（LeetCode 357）
//   给你一个整数 n，代表十进制数字最多有 n 位；
//   如果某个数字每一位都不同，那么这个数字叫做有效数字；
//   返回有效数字的个数，不统计负数范围。
// 题目链接：https://leetcode.cn/problems/count-numbers-with-unique-digits/
// 原文件  ：src/class084/Code01_CountNumbersWithUniqueDigits.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CountNumbersWithUniqueDigits.cpp -o Code01
// 提交 LeetCode 时把结构体名 Code01_CountNumbersWithUniqueDigits 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CountNumbersWithUniqueDigits {

    static int countNumbersWithUniqueDigits(int n) {
        if (n == 0) {
            return 1;
        }
        int ans = 10;
        // 1 : 10
        // 2 : 9 * 9
        // 3 : 9 * 9 * 8
        // 4 : 9 * 9 * 8 * 7
        // ...都累加起来...
        for (int s = 9, i = 9, k = 2; k <= n; i--, k++) {
            s *= i;
            ans += s;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        cout << Code01_CountNumbersWithUniqueDigits::countNumbersWithUniqueDigits(n) << "\n";
    }
    return 0;
}
#endif