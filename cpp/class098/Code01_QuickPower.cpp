// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code01_QuickPower
// 题目：乘法快速幂模版（洛谷 P1226）
//   求 a 的 b 次方，对 p 取模的结果
//   输出一行 a^b mod p=s，其中 s 为运算结果
// 题目链接：https://www.luogu.com.cn/problem/P1226
// 原文件  ：src/class098/Code01_QuickPower.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_QuickPower.cpp -o Code01
// 提交    ：把 struct 名改成 Main 即可直接交
// ============================================================
// 乘法快速幂模版
// 求a的b次方，对p取模的结果
// 测试链接 : https://www.luogu.com.cn/problem/P1226
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_QuickPower {

    // 原 Java 用 long 存 a、b、p；a、b 可到 2^31-1，p 满足 2 <= p < 2^31
    inline static long long a, b, p;

    static int power() {
        long long ans = 1;
        while (b > 0) {
            if ((b & 1) == 1) {
                // ans < p，a < p，二者相乘 < 2^62，long long 装得下
                ans = (ans * a) % p;
            }
            a = (a * a) % p;
            b >>= 1;
        }
        return (int) ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 用 BufferedReader + StreamTokenizer 读入
    // C++ 侧 cin 关闭同步后同样是高速读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> Code01_QuickPower::a >> Code01_QuickPower::b >> Code01_QuickPower::p)) {
        return 0;
    }
    cout << Code01_QuickPower::a << "^" << Code01_QuickPower::b << " mod " << Code01_QuickPower::p
         << "=" << Code01_QuickPower::power() << "\n";
    return 0;
}
#endif