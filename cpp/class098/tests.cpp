// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  对拍与边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
//
// 覆盖：
//   1. Code01 快速幂：小范围穷举（慢速乘法独立实现）+ 2^31 边界随机（__int128 参考）
//   2. Code02_BigShow 矩阵乘法/矩阵快速幂：与朴素三重循环/连乘对拍；斐波那契演示一致性
//   3. Code02_FibonacciNumber：fib2 与 fib1（O(n) 递推）对拍 0..30，已知值校验
//   4. Code03_ClimbingStairs：与 O(n) 递推对拍 0..45，已知值校验
//   5. Code04_TribonacciNumber：与 O(n) 递推对拍 0..37，已知值校验
//   6. Code05_DominoTromino：numTilings 与暴力铺砖 f(n,0) 对拍，再与 O(n) 递推对拍到 1000
//   7. Code06_CountVowelsPermutation：与 5 状态 O(n) DP 对拍到 20000
//   8. Code07_StudentAttendanceRecordII：与 6 状态 O(n) DP 对拍到 20000，
//      小 n 再用 3^n 全枚举验证 DP 本身；力扣样例 n=10101 的已知答案
// ============================================================
#define NO_MAIN
#include "Code01_QuickPower.cpp"
#include "Code02_BigShow.cpp"
#include "Code02_FibonacciNumber.cpp"
#include "Code03_ClimbingStairs.cpp"
#include "Code04_TribonacciNumber.cpp"
#include "Code05_DominoTromino.cpp"
#include "Code06_CountVowelsPermutation.cpp"
#include "Code07_StudentAttendanceRecordII.cpp"

static int g_checks = 0;
static int g_fail = 0;

static void check(bool cond, const string& msg) {
    g_checks++;
    if (!cond) {
        g_fail++;
        cout << "FAIL: " << msg << "\n";
    }
}

// ---------------- 独立参考实现 ----------------

// 慢速快速幂：一步一步乘，只用于 b 很小的情况（和二进制快速幂是两条路）
static long long slowPowMod(long long a, long long b, long long p) {
    long long r = 1 % p;
    for (long long i = 0; i < b; i++) {
        r = (long long) ((__int128) r * a % p);
    }
    return r;
}

// 二进制快速幂（__int128 防溢出），用于 b 很大的随机对拍
static long long refPowMod(long long a, long long b, long long p) {
    __int128 ans = 1 % p;
    __int128 base = a % p;
    while (b > 0) {
        if (b & 1) {
            ans = ans * base % p;
        }
        base = base * base % p;
        b >>= 1;
    }
    return (long long) ans;
}

using Mat = vector<vector<int>>;

// 朴素三重循环矩阵乘法（独立写法）
static Mat refMultiply(const Mat& a, const Mat& b) {
    int n = (int) a.size();
    int k = (int) a[0].size();
    int m = (int) b[0].size();
    Mat r(n, vector<int>(m, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int s = 0;
            for (int c = 0; c < k; c++) {
                s += a[i][c] * b[c][j];
            }
            r[i][j] = s;
        }
    }
    return r;
}

static bool sameMat(const Mat& a, const Mat& b) {
    if (a.size() != b.size() || a[0].size() != b[0].size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < a[0].size(); j++) {
            if (a[i][j] != b[i][j]) {
                return false;
            }
        }
    }
    return true;
}

// 连乘 p 次（p>=0），用来对拍矩阵快速幂
static Mat refMatPow(Mat m, int p) {
    int n = (int) m.size();
    Mat r(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        r[i][i] = 1;
    }
    for (int t = 0; t < p; t++) {
        r = refMultiply(r, m);
    }
    return r;
}

