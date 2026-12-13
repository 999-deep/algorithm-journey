// ============================================================
// 第 147 集【卡特兰数】· tests.cpp
// 用 #define NO_MAIN 后 include 本集所有 cpp，做暴力对拍与最大边界检查。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN

#include "Code01_Catalan.cpp"
#include "Code02_CircleLine.cpp"
#include "Code03_RedMore.cpp"
#include "Code04_UniqueTrees.cpp"
#include "Code05_FunnySequence.cpp"
#include "Code06_GenerateString.cpp"
#include "Code07_Skyline.cpp"
#include "Code08_TreehouseLadder.cpp"
#include "Code09_LeafExpectation.cpp"

static int fails = 0;
static long long checks = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        checks++;                                                          \
        if (!(cond)) {                                                     \
            fails++;                                                       \
            cout << "FAIL line " << __LINE__ << " : " << #cond << "\n";    \
        }                                                                  \
    } while (0)

// ---------------- 基础工具 ----------------

static long long powmod(long long x, long long e, long long mod) {
    if (mod == 1) {
        return 0;
    }
    long long ans = 1 % mod;
    x %= mod;
    while (e > 0) {
        if (e & 1) {
            ans = ans * x % mod;
        }
        x = x * x % mod;
        e >>= 1;
    }
    return ans;
}

// 全局质数表（只增不减），供「质因子指数法」独立求卡特兰数
static vector<int> allPrimes;
static int sieveLimit = 1;

static void ensureSieve(int n) {
    if (n <= sieveLimit) {
        return;
    }
    sieveLimit = max(n, sieveLimit);
    vector<bool> comp(sieveLimit + 1, false);
    allPrimes.clear();
    for (int i = 2; i <= sieveLimit; i++) {
        if (!comp[i]) {
            allPrimes.push_back(i);
            if ((long long) i * i <= sieveLimit) {
                for (long long j = 1LL * i * i; j <= sieveLimit; j += i) {
                    comp[(size_t) j] = true;
                }
            }
        }
    }
}

// 勒让德公式：n! 中质数 p 的指数
static long long legendre(int n, int p) {
    long long s = 0;
    long long q = p;
    while (q <= n) {
        s += n / q;
        q *= p;
    }
    return s;
}

// 与任何一份实现都无关的独立算法：
// 卡特兰数 = (2n)! / (n! (n+1)!)，逐个质数算指数，再用快速幂乘起来
static long long catalanModFactor(int n, long long mod) {
    if (mod == 1) {
        return 0;
    }
    ensureSieve(2 * n);
    long long ans = 1 % mod;
    for (int p : allPrimes) {
        if (p > 2 * n) {
            break;
        }
        long long e = legendre(2 * n, p) - 2LL * legendre(n, p);
        int t = n + 1;
        while (t % p == 0) {
            e--;
            t /= p;
        }
        if (e != 0) {
            ans = ans * powmod(p, e, mod) % mod;
        }
    }
    return ans;
}

// 用 Code08 的大整数求精确组合数 C(N, K)
static string binomExact(int N, int K) {
    if (K > N - K) {
        K = N - K;
    }
    Code08_TreehouseLadder::BigUInt r(1);
    for (int i = 1; i <= K; i++) {
        r.mulSmall(N - K + i);
        r.divSmall(i);
    }
    return r.str();
}

static long long modOfString(const string& s, long long mod) {
    long long r = 0;
    for (char c : s) {
        r = (r * 10 + (c - '0')) % mod;
    }
    return r;
}

// 精确卡特兰数（unsigned long long，只到 n = 35，再大就溢出）
static vector<unsigned long long> exactCatalan(int upTo) {
    vector<unsigned long long> f(upTo + 1, 0);
    f[0] = 1;
    for (int i = 1; i <= upTo; i++) {
        for (int l = 0; l < i; l++) {
            f[i] += f[l] * f[i - 1 - l];
        }
    }
    return f;
}

// 全排列暴力：把 n+m 个位置里选 m 个放 0 的所有方案枚举一遍，检查前缀条件
static long long bruteGenerateString(int n, int m) {
    int len = n + m;
    long long ways = 0;
    for (int mask = 0; mask < (1 << len); mask++) {
        if (__builtin_popcount((unsigned) mask) != m) {
            continue;
        }
        int ones = 0, zeros = 0;
        bool ok = true;
        for (int i = 0; i < len; i++) {
            if (mask >> i & 1) {
                zeros++;
            } else {
                ones++;
            }
            if (ones < zeros) {
                ok = false;
                break;
            }
        }
        if (ok) {
            ways++;
        }
    }
    return ways;
}

