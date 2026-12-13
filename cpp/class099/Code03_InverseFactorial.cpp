// ============================================================
// 第 099 集【扩展】逆元和除法同余、容斥原理  ·  Code03_InverseFactorial
// 题目：连续阶乘逆元的线性递推 & 组合公式 C(n,m)
//   求 C(n,m) % 1000000007，0 <= m <= n <= 1000。
//   c1 用大整数精确算，c2 用阶乘表 + 阶乘逆元表，两者对数器互验。
// 题目链接：原 java 无测试链接（讲解 099 题目 3，对数器验证）
// 原文件  ：src/class099/Code03_InverseFactorial.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_InverseFactorial.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_InverseFactorial {

    static const int MOD = 1000000007;

    static const int LIMIT = 1000;

    // 阶乘表
    // fac[i]代表 i! 在 %MOD 意义下的余数
    inline static long long fac[LIMIT + 1];

    // 阶乘结果的逆元表
    // inv[i]代表i! 在 %MOD 意义下的逆元(1 / i!)
    inline static long long inv[LIMIT + 1];

    static void build() {
        // 原版只写了 fac[1] = 1，fac[0] 在 Java 里默认是 0，
        // 于是 n = 0 时 c2 会返回 0（正确答案是 1）。
        // 这里补 fac[0] = 1，让 0 <= m <= n <= 1000 的边界也成立。
        fac[0] = 1;
        fac[1] = 1;
        for (int i = 2; i <= LIMIT; i++) {
            fac[i] = ((long long) i * fac[i - 1]) % MOD;
        }
        // 单个阶乘的逆元
//		inv[0] = 1;
//		for (int i = 1; i <= LIMIT; i++) {
//			inv[i] = power(fac[i], MOD - 2);
//		}
        // 利用线性递推优化
        inv[LIMIT] = power(fac[LIMIT], MOD - 2);
        for (int i = LIMIT - 1; i >= 0; i--) {
            inv[i] = ((long long) (i + 1) * inv[i + 1]) % MOD;
        }
    }

    static long long power(long long x, int n) {
        long long ans = 1;
        while (n > 0) {
            if ((n & 1) == 1) {
                ans = (ans * x) % MOD;
            }
            x = (x * x) % MOD;
            n >>= 1;
        }
        return ans;
    }

    // 十进制大整数（1e9 进制，低位在前）
    // C++ 没有 java.math.BigInteger，用这个代替。
    // 只实现本题需要的三个操作：乘一个小数、整除一个小数、对 MOD 取余。
    struct BigInt {
        static const int BASE = 1000000000;
        vector<int> d;   // 每个元素 [0, BASE)

        explicit BigInt(long long x = 0) {
            if (x == 0) {
                d.push_back(0);
            }
            while (x > 0) {
                d.push_back((int) (x % BASE));
                x /= BASE;
            }
        }

        void trim() {
            while (d.size() > 1 && d.back() == 0) {
                d.pop_back();
            }
        }

        // this *= k
        void mulSmall(long long k) {
            long long carry = 0;
            for (size_t i = 0; i < d.size(); i++) {
                long long cur = (long long) d[i] * k + carry;
                d[i] = (int) (cur % BASE);
                carry = cur / BASE;
            }
            while (carry > 0) {
                d.push_back((int) (carry % BASE));
                carry /= BASE;
            }
            trim();
        }

        // this /= k，要求一定能整除（本题的调用点保证整除）
        void divSmallExact(long long k) {
            long long rem = 0;
            for (int i = (int) d.size() - 1; i >= 0; i--) {
                long long cur = rem * BASE + d[i];
                d[i] = (int) (cur / k);
                rem = cur % k;
            }
            trim();
        }

        long long mod(long long m) const {
            long long res = 0;
            for (int i = (int) d.size() - 1; i >= 0; i--) {
                res = (res * BASE + d[i]) % m;
            }
            return res;
        }
    };

    // 组合公式
    // 得到的结果 % MOD
    // 原版用 BigInteger 分别算 n!、m!、(n-m)!，再 a.divide(b.multiply(c))。
    // C++ 侧改成边乘边除：第 i 步就是 C(n-m+i, i)，一定整除，
    // 中间结果同样完全精确，结果与 a/(b*c) 相同。
    static int c1(int n, int m) {
        BigInt r(1);
        for (int i = 1; i <= m; i++) {
            r.mulSmall(n - m + i);
            r.divSmallExact(i);
        }
        return (int) r.mod(MOD);
    }

    // 组合公式
    // 得到的结果 % MOD
    // 阶乘结果逆元表的线性递推
    static int c2(int n, int m) {
        long long ans = fac[n];
        ans = (ans * inv[m]) % MOD;
        ans = (ans * inv[n - m]) % MOD;
        return (int) ans;
    }

};

#ifndef NO_MAIN
int main() {
    cout << "测试开始\n";
    Code03_InverseFactorial::build();
    // 要保证 n <= LIMIT
    int n = 500;
    for (int m = 0; m <= n; m++) {
        int ans1 = Code03_InverseFactorial::c1(n, m);
        int ans2 = Code03_InverseFactorial::c2(n, m);
        if (ans1 != ans2) {
            cout << "出错了!\n";
        }
    }
    cout << "测试结束\n";

    // 要保证 b <= a <= LIMIT
    int a = 537;
    int b = 367;
    cout << "计算 C ( " << a << " , " << b << " ) % " << Code03_InverseFactorial::MOD << "\n";
    cout << "方法1答案 : " << Code03_InverseFactorial::c1(a, b) << "\n";
    cout << "方法2答案 : " << Code03_InverseFactorial::c2(a, b) << "\n";
    return 0;
}
#endif