// ---------------- 1. 快速幂 ----------------
static void testQuickPower() {
    // 力扣/洛谷样例：2^10 mod 9 = 7
    Code01_QuickPower::a = 2;
    Code01_QuickPower::b = 10;
    Code01_QuickPower::p = 9;
    check(Code01_QuickPower::power() == 7, "P1226 样例 2^10 mod 9 == 7");

    // 小范围穷举：a 0..12, b 0..12, p 2..13
    bool ok = true;
    for (long long a = 0; a <= 12 && ok; a++) {
        for (long long b = 0; b <= 12 && ok; b++) {
            for (long long p = 2; p <= 13 && ok; p++) {
                Code01_QuickPower::a = a;
                Code01_QuickPower::b = b;
                Code01_QuickPower::p = p;
                long long got = Code01_QuickPower::power();
                long long exp = slowPowMod(a, b, p);
                if (got != exp) {
                    ok = false;
                    cout << "  差异: a=" << a << " b=" << b << " p=" << p
                         << " got=" << got << " exp=" << exp << "\n";
                }
            }
        }
    }
    check(ok, "快速幂穷举 a,b<=12, p<=13");

    // 2^31 - 1 边界随机
    mt19937_64 rng(998244353ULL);
    const long long LIM = 2147483647LL;
    bool ok2 = true;
    for (int it = 0; it < 20000 && ok2; it++) {
        long long a = (long long) (rng() % (LIM + 1));
        long long b = (long long) (rng() % (LIM + 1));
        long long p = 2 + (long long) (rng() % (LIM - 1));
        if (a == 0 && b == 0) {
            continue;
        }
        Code01_QuickPower::a = a;
        Code01_QuickPower::b = b;
        Code01_QuickPower::p = p;
        long long got = Code01_QuickPower::power();
        long long exp = refPowMod(a, b, p);
        if (got != exp) {
            ok2 = false;
            cout << "  差异: a=" << a << " b=" << b << " p=" << p
                 << " got=" << got << " exp=" << exp << "\n";
        }
    }
    check(ok2, "快速幂 2^31 范围随机 20000 组");

    // 极值：a = p = 2147483647（2^31-1），b = 1、2、2^31-1
    Code01_QuickPower::a = LIM;
    Code01_QuickPower::b = 1;
    Code01_QuickPower::p = LIM;
    check(Code01_QuickPower::power() == 0, "快速幂 a=p=2^31-1, b=1 -> 0");

    Code01_QuickPower::a = LIM;
    Code01_QuickPower::b = 2;
    Code01_QuickPower::p = LIM;
    check(Code01_QuickPower::power() == 0, "快速幂 a=p=2^31-1, b=2 -> 0");

    Code01_QuickPower::a = LIM;
    Code01_QuickPower::b = LIM;
    Code01_QuickPower::p = LIM;
    check(Code01_QuickPower::power() == refPowMod(LIM, LIM, LIM), "快速幂 a=b=p=2^31-1");

    // a=0, b>0 -> 0
    Code01_QuickPower::a = 0;
    Code01_QuickPower::b = 1000000007LL;
    Code01_QuickPower::p = 7;
    check(Code01_QuickPower::power() == 0, "快速幂 0^b mod 7 == 0");
}

// ---------------- 2. 矩阵乘法 / 矩阵快速幂 ----------------
static void testBigShow() {
    // 课堂第一个例子：[[1,3],[4,2]] x [[2,3],[3,2]] = [[11,9],[14,16]]
    Mat a = { { 1, 3 }, { 4, 2 } };
    Mat b = { { 2, 3 }, { 3, 2 } };
    Mat exp1 = { { 11, 9 }, { 14, 16 } };
    check(sameMat(Code02_BigShow::multiply(a, b), exp1), "矩阵乘法 课堂例 1");

    // 行向量 x 矩阵：[[3,1,2]] x [[1,2,1],[3,2,1],[4,2,-2]] = [[14,12,0]]
    Mat g = { { 3, 1, 2 } };
    Mat h = { { 1, 2, 1 }, { 3, 2, 1 }, { 4, 2, -2 } };
    Mat exp4 = { { 14, 12, 0 } };
    check(sameMat(Code02_BigShow::multiply(g, h), exp4), "矩阵乘法 课堂例 4");

    // 随机矩阵对拍：维度 1..4，元素 -50..50
    mt19937_64 rng(20240229ULL);
    bool ok = true;
    for (int it = 0; it < 5000 && ok; it++) {
        int n = 1 + (int) (rng() % 4);
        int k = 1 + (int) (rng() % 4);
        int m = 1 + (int) (rng() % 4);
        Mat x(n, vector<int>(k));
        Mat y(k, vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < k; j++) {
                x[i][j] = (int) (rng() % 101) - 50;
            }
        }
        for (int i = 0; i < k; i++) {
            for (int j = 0; j < m; j++) {
                y[i][j] = (int) (rng() % 101) - 50;
            }
        }
        if (!sameMat(Code02_BigShow::multiply(x, y), refMultiply(x, y))) {
            ok = false;
        }
    }
    check(ok, "矩阵乘法 随机 5000 组（维度 1..4）");

    // 矩阵快速幂 vs 连乘：2x2，元素 -2..2，指数 0..6
    bool ok2 = true;
    for (int it = 0; it < 2000 && ok2; it++) {
        Mat m(2, vector<int>(2));
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                m[i][j] = (int) (rng() % 5) - 2;
            }
        }
        int p = (int) (rng() % 7);
        if (!sameMat(Code02_BigShow::power(m, p), refMatPow(m, p))) {
            ok2 = false;
        }
    }
    check(ok2, "矩阵快速幂 随机 2000 组（2x2, p<=6）");

    // 3x3 单位矩阵的任意次幂还是单位矩阵
    Mat id3 = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
    check(sameMat(Code02_BigShow::power(id3, 123), id3), "矩阵快速幂 单位矩阵^123");

    // power(m, 0) 必须是单位矩阵
    Mat m2 = { { 1, 2 }, { 3, 4 } };
    Mat id2 = { { 1, 0 }, { 0, 1 } };
    check(sameMat(Code02_BigShow::power(m2, 0), id2), "矩阵快速幂 p=0 返回单位矩阵");

    // 课堂 f2 的结论：{1,2;3,4}^5 = {1069,1558;2337,3406}
    Mat exp5 = { { 1069, 1558 }, { 2337, 3406 } };
    check(sameMat(Code02_BigShow::power(m2, 5), exp5), "矩阵快速幂 {1,2;3,4}^5");

    // f3 / f4 的一致性：start * m^k == start * power(m, k)
    Mat start = { { 1, 0 } };
    Mat fibM = { { 1, 1 }, { 1, 0 } };
    bool ok3 = true;
    for (int k = 0; k <= 12; k++) {
        Mat byLoop = refMatPow(fibM, k);
        Mat lhs = refMultiply(start, byLoop);
        Mat rhs = Code02_BigShow::multiply(start, Code02_BigShow::power(fibM, k));
        if (!sameMat(lhs, rhs)) {
            ok3 = false;
        }
    }
    check(ok3, "斐波那契 start*m^k == start*power(m,k), k=0..12");
}

