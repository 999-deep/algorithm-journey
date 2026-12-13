// ============================================================
// class033 对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp && .\tests.exe
// 思路：位运算实现的 + - * 与硬件运算符逐例比对；
//       除法与 C++ 的 /（C++11 起向零取整，与 Java 相同）比对，
//       并按 LeetCode 29 的规则处理 INT_MIN / -1 溢出。
// ============================================================
#define NO_MAIN
#include "BitOperationAddMinusMultiplyDivide.cpp"

#include <cstdint>
#include <cstdio>

using i32 = int32_t;
using i64 = int64_t;

static long long checks = 0;

static void check(bool cond, const char *what, long long a, long long b) {
    ++checks;
    if (!cond) {
        printf("FAIL: %s  a=%lld b=%lld\n", what, a, b);
        exit(1);
    }
}

// 硬件意义的 32 位回绕加法
static i32 hw_add(i32 a, i32 b) { return (i32)((uint32_t)a + (uint32_t)b); }
static i32 hw_neg(i32 a) { return (i32)(0u - (uint32_t)a); }

// LeetCode 29 语义的除法
static i32 hw_div(i32 a, i32 b) {
    if (a == INT32_MIN && b == -1) return INT32_MAX;  // 题目规定
    return (i32)(a / b);                              // C++11 起向零取整
}

int main() {
    using S = BitOperationAddMinusMultiplyDivide;

    // ---------- 1. 加减取负：全 32 位边界 + 随机 ----------
    const i32 spec[] = {INT32_MIN, INT32_MIN + 1, -1000000000, -65536, -2, -1,
                        0, 1, 2, 65536, 1000000000, INT32_MAX - 1, INT32_MAX};
    const int N = (int)(sizeof(spec) / sizeof(spec[0]));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            check(S::add(spec[i], spec[j]) == hw_add(spec[i], spec[j]), "add", spec[i], spec[j]);
            check(S::minus(spec[i], spec[j]) == hw_add(spec[i], hw_neg(spec[j])), "minus", spec[i], spec[j]);
        }
        check(S::neg(spec[i]) == hw_neg(spec[i]), "neg", spec[i], 0);
    }

    mt19937_64 rng(20261211);
    for (int t = 0; t < 200000; ++t) {
        i32 a = (i32)(uint32_t)rng();
        i32 b = (i32)(uint32_t)rng();
        check(S::add(a, b) == hw_add(a, b), "add-rand", a, b);
        check(S::minus(a, b) == hw_add(a, hw_neg(b)), "minus-rand", a, b);
        check(S::neg(a) == hw_neg(a), "neg-rand", a, 0);
    }

    // ---------- 2. 除法：边界矩阵 ----------
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (spec[j] == 0) continue;
            check(S::divide(spec[i], spec[j]) == hw_div(spec[i], spec[j]), "divide-spec", spec[i], spec[j]);
            // 两端都不等于 INT_MIN 时，测试底层 div
            if (spec[i] != INT32_MIN && spec[j] != INT32_MIN) {
                check(S::div(spec[i], spec[j]) == hw_div(spec[i], spec[j]), "div-spec", spec[i], spec[j]);
            }
        }
    }

    // ---------- 3. 除法：随机 ----------
    // 3.1 小范围（大量命中商为 0 / 1 / -1 的情形）
    for (int t = 0; t < 200000; ++t) {
        i32 a = (i32)(rng() % 2001) - 1000;
        i32 b = (i32)(rng() % 2001) - 1000;
        if (b == 0) continue;
        check(S::divide(a, b) == hw_div(a, b), "divide-small", a, b);
    }
    // 3.2 全 32 位范围（重点打 INT_MIN 分支）
    for (int t = 0; t < 200000; ++t) {
        i32 a = (i32)(uint32_t)rng();
        i32 b = (i32)(uint32_t)rng();
        if (b == 0) continue;
        check(S::divide(a, b) == hw_div(a, b), "divide-rand", a, b);
    }
    // 3.3 专门针对 INT_MIN 的三条特殊分支
    check(S::divide(INT32_MIN, INT32_MIN) == 1, "min/min", INT32_MIN, INT32_MIN);
    check(S::divide(INT32_MIN, -1) == INT32_MAX, "min/-1", INT32_MIN, -1);
    check(S::divide(INT32_MIN, 1) == INT32_MIN, "min/1", INT32_MIN, 1);
    check(S::divide(INT32_MIN, 2) == INT32_MIN / 2, "min/2", INT32_MIN, 2);
    check(S::divide(INT32_MIN, 3) == INT32_MIN / 3, "min/3", INT32_MIN, 3);
    check(S::divide(INT32_MIN, -2) == INT32_MIN / -2, "min/-2", INT32_MIN, -2);
    check(S::divide(INT32_MIN, -3) == INT32_MIN / -3, "min/-3", INT32_MIN, -3);
    check(S::divide(INT32_MIN, INT32_MAX) == INT32_MIN / INT32_MAX, "min/max", INT32_MIN, INT32_MAX);
    check(S::divide(1, INT32_MIN) == 0, "1/min", 1, INT32_MIN);
    check(S::divide(-1, INT32_MIN) == 0, "-1/min", -1, INT32_MIN);
    check(S::divide(INT32_MAX, INT32_MIN) == 0, "max/min", INT32_MAX, INT32_MIN);
    // 3.4 商恰为 2 的幂、以及除数为 1 的边界
    for (int k = 0; k <= 30; ++k) {
        i32 q = (i32)(1u << k);
        if (q <= 0) continue;
        check(S::divide(q, 1) == q, "pow/1", q, 1);
        check(S::divide((i32)(q - 1), q) == 0, "(q-1)/q", q - 1, q);
        check(S::divide(q, q) == 1, "q/q", q, q);
    }

    // ---------- 4. 龟速乘 multiply：(a*b) % mod ----------
    const i64 mods[] = {1, 2, 3, 7, 97, 1000000007LL, 998244353LL, 1000000000LL};
    for (i64 mod : mods) {
        check(S::multiply(0, 0, mod) == 0, "mul-0", 0, 0);
        check(S::multiply(mod, mod, mod) == 0, "mul-mod", mod, mod);
        for (int t = 0; t < 20000; ++t) {
            i64 a = (i64)(rng() % (uint64_t)(2 * mod + 1)) - mod;   // [-mod, mod]
            i64 b = (i64)(rng() % (uint64_t)(2 * mod + 1)) - mod;
            i64 na = (a % mod + mod) % mod;
            i64 nb = (b % mod + mod) % mod;
            i64 expect = (na * nb) % mod;                            // mod <= 1e9，na*nb <= 1e18 不溢出
            check(S::multiply(a, b, mod) == expect, "multiply", a, b);
        }
    }

    printf("all pass  (%lld checks)\n", checks);
    return 0;
}