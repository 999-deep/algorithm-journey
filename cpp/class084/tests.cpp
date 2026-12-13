// ============================================================
// 第 084 集【必备】数位 dp - 上  ·  对拍与边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
//
// 覆盖：
//   1. Code01  n = 0..7 与暴力枚举对拍，n = 8 用已知答案
//   2. Code02  小 num 与暴力对拍；两个版本互相交叉；1e9 边界与已知答案
//   3. Code03  小区间暴力对拍；10^22 边界用数学恒等式验证
//   4. Code04  1..30000 逐个与暴力对拍；999999999 用闭式答案验证
//   5. 边界    2e9 / INT_MAX 不溢出，两个 Code04 版本互补
// ============================================================
#define NO_MAIN
#include "Code01_CountNumbersWithUniqueDigits.cpp"
#include "Code02_NumbersAtMostGivenDigitSet.cpp"
#include "Code03_CountOfIntegers.cpp"
#include "Code04_CountSpecialIntegers.cpp"
#include "Code04_NumbersWithRepeatedDigits.cpp"

static int g_fail = 0;

static void check(bool cond, const string& msg) {
    if (!cond) {
        g_fail++;
        cout << "FAIL: " << msg << "\n";
    }
}

static int digitSum(long long x) {
    int s = 0;
    while (x > 0) {
        s += (int)(x % 10);
        x /= 10;
    }
    return s;
}

// 十进制每一位是否互不相同（0 视为有效）
static bool allDigitsDistinct(long long x) {
    int mask = 0;
    if (x == 0) {
        return true;
    }
    while (x > 0) {
        int d = (int)(x % 10);
        if ((mask >> d) & 1) {
            return false;
        }
        mask |= 1 << d;
        x /= 10;
    }
    return true;
}

// x 的每一位是否都来自 digits 集合（x >= 1）
static bool allDigitsInSet(long long x, const vector<int>& digits) {
    if (x == 0) {
        return false;
    }
    while (x > 0) {
        int d = (int)(x % 10);
        bool ok = false;
        for (int v : digits) {
            if (v == d) {
                ok = true;
                break;
            }
        }
        if (!ok) {
            return false;
        }
        x /= 10;
    }
    return true;
}

static void testCode01() {
    // n = 0..7 与暴力对拍
    for (int n = 0; n <= 7; n++) {
        long long lim = 1;
        for (int i = 0; i < n; i++) {
            lim *= 10;
        }
        long long brute = 0;
        for (long long x = 0; x < lim; x++) {
            if (allDigitsDistinct(x)) {
                brute++;
            }
        }
        int got = Code01_CountNumbersWithUniqueDigits::countNumbersWithUniqueDigits(n);
        check((long long)got == brute,
              "Code01 n=" + to_string(n) + " got " + to_string(got) + " expect " + to_string(brute));
    }
    // n = 8 是题目上限，暴力 1e8 太慢，用已知答案
    check(Code01_CountNumbersWithUniqueDigits::countNumbersWithUniqueDigits(8) == 2345851, "Code01 n=8");
    // 多算几位也不溢出（题目 n <= 8，这里只验证公式本身不炸）
    check(Code01_CountNumbersWithUniqueDigits::countNumbersWithUniqueDigits(10) == 8877691, "Code01 n=10");
}

static void testCode02() {
    vector<vector<string>> sets = {
        {"1"},
        {"1", "3", "5", "7"},
        {"1", "4", "9"},
        {"2", "5", "6", "8"},
        {"7", "9"},
    };
    for (auto& strs : sets) {
        vector<int> digits;
        for (auto& s : strs) {
            digits.push_back(stoi(s));
        }
        for (int num = 1; num <= 2000; num++) {
            long long brute = 0;
            for (int x = 1; x <= num; x++) {
                if (allDigitsInSet(x, digits)) {
                    brute++;
                }
            }
            int v1 = Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet1(strs, num);
            int v2 = Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet2(strs, num);
            check((long long)v1 == brute, "Code02 v1 set=" + strs[0] + "... num=" + to_string(num));
            check(v2 == v1, "Code02 v1/v2 不一致 num=" + to_string(num));
        }
    }
    // 数据规模上限：n <= 1e9，两个版本交叉验证
    vector<string> big = {"1", "3", "5", "7"};
    vector<int> probes = {1, 9, 10, 99, 100, 999, 1000, 123456, 999999999,
                          1000000000, 987654321, 500000000, 100000000};
    for (int num : probes) {
        int v1 = Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet1(big, num);
        int v2 = Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet2(big, num);
        check(v1 == v2, "Code02 大数两版不一致 num=" + to_string(num));
    }
    // 已知答案
    vector<string> s1357 = {"1", "3", "5", "7"};
    check(Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet2(s1357, 100) == 20, "Code02 [1,3,5,7] n=100");
    vector<string> s149 = {"1", "4", "9"};
    check(Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet2(s149, 1000000000) == 29523,
          "Code02 [1,4,9] n=1e9");
    vector<string> s1 = {"1"};
    check(Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet2(s1, 1) == 1, "Code02 [1] n=1");
}