// ---------------- 3. 斐波那契 ----------------
static void testFibonacci() {
    auto fibRef = [](int n) {
        if (n == 0) return 0;
        if (n == 1) return 1;
        int a = 0, b = 1;
        for (int i = 2; i <= n; i++) {
            int c = a + b;
            a = b;
            b = c;
        }
        return b;
    };
    bool ok = true;
    for (int n = 0; n <= 30; n++) {
        int got = Code02_FibonacciNumber::fib2(n);
        int exp = fibRef(n);
        if (got != exp) {
            ok = false;
            cout << "  差异: fib2(" << n << ")=" << got << " exp=" << exp << "\n";
        }
        if (Code02_FibonacciNumber::fib1(n) != exp) {
            ok = false;
        }
    }
    check(ok, "fib2 与 O(n) 递推对拍 0..30");
    check(Code02_FibonacciNumber::fib2(30) == 832040, "fib2(30) == 832040（力扣样例）");
    check(Code02_FibonacciNumber::fib2(0) == 0, "fib2(0) == 0");
    check(Code02_FibonacciNumber::fib2(1) == 1, "fib2(1) == 1");
}

// ---------------- 4. 爬楼梯 ----------------
static void testClimbingStairs() {
    // 边界：climbStairs(0) 原代码返回 1
    check(Code03_ClimbingStairs::climbStairs(0) == 1, "climbStairs(0) == 1（原代码约定）");
    check(Code03_ClimbingStairs::climbStairs(1) == 1, "climbStairs(1) == 1");
    check(Code03_ClimbingStairs::climbStairs(2) == 2, "climbStairs(2) == 2");
    check(Code03_ClimbingStairs::climbStairs(3) == 3, "climbStairs(3) == 3");

    // 与 O(n) 递推对拍；n<=45 时不溢出 int（f(46) 才超过 2^31）
    bool ok = true;
    long long lastLast = 1, last = 1; // f(0)=1, f(1)=1
    for (int n = 0; n <= 45; n++) {
        long long exp;
        if (n == 0) {
            exp = 1;
        } else if (n == 1) {
            exp = 1;
        } else {
            long long cur = lastLast + last;
            lastLast = last;
            last = cur;
            exp = last;
        }
        int got = Code03_ClimbingStairs::climbStairs(n);
        if (got != (int) exp) {
            ok = false;
            cout << "  差异: climbStairs(" << n << ")=" << got << " exp=" << exp << "\n";
        }
    }
    check(ok, "climbStairs 与 O(n) 递推对拍 0..45");
    check(Code03_ClimbingStairs::climbStairs(45) == 1836311903, "climbStairs(45) == 1836311903");
}

