// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  Code03_Near2power
// 题目：大于等于 n 的最小的 2 的幂
//   已知 n 非负，返回 >= n 的最小的 2 的某次方；
//   若 int 范围内不存在这样的数（即需要 2^31），返回整数最小值。
// 题目链接：（无外链，课程自编题，原 java 自带 main 打印 near2power(100)）
// 原文件  ：src/class031/Code03_Near2power.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Near2power.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 已知n是非负数
// 返回大于等于n的最小的2某次方
// 如果int范围内不存在这样的数，返回整数最小值
struct Code03_Near2power {

    static int near2power(int n) {
        if (n <= 0) {
            return 1;
        }
        // Java 里 n 是 int，>>> 是逻辑右移；这里 n 非负，位模式最高位为 0，
        // 用 uint32_t 承接可以完整复刻 Java 的位运算语义，也避开 n + 1 的
        // 有符号溢出（n 取 INT_MAX 时会得到 2^31，超出 int 正数范围）。
        uint32_t x = static_cast<uint32_t>(n);
        x--;
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        x++;
        // 2^31 装不进 int，按题目约定返回整数最小值
        return x == 0x80000000u ? INT_MIN : static_cast<int>(x);
    }
};

#ifndef NO_MAIN
int main() {
    int number = 100;
    cout << Code03_Near2power::near2power(number) << endl;
    return 0;
}
#endif