static void testCode03() {
    // 小区间暴力对拍
    mt19937 rng(20261211);
    for (int t = 0; t < 300; t++) {
        int a = (int)(rng() % 3000) + 1;
        int b = a + (int)(rng() % 2000);
        int lo = (int)(rng() % 30);
        int hi = lo + (int)(rng() % 12);
        long long brute = 0;
        for (int x = a; x <= b; x++) {
            int s = digitSum(x);
            if (s >= lo && s <= hi) {
                brute++;
            }
        }
        int got = Code03_CountOfIntegers::count(to_string(a), to_string(b), lo, hi);
        check((long long)got == brute,
              "Code03 [" + to_string(a) + "," + to_string(b) + "] sum in [" + to_string(lo) + "," +
                  to_string(hi) + "] got " + to_string(got) + " expect " + to_string(brute));
    }
    // 单点区间：num1 == num2
    // 13579 的数字和 = 1+3+5+7+9 = 25
    check(Code03_CountOfIntegers::count("13579", "13579", 25, 25) == 1, "Code03 单点命中");
    check(Code03_CountOfIntegers::count("13579", "13579", 26, 40) == 0, "Code03 单点不命中");
    // num1 = 1, 数字和恰为 1：{1,10,100,1000}
    check(Code03_CountOfIntegers::count("1", "1000", 1, 1) == 4, "Code03 数字和=1");
    // 全为 0 和的下界（不含 0 本身，因为区间从 1 开始）
    check(Code03_CountOfIntegers::count("1", "100", 0, 0) == 0, "Code03 数字和=0 不存在");
    // 1..9999 的全部数字，和落在 [1,36]，答案必须是 9999
    check(Code03_CountOfIntegers::count("1", "9999", 1, 36) == 9999, "Code03 全区间 9999");
    // 10^22 边界：1 .. 10^22-1 全部数字和落在 [1,198]（22 位全 9 时和 = 198）
    const long long MOD = 1000000007LL;
    long long p10 = 1;
    for (int i = 0; i < 22; i++) {
        p10 = p10 * 10 % MOD;                 // 10^22 mod 1e9+7
    }
    int expect = (int)((p10 - 1 + MOD) % MOD);
    string nine22(22, '9');
    int got = Code03_CountOfIntegers::count("1", nine22, 1, 198);
    check(got == expect, "Code03 10^22 边界 got " + to_string(got) + " expect " + to_string(expect));
    // max_sum 取题目允许的上限 400（MAXM = 401 刚好装下）
    check(Code03_CountOfIntegers::count("1", nine22, 1, 400) == expect, "Code03 max_sum=400 边界");
    // min > max：无解
    check(Code03_CountOfIntegers::count("1", nine22, 100, 50) == 0, "Code03 min>max");
    // 答案取模：num1 = 1 时减法不出现负数
    int modCase = Code03_CountOfIntegers::count("1", nine22, 1, 198);
    check(modCase >= 0, "Code03 取模后非负");
}

static void testCode04() {
    // 1..30000 逐个与暴力对拍
    long long brute = 0;
    for (int n = 1; n <= 30000; n++) {
        if (allDigitsDistinct(n)) {
            brute++;
        }
        int got = Code04_CountSpecialIntegers::countSpecialNumbers(n);
        if ((long long)got != brute) {
            check(false, "Code04 countSpecialNumbers n=" + to_string(n) + " got " + to_string(got) +
                             " expect " + to_string(brute));
            break;
        }
    }
    // 999999999：1..9 位全枚举的闭式答案
    long long expect = 9;              // 1 位数
    long long prod = 9;                // 9! 的连乘起点
    for (int len = 2; len <= 9; len++) {
        prod *= (11 - len);            // 9 * 9 * 8 * ... * 2
        expect += prod;
    }
    check((long long)Code04_CountSpecialIntegers::countSpecialNumbers(999999999) == expect,
          "Code04 999999999 闭式");
    // 1000000000 自身有重复 0，答案与 999999999 相同
    check(Code04_CountSpecialIntegers::countSpecialNumbers(1000000000) == (int)expect,
          "Code04 1e9 边界");
    // 题目上限 2e9 与 INT_MAX，检查不溢出且单调
    int a = Code04_CountSpecialIntegers::countSpecialNumbers(1999999999);
    int b = Code04_CountSpecialIntegers::countSpecialNumbers(2000000000);
    check(a == b, "Code04 2e9 边界（2e9 本身不 special）");
    int c = Code04_CountSpecialIntegers::countSpecialNumbers(INT_MAX);
    check(c >= b, "Code04 INT_MAX 单调不降");
    // 与 1012 的互补关系：special + dup == n
    for (int n : {1, 20, 100, 1000, 12345, 999999, 1000000000, 2000000000}) {
        int s = Code04_CountSpecialIntegers::countSpecialNumbers(n);
        int d = Code04_NumbersWithRepeatedDigits::numDupDigitsAtMostN(n);
        check((long long)s + d == (long long)n, "Code04 互补 n=" + to_string(n));
        // 两个文件里的 countSpecialNumbers 是同一份逻辑，结果必须一致
        check(Code04_NumbersWithRepeatedDigits::countSpecialNumbers(n) == s,
              "Code04 两份 countSpecialNumbers 一致 n=" + to_string(n));
    }
    check(Code04_NumbersWithRepeatedDigits::numDupDigitsAtMostN(1) == 0, "Code04 dup n=1");
    check(Code04_NumbersWithRepeatedDigits::numDupDigitsAtMostN(11) == 1, "Code04 dup n=11");
    check(Code04_NumbersWithRepeatedDigits::numDupDigitsAtMostN(100) == 10, "Code04 dup n=100");
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    if (g_fail == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed: " << g_fail << "\n";
    return 1;
}