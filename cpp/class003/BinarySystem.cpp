// ============================================================
// 第 003 集【入门】二进制和位运算  ·  BinarySystem
// 题目：二进制与位运算演示（课程演示程序，不是一道评测题）
//   打印 int 的 32 位（高位在左、低位在右）二进制状态，并演示
//   ~/相反数、| & ^、<< >> >>>、以及 | & 与 || && 求值差异。
// 题目链接：无（对应 PPT：算法讲解003【入门】二进制和位运算）
// 原文件  ：src/class003/BinarySystem.java
// 编译    ：g++ -std=c++17 -O2 -Wall BinarySystem.cpp -o BinarySystem
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 本文件的实现是用int来举例的
// 对于long类型完全同理
// 不过要注意，如果是long类型的数字num，有64位
// num & (1 << 48)，这种写法不对
// 因为1是一个int类型，只有32位，所以(1 << 48)早就溢出了，所以无意义
// 应该写成 : num & (1L << 48)
//
// C++ 移植：long 在 Windows(LLP64) 上也是 32 位，对应 Java long 的 64 位
// 应该写成 int64_t / long long，掩码写 (1LL << 48)。下面仍按题目只演示 int。

// 保留原 Java 类名
struct BinarySystem {

    // 打印一个int类型的数字，32位进制的状态
    // 左侧是高位，右侧是低位
    static void printBinary(int num) {
        for (int i = 31; i >= 0; i--) {
            // 下面这句写法，可以改成 :
            // System.out.print((a & (1 << i)) != 0 ? "1" : "0");
            // 但不可以改成 :
            // System.out.print((a & (1 << i)) == 1 ? "1" : "0");
            // 因为a如果第i位有1，那么(a & (1 << i))是2的i次方，而不一定是1
            // 比如，a = 0010011
            // a的第0位是1，第1位是1，第4位是1
            // (a & (1<<4)) == 16（不是1），说明a的第4位是1状态
            //
            // C++ 移植：Java 的 (1 << 31) 会得到负数（溢出回绕），C++ 里 int 左移
            // 到符号位属于未定义行为，所以这里改用无符号掩码 (1u << i)；
            // 用「是否为 0」判定的语义和原版完全一致。
            cout << ((((uint32_t)num & (1u << i)) == 0) ? "0" : "1");
        }
        cout << endl;
    }

    static bool returnTrue() {
        cout << "进入了returnTrue函数" << endl;
        return true;
    }