// 暴力数「进栈顺序 1..n 的出栈顺序」的种数
static long long bruteStack(int pushed, int popped, int n) {
    if (popped == n) {
        return 1;
    }
    long long ways = 0;
    if (pushed < n) {
        ways += bruteStack(pushed + 1, popped, n);
    }
    if (popped < pushed) {
        ways += bruteStack(pushed, popped + 1, n);
    }
    return ways;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 卡特兰数前 20 项（OEIS A000108）
    const long long CAT[20] = {1LL,        1LL,        2LL,         5LL,          14LL,
                               42LL,       132LL,      429LL,       1430LL,       4862LL,
                               16796LL,    58786LL,    208012LL,    742900LL,     2674440LL,
                               9694845LL,  35357670LL, 129644790LL, 477638700LL,  1767263190LL};

    // ------------------------------------------------------------
    // 1. Code01：四个公式互相对拍 + 与已知卡特兰数对拍 + 与质因子法对拍
    // ------------------------------------------------------------
    for (int n = 1; n <= 19; n++) {
        // n >= 19 时卡特兰数已超过 10^9+7，模版给出的是取模后的值
        CHECK(Code01_Catalan::compute1(n) == CAT[n] % Code01_Catalan::MOD);
        CHECK(Code01_Catalan::compute2(n) == CAT[n] % Code01_Catalan::MOD);
        CHECK(Code01_Catalan::compute3(n) == CAT[n] % Code01_Catalan::MOD);
        CHECK(Code01_Catalan::compute4(n) == CAT[n] % Code01_Catalan::MOD);
    }
    for (int n = 1; n <= 300; n++) {
        long long a = Code01_Catalan::compute1(n);
        CHECK(a == Code01_Catalan::compute2(n));
        CHECK(a == Code01_Catalan::compute3(n));
        CHECK(a == Code01_Catalan::compute4(n));
        CHECK(a == catalanModFactor(n, Code01_Catalan::MOD));
        CHECK(a >= 0 && a < Code01_Catalan::MOD);
    }
    // 暴搜出栈序列：n <= 7
    for (int n = 1; n <= 7; n++) {
        CHECK(bruteStack(0, 0, n) == CAT[n]);
        CHECK((long long) Code01_Catalan::compute1(n) == bruteStack(0, 0, n));
    }
    // 大边界：n = 300000（公式1 的 2n 不超过 MAXN - 1）
    CHECK(Code01_Catalan::compute1(300000) == catalanModFactor(300000, Code01_Catalan::MOD));

    // ------------------------------------------------------------
    // 2. Code02：MOD = 10^8 + 7，n <= 2999
    // ------------------------------------------------------------
    for (int n = 1; n <= 10; n++) {
        CHECK(Code02_CircleLine::compute(n) == CAT[n]);
    }
    for (int n = 1; n <= 2999; n++) {
        long long a = Code02_CircleLine::compute(n);
        CHECK(a == catalanModFactor(n, Code02_CircleLine::MOD));
        CHECK(a >= 0 && a < Code02_CircleLine::MOD);
    }
    CHECK(Code02_CircleLine::compute(1) == 1);

    // ------------------------------------------------------------
    // 3. Code03：MOD = 100（合数，不能用逆元）
    // ------------------------------------------------------------
    for (int n = 1; n <= 100; n++) {
        long long a = Code03_RedMore::compute(n);
        CHECK(a == catalanModFactor(n, Code03_RedMore::MOD));
    }
    CHECK(Code03_RedMore::compute(1) == 1);
    CHECK(Code03_RedMore::compute(3) == 5);

    // ------------------------------------------------------------
    // 4. Code04：n <= 19，int 不溢出
    // ------------------------------------------------------------
    for (int n = 1; n <= 19; n++) {
        CHECK(Code04_UniqueTrees::numTrees(n) == (int) CAT[n]);
    }
    CHECK(Code04_UniqueTrees::numTrees(19) == 1767263190);

    // ------------------------------------------------------------
    // 5. Code05：任意模数（可能非质数）的卡特兰数，n <= 10^6
    // ------------------------------------------------------------
    const long long mods[] = {1LL, 2LL, 7LL, 100LL, 1000000007LL, 20100403LL,
                              999999937LL, 1000000000LL, 999999999LL, 536870912LL};
    for (int n = 1; n <= 40; n++) {
        for (long long mod : mods) {
            long long a = Code05_FunnySequence::compute(n, (int) mod);
            CHECK(a == catalanModFactor(n, mod));
        }
    }
    CHECK(Code05_FunnySequence::compute(1, 1000000007) == 1);
    CHECK(Code05_FunnySequence::compute(2, 1000000007) == 2);
    CHECK(Code05_FunnySequence::compute(500, 999999937) == catalanModFactor(500, 999999937));
    CHECK(Code05_FunnySequence::compute(1000, 20100403) == catalanModFactor(1000, 20100403));
    CHECK(Code05_FunnySequence::compute(100000, 1000000007) ==
          catalanModFactor(100000, 1000000007));
    // 最大边界：n = 10^6
    CHECK(Code05_FunnySequence::compute(1000000, 1000000007) ==
          catalanModFactor(1000000, 1000000007));
    CHECK(Code05_FunnySequence::compute(1000000, 1000000000) ==
          catalanModFactor(1000000, 1000000000));

    // ------------------------------------------------------------
    // 6. Code06：n 个 1、m 个 0，前缀 1 不少于 0，MOD = 20100403
    // ------------------------------------------------------------
    for (int n = 1; n <= 8; n++) {
        for (int m = 1; m <= n; m++) {
            long long brute = bruteGenerateString(n, m);
            long long got = Code06_GenerateString::compute(n, m);
            CHECK((unsigned long long) got == (unsigned long long) brute);
        }
    }
    // 与精确组合数 C(n+m,m) - C(n+m,m-1) 对拍（n, m <= 40）
    for (int n = 1; n <= 40; n++) {
        for (int m = 1; m <= n; m++) {
            long long hi = modOfString(binomExact(n + m, m), Code06_GenerateString::MOD);
            long long lo = modOfString(binomExact(n + m, m - 1), Code06_GenerateString::MOD);
            long long want = ((hi - lo) % Code06_GenerateString::MOD +
                              Code06_GenerateString::MOD) % Code06_GenerateString::MOD;
            CHECK(Code06_GenerateString::compute(n, m) == want);
        }
    }
    CHECK(Code06_GenerateString::compute(1, 1) == 1);
    CHECK(Code06_GenerateString::compute(2, 2) == 2);
    // 最大边界：n = m = 10^6（只检查不越界、结果在模范围内）
    {
        long long a = Code06_GenerateString::compute(1000000, 1000000);
        CHECK(a >= 0 && a < Code06_GenerateString::MOD);
    }

    // ------------------------------------------------------------
    // 7. Code07：SKYLINE，MOD = 10^6，n <= 1000
    // ------------------------------------------------------------
    Code07_Skyline::build();
    for (int n = 1; n <= 19; n++) {
        CHECK((long long) Code07_Skyline::f[n] == CAT[n] % Code07_Skyline::MOD);
    }
    for (int n = 1; n <= 1000; n++) {
        CHECK((long long) Code07_Skyline::f[n] ==
              catalanModFactor(n, Code07_Skyline::MOD));
    }
    CHECK(Code07_Skyline::f[0] == 1);

    // ------------------------------------------------------------
    // 8. Code08：不取模的精确大数，n <= 500
    // ------------------------------------------------------------
    vector<unsigned long long> exact = exactCatalan(35);
    for (int n = 1; n <= 35; n++) {
        CHECK(Code08_TreehouseLadder::compute(n) == to_string(exact[n]));
    }
    CHECK(Code08_TreehouseLadder::compute(1) == "1");
    CHECK(Code08_TreehouseLadder::compute(2) == "2");
    CHECK(Code08_TreehouseLadder::compute(3) == "5");
    // 大边界：n = 500，取模 10^9+7 与独立的质因子法比对
    {
        string big = Code08_TreehouseLadder::compute(500);
        CHECK(modOfString(big, 1000000007LL) == catalanModFactor(500, 1000000007LL));
        CHECK(big.size() == 297);  // catalan(500) 的十进制位数
    }

    // ------------------------------------------------------------
    // 9. Code09：叶子节点数的期望
    // ------------------------------------------------------------
    {
        // 用「结构数 + 叶子总数」的 DP 暴力算期望（与公式无关）
        const int LIM = 15;
        vector<double> shapes(LIM + 1, 0), leaves(LIM + 1, 0);
        shapes[0] = 1;
        // 空树不算叶子；单节点树本身就是叶子
        shapes[1] = 1;
        leaves[1] = 1;
        for (int i = 2; i <= LIM; i++) {
            for (int l = 0; l < i; l++) {
                int r = i - 1 - l;
                shapes[i] += shapes[l] * shapes[r];
                leaves[i] += leaves[l] * shapes[r] + shapes[l] * leaves[r];
            }
        }
        for (int n = 1; n <= LIM; n++) {
            double want = leaves[n] / shapes[n];
            double got = Code09_LeafExpectation::compute((double) n);
            CHECK(fabs(want - got) <= 1e-9 * max(1.0, fabs(want)));
        }
        CHECK(fabs(Code09_LeafExpectation::compute(1.0) - 1.0) < 1e-12);
        // n = 1 时 1 个节点、只有 1 种结构，叶子期望 = 1
        // 最大边界 n = 10^9
        double big = Code09_LeafExpectation::compute(1e9);
        CHECK(big > 2.4e8 && big < 2.6e8);
        CHECK(isfinite(big));
    }

    if (fails == 0) {
        cout << "all pass (" << checks << " checks)\n";
        return 0;
    }
    cout << fails << " FAILED of " << checks << " checks\n";
    return 1;
}