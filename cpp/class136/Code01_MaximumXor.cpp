// ============================================================
// 第 136 集【扩展】线性基-上  ·  Code01_MaximumXor
// 题目：最大异或和（洛谷 P3812）
//   给定 n 个非负整数，任选若干个，使异或和最大，返回最大值
// 题目链接：https://www.luogu.com.cn/problem/P3812
// 原文件  ：src/class136/Code01_MaximumXor.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximumXor.cpp -o Code01
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大异或和
// 给定一个长度为n的数组arr，arr中都是long类型的非负数，可能有重复值
// 在这些数中选取任意个，使得异或和最大，返回最大的异或和
// 1 <= n <= 50
// 0 <= arr[i] <= 2^50
// 测试链接 : https://www.luogu.com.cn/problem/P3812
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code01_MaximumXor {

    static const int MAXN = 51;

    static const int BIT = 50;

    inline static long long arr[MAXN];

    inline static long long basis[BIT + 1];

    inline static int n;

    // 普通消元
    // 计算最大异或和
    static long long compute() {
        for (int i = 1; i <= n; i++) {
            insert(arr[i]);
        }
        long long ans = 0;
        for (int i = BIT; i >= 0; i--) {
            ans = max(ans, ans ^ basis[i]);
        }
        return ans;
    }

    // 线性基里插入num，如果线性基增加了返回true，否则返回false
    static bool insert(long long num) {
        for (int i = BIT; i >= 0; i--) {
            // 原 java 写的是 num >> i == 1，按优先级就是 (num >> i) == 1。
            // 从高到低扫，走到第 i 位时比 i 高的位都已经消成 0，
            // 所以它等价于「第 i 位是 1」，C++ 原样保留这个写法。
            if ((num >> i) == 1) {
                if (basis[i] == 0) {
                    basis[i] = num;
                    return true;
                }
                num ^= basis[i];
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code01_MaximumXor;
    if (!(cin >> T::n)) return 0;
    for (int i = 1; i <= T::n; i++) {
        cin >> T::arr[i];
    }
    // 原 java 的 main 把 compute() 调用了两次，第一次的返回值被丢掉。
    // 第二次调用时线性基已经建好，insert 全部返回 false，结果不变，只是多跑一遍。
    // 这里保留原逻辑，不改变输出。
    T::compute();
    cout << T::compute() << "\n";
    return 0;
}
#endif