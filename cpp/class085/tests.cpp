// ============================================================
// 085【必备】数位dp-下  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 7 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       所以每个实现文件只需要编译一次、测试也只写一份。
// ============================================================
#define NO_MAIN
#include "Code01_WindyNumber.cpp"
#include "Code02_MengNumber.cpp"
#include "Code03_IntegersWithoutConsecutiveOnes.cpp"
#include "Code04_DigitCount1.cpp"
#include "Code04_DigitCount2.cpp"
#include "Code04_DigitCount3.cpp"
#include "FollowUpWindy.cpp"

#include <random>

mt19937_64 rng(20251211);

// ---------------- 暴力 ----------------
bool isWindyLL(long long x) {
    string s = to_string(x);
    for (int i = 1; i < (int)s.size(); i++) {
        if (abs(s[i] - s[i - 1]) < 2) {
            return false;
        }
    }
    return true;
}

long long bruteWindyRange(long long a, long long b) {
    long long c = 0;
    for (long long i = a; i <= b; i++) {
        if (isWindyLL(i)) c++;
    }
    return c;
}

bool isMeng(const string& s) {
    for (int i = 0; i < (int)s.size(); i++) {
        for (int j = i + 1; j < (int)s.size(); j++) {
            bool ok = true;
            for (int a = i, b = j; a < b; a++, b--) {
                if (s[a] != s[b]) { ok = false; break; }
            }
            if (ok) return true;
        }
    }
    return false;
}

int bruteNoConsecutive(int n) {
    int c = 0;
    for (int i = 0; i <= n; i++) {
        if ((i & (i >> 1)) == 0) c++;
    }
    return c;
}

long long bruteDigitCount(long long a, long long b, int d) {
    long long c = 0;
    for (long long i = a; i <= b; i++) {
        string s = to_string(i);
        for (char ch : s) {
            if (ch - '0' == d) c++;
        }
    }
    return c;
}

// 1..n 所有整数的十进制位数之和，用来校验「各数码出现次数之和」
long long lenSum(long long n) {
    if (n <= 0) return 0;
    long long s = 0, p = 1;
    long long d = 1;
    while (p * 10 <= n) {
        s += d * p * 9;
        p *= 10;
        d++;
    }
    s += (n - p + 1) * d;
    return s;
}

