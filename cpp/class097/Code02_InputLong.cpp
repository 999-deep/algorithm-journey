// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code02_InputLong
// 题目：读入 long 类型数字的注意点
//   演示两种读入方式：先变 double 再转 long 会丢精度；直接读字符串再转 long 不会。
// 题目链接：无（讲解 019 输入输出的扩展，讲解 097 用来说明 Miller-Rabin 为什么必须先读字符串）
// 原文件  ：src/class097/Code02_InputLong.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_InputLong.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_InputLong {

    // 原 java 用 StreamTokenizer + in.nval（double）演示精度损耗；
    // C++ 里等价的写法就是先读 double，再强转 long long，同样会丢精度。
    static void f1() {
        cout << "f1函数测试读入" << endl;
        // 尝试读入 : 131237128371723187
        // in.nval读出的是double类型
        // double类型64位
        // long类型也是64位
        // double的64位会分配若干位去表达小数部分
        // long类型的64位全用来表达整数部分
        // 所以读入是long范围的数，如果用以下的写法
        // in.nval会先变成double类型，如果再转成long类型，就可能有精度损耗
        double in_nval;
        cin >> in_nval;
        long long num = (long long) in_nval;
        cout << num << "\n";
    }

    static void f2() {
        cout << "f2函数测试读入" << endl;
        // 尝试读入 : 131237128371723187
        // 直接读出字符串（原 java 是 br.readLine 读整行，这里读一个 token，效果一样）
        string str;
        cin >> str;
        // 然后把字符串转成long
        // 不可能有精度损耗
        long long num = stoll(str);
        cout << num << "\n";
    }

};

#ifndef NO_MAIN
int main() {
    Code02_InputLong::f1();
    Code02_InputLong::f2();
    return 0;
}
#endif