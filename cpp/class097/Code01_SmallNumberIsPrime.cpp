// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code01_SmallNumberIsPrime
// 题目：判断较小的数字是否是质数
//   给一个整数 n，判断 n 是不是质数（质数 = 大于 1，且只有 1 和自身两个约数）。
// 题目链接：原 java 无测试链接（讲解 097 题目 1，试除法 O(根号n)）
// 原文件  ：src/class097/Code01_SmallNumberIsPrime.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SmallNumberIsPrime.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SmallNumberIsPrime {

    // 判断较小的数字是否是质数
    // 时间复杂度O(根号n)
    static bool isPrime(long long n) {
        if (n <= 1) {
            return false;
        }
        // 2 ... 根号n
        for (long long i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                return false;
            }
        }
        return true;
    }

};

#ifndef NO_MAIN
// 原文件是工具类、没有 main，这里补一个手测入口（不影响提交）
int main() {
    long long n;
    while (cin >> n) {
        cout << (Code01_SmallNumberIsPrime::isPrime(n) ? "Yes" : "No") << "\n";
    }
    return 0;
}
#endif