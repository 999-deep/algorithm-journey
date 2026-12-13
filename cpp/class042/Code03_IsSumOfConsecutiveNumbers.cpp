// ============================================================
// 第 042 集【必备】对数器打表找规律的技巧  ·  Code03_IsSumOfConsecutiveNumbers
// 题目：判断一个数是否是若干（数量 > 1）连续正整数的和
//   如 9 = 4+5 = 2+3+4，返回 true；4 只能拆成 4，返回 false。
// 题目链接：课上例题，无在线测试
// 原文件  ：src/class042/Code03_IsSumOfConsecutiveNumbers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_IsSumOfConsecutiveNumbers.cpp -o Code03
// ============================================================
// 判断一个数字是否是若干数量(数量>1)的连续正整数的和
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_IsSumOfConsecutiveNumbers {

    // 暴力版：枚举起点 start，往后一直加到 num 或超了为止
    static bool is1(int num) {
        for (int start = 1, sum; start <= num; start++) {
            sum = start;
            for (int j = start + 1; j <= num; j++) {
                if (sum + j > num) {
                    break;
                }
                if (sum + j == num) {
                    return true;
                }
                sum += j;
            }
        }
        return false;
    }

    // 打表看出来的规律：不是 2 的幂，就能拆成至少两个连续正整数的和
    static bool is2(int num) {
        return (num & (num - 1)) != 0;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main：1..199 打表，T 表示能拆
    for (int num = 1; num < 200; num++) {
        cout << num << " : " << (Code03_IsSumOfConsecutiveNumbers::is1(num) ? "T" : "F") << '\n';
    }
    return 0;
}
#endif