int main() {
    int fail = 0;

    // ---------- Code01 windy：小范围 + 随机区间 ----------
    for (int n = 0; n <= 3000; n += 7) {
        long long expect = bruteWindyRange(0, n);
        if (Code01_WindyNumber::cnt(n) != expect) {
            cout << "Code01 cnt FAIL n=" << n << " got " << Code01_WindyNumber::cnt(n)
                 << " expect " << expect << "\n";
            fail++;
        }
    }
    for (int t = 0; t < 300 && !fail; t++) {
        int a = (int)(rng() % 9000) + 1;
        int b = a + (int)(rng() % 1000);
        long long expect = bruteWindyRange(a, b);
        if (Code01_WindyNumber::compute(a, b) != expect) {
            cout << "Code01 range FAIL [" << a << "," << b << "]\n";
            fail++;
        }
    }
    cout << (fail ? "Code01 FAIL\n" : "Code01 windy OK\n");

    // ---------- Code02 萌数 ----------
    {
        int f2 = 0;
        for (int t = 0; t < 200 && !f2; t++) {
            int a = (int)(rng() % 3000) + 1;
            int b = a + (int)(rng() % 2000);
            long long expect = 0;
            for (int i = a; i <= b; i++) {
                if (isMeng(to_string(i))) expect++;
            }
            int got = Code02_MengNumber::compute(to_string(a), to_string(b));
            if (got != expect) {
                cout << "Code02 range FAIL [" << a << "," << b << "] got " << got
                     << " expect " << expect << "\n";
                f2++;
            }
        }
        // 修正版 cnt 必须和真实前缀计数完全一致
        for (int n = 0; n <= 2000 && !f2; n++) {
            int expect = 0;
            for (int i = 0; i <= n; i++) {
                if (isMeng(to_string(i))) expect++;
            }
            if (Code02_MengNumber::cntFixed(to_string(n)) != expect) {
                cout << "Code02 cntFixed FAIL n=" << n << "\n";
                f2++;
            }
        }
        // 证明原版 cnt 恰好少 1
        {
            string s = "100";
            int real = 0;
            for (int i = 0; i <= 100; i++) if (isMeng(to_string(i))) real++;
            int raw = Code02_MengNumber::cnt(s);
            int fixed = Code02_MengNumber::cntFixed(s);
            if (raw != real - 1 || fixed != real) {
                cout << "Code02 off-by-one 说明不成立 raw=" << raw
                     << " fixed=" << fixed << " real=" << real << "\n";
                f2++;
            }
        }
        if (f2) fail += f2; else cout << "Code02 meng OK\n";
    }

    // ---------- Code03 不含连续 1 ----------
    {
        int f3 = 0;
        for (int n = 0; n <= 6000 && !f3; n += 11) {
            int expect = bruteNoConsecutive(n);
            int got1 = Code03_IntegersWithoutConsecutiveOnes().findIntegers1(n);
            int got2 = Code03_IntegersWithoutConsecutiveOnes().findIntegers2(n);
            int got3 = Code03_IntegersWithoutConsecutiveOnes().findIntegers(n);
            if (got1 != expect || got2 != expect || got3 != expect) {
                cout << "Code03 FAIL n=" << n << " got " << got1 << "/" << got2
                     << "/" << got3 << " expect " << expect << "\n";
                f3++;
            }
        }
        // 边界 n = 0、1、2^29（int 范围内的大值，只能靠单调性/一致性检查）
        if (Code03_IntegersWithoutConsecutiveOnes().findIntegers1(0) != 1) {
            cout << "Code03 FAIL n=0\n"; f3++;
        }
        if (Code03_IntegersWithoutConsecutiveOnes().findIntegers1(1) != 2) {
            cout << "Code03 FAIL n=1\n"; f3++;
        }
        for (int t = 0; t < 200 && !f3; t++) {
            int n = (int)(rng() % 1000000000);
            int g1 = Code03_IntegersWithoutConsecutiveOnes().findIntegers1(n);
            int g2 = Code03_IntegersWithoutConsecutiveOnes().findIntegers2(n);
            if (g1 != g2) {
                cout << "Code03 两版不一致 n=" << n << " " << g1 << " vs " << g2 << "\n";
                f3++;
            }
        }
        if (f3) fail += f3; else cout << "Code03 noConsecutive OK\n";
    }

    // ---------- Code04_1 范围内数字计数（int 上限 1e9） ----------
    {
        int f4 = 0;
        for (int t = 0; t < 200 && !f4; t++) {
            int a = (int)(rng() % 9000) + 1;
            int b = a + (int)(rng() % 1000);
            int d = (int)(rng() % 10);
            long long expect = bruteDigitCount(a, b, d);
            long long got = Code04_DigitCount1().digitsCount(d, a, b);
            if (got != expect) {
                cout << "Code04_1 FAIL d=" << d << " [" << a << "," << b << "] got "
                     << got << " expect " << expect << "\n";
                f4++;
            }
        }
        // 边界：1e9（原 int 写法 `right *= 10` 会在这里溢出）
        for (int t = 0; t < 50 && !f4; t++) {
            int a = 1000000000 - (int)(rng() % 100000);
            int b = 1000000000;
            int d = (int)(rng() % 10);
            if (Code04_DigitCount1().digitsCount(d, a, b) < 0) {
                cout << "Code04_1 FAIL 1e9 负值 d=" << d << "\n";
                f4++;
            }
        }
        if (f4) fail += f4; else cout << "Code04_1 digitCount OK (含 1e9 边界)\n";
    }

    // ---------- Code04_2 每个数码各出现几次（洛谷 P2602，上限 1e12） ----------
    {
        int f5 = 0;
        // 小范围：与暴力 + 与 Code04_1 交叉
        for (int t = 0; t < 120 && !f5; t++) {
            long long a = (long long)(rng() % 9000) + 1;
            long long b = a + (long long)(rng() % 2000);
            for (int d = 0; d <= 9 && !f5; d++) {
                long long expect = bruteDigitCount(a, b, d);
                long long got = Code04_DigitCount2::digitsCount(d, a, b);
                if (got != expect) {
                    cout << "Code04_2 FAIL d=" << d << " [" << a << "," << b << "]\n";
                    f5++;
                }
                long long got1 = Code04_DigitCount1().digitsCount(d, (int)a, (int)b);
                if (got != got1) {
                    cout << "Code04_2 与 Code04_1 不一致 d=" << d << "\n";
                    f5++;
                }
            }
        }
        // 1e12 边界：各数码出现次数之和 == 1..N 的位数之和（强校验）
        long long N = 1000000000000LL;   // 1e12，P2602 的数据上限
        for (int reps = 0; reps < 3 && !f5; reps++) {
            long long n = (reps == 0 ? N : (long long)(rng() % N) + 1);
            long long sum = 0;
            for (int d = 0; d <= 9; d++) {
                long long c = Code04_DigitCount2::digitsCount(d, 1, n);
                if (c < 0) {
                    cout << "Code04_2 FAIL 1e12 负值 d=" << d << " n=" << n << "\n";
                    f5++;
                }
                sum += c;
            }
            long long expect = lenSum(n);
            if (sum != expect) {
                cout << "Code04_2 FAIL 位数和 n=" << n << " sum=" << sum
                     << " expect=" << expect << "\n";
                f5++;
            }
        }
        if (f5) fail += f5; else cout << "Code04_2 digitCount OK (含 1e12 边界)\n";
    }

    // ---------- Code04_3 数字 1 的个数（LeetCode 233，上限 1e9） ----------
    {
        int f6 = 0;
        for (int n = 0; n <= 3000 && !f6; n += 7) {
            long long expect = bruteDigitCount(1, n, 1);
            if (Code04_DigitCount3().countDigitOne(n) != expect) {
                cout << "Code04_3 FAIL n=" << n << "\n";
                f6++;
            }
        }
        for (int t = 0; t < 100 && !f6; t++) {
            int n = (int)(rng() % 1000000000);
            long long got = Code04_DigitCount3().countDigitOne(n);
            long long ref = Code04_DigitCount2::digitsCount(1, 1, n);
            if (got != ref) {
                cout << "Code04_3 与 Code04_2 不一致 n=" << n << " " << got
                     << " vs " << ref << "\n";
                f6++;
            }
        }
        // 1e9：原 int 版本 right *= 10 会溢出，这里必须给出正确答案
        long long got = Code04_DigitCount3().countDigitOne(1000000000);
        long long ref = Code04_DigitCount2::digitsCount(1, 1, 1000000000LL);
        if (got != ref || got < 0) {
            cout << "Code04_3 FAIL 1e9 边界 got=" << got << " ref=" << ref << "\n";
            f6++;
        }
        if (f6) fail += f6; else cout << "Code04_3 digitCount OK (含 1e9 边界)\n";
    }

    // ---------- FollowUpWindy（洛谷 P13085，上限 1e18） ----------
    {
        int f7 = 0;
        for (int n = 0; n <= 3000 && !f7; n += 13) {
            long long expect = bruteWindyRange(0, n);
            if (FollowUpWindy::cnt(n) != expect) {
                cout << "FollowUp cnt FAIL n=" << n << "\n";
                f7++;
            }
        }
        // 1e18 附近：compute(a,a) 必须等于「a 是不是 windy 数」
        for (int t = 0; t < 300 && !f7; t++) {
            long long a = 1000000000000000000LL - (long long)(rng() % 1000000);
            long long got = FollowUpWindy::compute(a, a);
            long long expect = isWindyLL(a) ? 1 : 0;
            if (got != expect) {
                cout << "FollowUp 1e18 单点 FAIL a=" << a << " got " << got
                     << " expect " << expect << "\n";
                f7++;
            }
        }
        // cnt(1e18) 不溢出、单调
        long long c1 = FollowUpWindy::cnt(999999999999999999LL);
        long long c2 = FollowUpWindy::cnt(1000000000000000000LL);
        if (c1 < 0 || c2 < 0 || c2 < c1) {
            cout << "FollowUp 1e18 cnt 异常 c1=" << c1 << " c2=" << c2 << "\n";
            f7++;
        }
        // int 版和 long 版在 int 范围内必须一致
        for (int t = 0; t < 100 && !f7; t++) {
            int x = (int)(rng() % 1000000000);
            if (Code01_WindyNumber::cnt(x) != FollowUpWindy::cnt(x)) {
                cout << "windy int/long 不一致 x=" << x << "\n";
                f7++;
            }
        }
        if (f7) fail += f7; else cout << "FollowUpWindy OK (含 1e18 边界)\n";
    }

    // ---------- 样例答案 ----------
    cout << "P2657 [1,10]   = " << Code01_WindyNumber::compute(1, 10) << " (期望 9)\n";
    cout << "P2657 [25,50]  = " << Code01_WindyNumber::compute(25, 50) << " (期望 20)\n";
    cout << "LC600 n=5      = " << Code03_IntegersWithoutConsecutiveOnes().findIntegers(5) << " (期望 5)\n";
    cout << "LC233 n=13     = " << Code04_DigitCount3().countDigitOne(13) << " (期望 6)\n";
    cout << "LC233 n=0      = " << Code04_DigitCount3().countDigitOne(0) << " (期望 0)\n";
    cout << "P2602 [1,1000] 各数码 = ";
    for (int d = 0; d <= 9; d++) {
        cout << Code04_DigitCount2::digitsCount(d, 1, 1000) << (d == 9 ? "\n" : " ");
    }
    cout << "LC233 n=1e9    = " << Code04_DigitCount3().countDigitOne(1000000000) << "\n";

    if (fail) {
        cout << "FAILED: " << fail << "\n";
        return 1;
    }
    cout << "all pass\n";
    return 0;
}