// ---------------- 5. 泰波那契 ----------------
static void testTribonacci() {
    check(Code04_TribonacciNumber::tribonacci(0) == 0, "tribonacci(0) == 0");
    check(Code04_TribonacciNumber::tribonacci(1) == 1, "tribonacci(1) == 1");
    check(Code04_TribonacciNumber::tribonacci(2) == 1, "tribonacci(2) == 1");
    check(Code04_TribonacciNumber::tribonacci(4) == 4, "tribonacci(4) == 4（力扣样例）");

    vector<long long> t(38);
    t[0] = 0;
    t[1] = 1;
    t[2] = 1;
    for (int i = 3; i <= 37; i++) {
        t[i] = t[i - 1] + t[i - 2] + t[i - 3];
    }
    bool ok = true;
    for (int n = 0; n <= 37; n++) {
        int got = Code04_TribonacciNumber::tribonacci(n);
        if (got != (int) t[n]) {
            ok = false;
            cout << "  差异: tribonacci(" << n << ")=" << got << " exp=" << t[n] << "\n";
        }
    }
    check(ok, "tribonacci 与 O(n) 递推对拍 0..37");
    check(Code04_TribonacciNumber::tribonacci(25) == 1389537, "tribonacci(25) == 1389537（力扣样例）");
    check(Code04_TribonacciNumber::tribonacci(37) == 2082876103, "tribonacci(37) == 2082876103（int 上界附近）");
}

// ---------------- 6. 多米诺和托米诺 ----------------
static void testDomino() {
    const long long MOD = 1000000007LL;

    // 暴力铺砖 vs 矩阵快速幂：n = 1..12
    bool ok = true;
    for (int n = 1; n <= 12; n++) {
        int brute = Code05_DominoTromino::f(n, 0);
        int got = Code05_DominoTromino::numTilings(n);
        if (brute % MOD != got) {
            ok = false;
            cout << "  差异: n=" << n << " brute=" << brute << " numTilings=" << got << "\n";
        }
    }
    check(ok, "numTilings 与暴力 f(n,0) 对拍 1..12");

    // 与 O(n) 递推 dp[i] = 2*dp[i-1] + dp[i-3] 对拍 1..1000
    vector<long long> dp(1001, 0);
    dp[0] = 1;
    dp[1] = 1;
    dp[2] = 2;
    dp[3] = 5;
    for (int i = 4; i <= 1000; i++) {
        dp[i] = (2 * dp[i - 1] + dp[i - 3]) % MOD;
    }
    bool ok2 = true;
    for (int n = 1; n <= 1000; n++) {
        if (Code05_DominoTromino::numTilings(n) != (int) dp[n]) {
            ok2 = false;
            cout << "  差异: n=" << n << " numTilings=" << Code05_DominoTromino::numTilings(n)
                 << " dp=" << dp[n] << "\n";
            break;
        }
    }
    check(ok2, "numTilings 与 O(n) 递推到 1000");

    check(Code05_DominoTromino::numTilings(1) == 1, "numTilings(1) == 1");
    check(Code05_DominoTromino::numTilings(3) == 5, "numTilings(3) == 5（力扣样例）");
    check(Code05_DominoTromino::numTilings(4) == 11, "numTilings(4) == 11（力扣样例）");
    check(Code05_DominoTromino::numTilings(30) == 312342182, "numTilings(30) == 312342182（力扣样例）");
}

// ---------------- 7. 元音字母序列 ----------------
static void testVowels() {
    const long long MOD = 1000000007LL;

    // 独立 DP：na = e+i+u, ne = a+i, ni = e+o, no = i, nu = i+o
    vector<long long> dp(20001, 0);
    long long a = 1, e = 1, i = 1, o = 1, u = 1;
    dp[1] = 5;
    for (int n = 2; n <= 20000; n++) {
        long long na = (e + i + u) % MOD;
        long long ne = (a + i) % MOD;
        long long ni = (e + o) % MOD;
        long long no = i % MOD;
        long long nu = (i + o) % MOD;
        a = na;
        e = ne;
        i = ni;
        o = no;
        u = nu;
        dp[n] = (a + e + i + o + u) % MOD;
    }
    bool ok = true;
    for (int n = 1; n <= 2000; n++) {
        int got = Code06_CountVowelsPermutation::countVowelPermutation(n);
        if (got != (int) dp[n]) {
            ok = false;
            cout << "  差异: n=" << n << " got=" << got << " dp=" << dp[n] << "\n";
            break;
        }
    }
    check(ok, "countVowelPermutation 与 5 状态 DP 对拍 1..2000");
    check(Code06_CountVowelsPermutation::countVowelPermutation(20000) == (int) dp[20000],
          "countVowelPermutation(20000) 与 DP 一致（数据上界）");
    check(Code06_CountVowelsPermutation::countVowelPermutation(1) == 5, "countVowelPermutation(1) == 5");
    check(Code06_CountVowelsPermutation::countVowelPermutation(2) == 10, "countVowelPermutation(2) == 10");
    check(Code06_CountVowelsPermutation::countVowelPermutation(5) == 68, "countVowelPermutation(5) == 68（力扣样例）");
}

