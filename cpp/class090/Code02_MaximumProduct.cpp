// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code02_MaximumProduct
// 题目：分成 k 份的最大乘积
//   数字 n 一定要分成 k 份（每份正整数），求最大乘积，结果对
//   1000000007 取模；n、k 规模到 10^12。
// 题目链接：来自真实大厂笔试，没有在线测试，对数器验证
// 原文件  ：src/class090/Code02_MaximumProduct.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaximumProduct.cpp -o Code02
// ============================================================
// 【原版修正】Java 签名是 maxValue2(int n, int k)，但题面说 n、k 到 10^12，
//   int 装不下（Java 的 int 上限约 2.1e9）。这里改成 long long，
//   power 的指数也用 long long，否则 k 接近 10^12 时溢出。
//   分块乘积：n = a*k + b，答案 = (a+1)^b * a^(k-b)，全部用快速幂取模。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MaximumProduct {

    // 暴力递归
    // 为了验证
    static int maxValue1(int n, int k) {
        return f1(n, k);
    }

    // 剩余的数字rest拆成k份
    // 返回最大乘积
    // 暴力尝试一定能得到最优解
    static int f1(int rest, int k) {
        if (k == 1) {
            return rest;
        }
        int ans = INT_MIN;
        for (int cur = 1; cur <= rest && (rest - cur) >= (k - 1); cur++) {
            int curAns = cur * f1(rest - cur, k - 1);
            ans = max(ans, curAns);
        }
        return ans;
    }

    // 贪心的解
    // 这是最优解
    // 如果结果很大，那么求余数
    static int maxValue2(long long n, long long k) {
        int mod = 1000000007;
        long long a = n / k;
        long long b = n % k;
        long long part1 = power(a + 1, b, mod);
        long long part2 = power(a, k - b, mod);
        return (int)(part1 * part2 % mod);
    }

    static long long power(long long x, long long n, int mod) {
        long long ans = 1;
        // 【原版修正】Java 版 x 没有先取模也能过，是因为它的参数是 int（x*x 不溢出
        // long）；这里 n、k 放宽到 10^12 后 a 可达 10^12，不先取模 x*x 会溢出 long long。
        x %= mod;
        while (n > 0) {
            if ((n & 1) == 1) {
                ans = (ans * x) % mod;
            }
            x = (x * x) % mod;
            n >>= 1;
        }
        return ans;
    }

    // 对数器
    // 为了验证
    static void selfTest() {
        int N = 30;
        int testTimes = 2000;
        cout << "测试开始" << "\n";
        for (int i = 1; i <= testTimes; i++) {
            int n = (int)(rand() % N) + 1;
            int k = (int)(rand() % n) + 1;
            int ans1 = maxValue1(n, k);
            int ans2 = maxValue2(n, k);
            if (ans1 != ans2) {
                // 如果出错了
                // 可以增加打印行为找到一组出错的例子
                // 然后去debug
                cout << "出错了！" << "\n";
            }
            if (i % 100 == 0) {
                cout << "测试到第" << i << "组" << "\n";
            }
        }
        cout << "测试结束" << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    long long n, k;
    bool hasInput = false;
    while (cin >> n >> k) {
        hasInput = true;
        cout << Code02_MaximumProduct::maxValue2(n, k) << "\n";
    }
    if (!hasInput) {   // 没有输入时还原原 Java main 的对数器
        Code02_MaximumProduct::selfTest();
    }
    return 0;
}
#endif