    static bool returnFalse() {
        cout << "进入了returnFalse函数" << endl;
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    // 非负数
    int a = 78;
    cout << a << endl;
    BinarySystem::printBinary(a);
    cout << "===a===" << endl;
    // 负数
    int b = -6;
    cout << b << endl;
    BinarySystem::printBinary(b);
    cout << "===b===" << endl;
    // 直接写二进制的形式定义变量
    int c = 0b1001110;
    cout << c << endl;
    BinarySystem::printBinary(c);
    cout << "===c===" << endl;
    // 直接写十六进制的形式定义变量
    // 0100 -> 4
    // 1110 -> e
    // 0x4e -> 01001110
    int d = 0x4e;
    cout << d << endl;
    BinarySystem::printBinary(d);
    cout << "===d===" << endl;
    // ~、相反数
    cout << a << endl;
    BinarySystem::printBinary(a);
    BinarySystem::printBinary(~a);
    int e = ~a + 1;
    cout << e << endl;
    BinarySystem::printBinary(e);
    cout << "===e===" << endl;
    // int、long的最小值，取相反数、绝对值，都是自己
    int f = INT_MIN;
    cout << f << endl;
    BinarySystem::printBinary(f);
    // C++ 移植：Java 的 -f（f = MIN_VALUE）会溢出回绕成自己，C++ 里 -INT_MIN
    // 是有符号溢出（UB）。这里用无符号减法拿到同样的位模式再转回 int。
    int negF = (int)(0u - (uint32_t)f);
    cout << negF << endl;
    BinarySystem::printBinary(negF);
    // C++ 移植：同理，~INT_MIN 是 INT_MAX，再 +1 也是 signed overflow，
    // 必须先按无符号加、再转回来。
    int compF = (int)((uint32_t)(~f) + 1u);
    cout << compF << endl;
    BinarySystem::printBinary(compF);
    cout << "===f===" << endl;
    // | & ^
    int g = 0b0001010;
    int h = 0b0001100;
    BinarySystem::printBinary(g | h);
    BinarySystem::printBinary(g & h);
    BinarySystem::printBinary(g ^ h);
    cout << "===g、h===" << endl;
    // 可以这么写 : int num = 3231 | 6434;
    // 可以这么写 : int num = 3231 & 6434;
    // 不能这么写 : int num = 3231 || 6434;
    // 不能这么写 : int num = 3231 && 6434;
    // 因为 ||、&& 是 逻辑或、逻辑与，只能连接boolean类型
    // 不仅如此，|、& 连接的两侧一定都会计算
    // 而 ||、&& 有穿透性的特点
    //
    // C++ 移植：bool 的 | & 与 || && 在 C++ 里语义和 Java 一样；
    // 但 cout 默认把 bool 打成 1/0，Java 打 true/false，所以开 boolalpha。
    cout << boolalpha;
    cout << "test1测试开始" << endl;
    bool test1 = BinarySystem::returnTrue() | BinarySystem::returnFalse();
    cout << "test1结果，" << test1 << endl;
    cout << "test2测试开始" << endl;
    bool test2 = BinarySystem::returnTrue() || BinarySystem::returnFalse();
    cout << "test2结果，" << test2 << endl;
    cout << "test3测试开始" << endl;
    bool test3 = BinarySystem::returnFalse() & BinarySystem::returnTrue();
    cout << "test3结果，" << test3 << endl;
    cout << "test4测试开始" << endl;
    bool test4 = BinarySystem::returnFalse() && BinarySystem::returnTrue();
    cout << "test4结果，" << test4 << endl;
    cout << "===|、&、||、&&===" << endl;
    // <<
    int i = 0b0011010;
    BinarySystem::printBinary(i);
    BinarySystem::printBinary(i << 1);
    BinarySystem::printBinary(i << 2);
    BinarySystem::printBinary(i << 3);
    cout << "===i << ===" << endl;
    // 非负数 >> >>>，效果一样
    BinarySystem::printBinary(i);
    BinarySystem::printBinary(i >> 2);
    BinarySystem::printBinary((int)((uint32_t)i >> 2));
    cout << "===i >> >>>===" << endl;
    // 负数 >> >>>，效果不一样
    // C++ 移植：Java 里 0b11110000000000000000000000000000 是 int 字面量（负数）；
    // C++ 里它超出 int 范围，是 unsigned int 字面量，所以显式转成 int。
    int j = (int)0b11110000000000000000000000000000u;
    BinarySystem::printBinary(j);
    BinarySystem::printBinary(j >> 2);
    // C++ 里没有 >>>，无符号右移用 (uint32_t) 转换后再 >> 实现。
    BinarySystem::printBinary((int)((uint32_t)j >> 2));
    cout << "===j >> >>>===" << endl;
    // 非负数 << 1，等同于乘以2
    // 非负数 << 2，等同于乘以4
    // 非负数 << 3，等同于乘以8
    // 非负数 << i，等同于乘以2的i次方
    // ...
    // 非负数 >> 1，等同于除以2
    // 非负数 >> 2，等同于除以4
    // 非负数 >> 3，等同于除以8
    // 非负数 >> i，等同于除以2的i次方
    // 只有非负数符合这个特征，负数不要用
    int k = 10;
    cout << k << endl;
    cout << (k << 1) << endl;
    cout << (k << 2) << endl;
    cout << (k << 3) << endl;
    cout << (k >> 1) << endl;
    cout << (k >> 2) << endl;
    cout << (k >> 3) << endl;
    cout << "===k===" << endl;
    return 0;
}
#endif