// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code01_SwapExclusiveOr
// 题目：用异或运算交换两数的值
//   a^=b, b^=a, a^=b 三步完成交换；数组上 i==j 时会把自己清零。
// 题目链接：（无，课上演示用）
// 原文件  ：src/class030/Code01_SwapExclusiveOr.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SwapExclusiveOr.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SwapExclusiveOr {

    // 当i!=j，没问题，会完成交换功能
    // 当i==j，会出错
    // 所以知道这种写法即可，并不推荐
    static void swap(int arr[], int i, int j) {
        arr[i] = arr[i] ^ arr[j];
        arr[j] = arr[i] ^ arr[j];
        arr[i] = arr[i] ^ arr[j];
    }
};

#ifndef NO_MAIN
int main() {
    int a = -2323;
    int b = 10;
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    cout << a << "\n";
    cout << b << "\n";

    int arr[2] = { 3, 5 };
    Code01_SwapExclusiveOr::swap(arr, 0, 1);
    cout << arr[0] << "\n";
    cout << arr[1] << "\n";
    Code01_SwapExclusiveOr::swap(arr, 0, 0);
    cout << arr[0] << "\n";
    return 0;
}
#endif