// ---------------- 8. 学生出勤记录 II ----------------
// 全枚举：长度 n 的所有 3^n 个串，数合法的
static long long bruteAttendance(int n) {
    long long total = 1;
    for (int i = 0; i < n; i++) {
        total *= 3;
    }
    long long cnt = 0;
    vector<int> s(n, 0);
    for (long long mask = 0; mask < total; mask++) {
        long long x = mask;
        int cntA = 0;
        int runL = 0;
        int maxRunL = 0;
        for (int i = 0; i < n; i++) {
            s[i] = (int) (x % 3); // 0=P, 1=L, 2=A
            x /= 3;
        }
        for (int i = 0; i < n; i++) {
            if (s[i] == 2) {
                cntA++;
                runL = 0;
            } else if (s[i] == 1) {
                runL++;
                maxRunL = max(maxRunL, runL);
            } else {
                runL = 0;
            }
        }
        if (cntA < 2 && maxRunL < 3) {
            cnt++;
        }
    }
    return cnt;
}

static void testAttendance() {
    const long long MOD = 1000000007LL;

    // 独立 DP：(A 的个数 0/1, 结尾连续 L 0/1/2)
    vector<long long> dp(20001, 0);
    long long cur[2][3] = { { 1, 1, 0 }, { 1, 0, 0 } }; // 长度 1：P, L, A
    dp[1] = 3;
    for (int n = 2; n <= 20000; n++) {
        long long nxt[2][3] = { { 0, 0, 0 }, { 0, 0, 0 } };
        for (int ac = 0; ac < 2; ac++) {
            for (int l = 0; l < 3; l++) {
                long long v = cur[ac][l];
                if (v == 0) {
                    continue;
                }
                // 追加 P
                nxt[ac][0] = (nxt[ac][0] + v) % MOD;
                // 追加 L
                if (l < 2) {
                    nxt[ac][l + 1] = (nxt[ac][l + 1] + v) % MOD;
                }
                // 追加 A
                if (ac == 0) {
                    nxt[1][0] = (nxt[1][0] + v) % MOD;
                }
            }
        }
        for (int ac = 0; ac < 2; ac++) {
            for (int l = 0; l < 3; l++) {
                cur[ac][l] = nxt[ac][l];
            }
        }
        long long s = 0;
        for (int ac = 0; ac < 2; ac++) {
            for (int l = 0; l < 3; l++) {
                s = (s + cur[ac][l]) % MOD;
            }
        }
        dp[n] = s;
    }

    // 先用 3^n 全枚举验证 DP 本身（n <= 9）
    bool okBrute = true;
    for (int n = 1; n <= 9; n++) {
        if (bruteAttendance(n) != dp[n]) {
            okBrute = false;
            cout << "  差异(DP vs 枚举): n=" << n << " 枚举=" << bruteAttendance(n) << " DP=" << dp[n] << "\n";
        }
    }
    check(okBrute, "6 状态 DP 与 3^n 全枚举对拍 1..9");

    // 矩阵快速幂 vs 6 状态 DP
    bool ok = true;
    for (int n = 1; n <= 2000; n++) {
        int got = Code07_StudentAttendanceRecordII::checkRecord(n);
        if (got != (int) dp[n]) {
            ok = false;
            cout << "  差异: n=" << n << " got=" << got << " dp=" << dp[n] << "\n";
            break;
        }
    }
    check(ok, "checkRecord 与 6 状态 DP 对拍 1..2000");
    check(Code07_StudentAttendanceRecordII::checkRecord(20000) == (int) dp[20000],
          "checkRecord(20000) 与 DP 一致（数据上界附近）");
    check(Code07_StudentAttendanceRecordII::checkRecord(1) == 3, "checkRecord(1) == 3");
    check(Code07_StudentAttendanceRecordII::checkRecord(2) == 8, "checkRecord(2) == 8（力扣样例）");
    check(Code07_StudentAttendanceRecordII::checkRecord(10101) == 183236316,
          "checkRecord(10101) == 183236316（力扣样例）");
}

int main() {
    testQuickPower();
    testBigShow();
    testFibonacci();
    testClimbingStairs();
    testTribonacci();
    testDomino();
    testVowels();
    testAttendance();

    cout << "checks = " << g_checks << ", fail = " << g_fail << "\n";
    if (g_fail == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "NOT ALL PASS\n";
    return 1;
}