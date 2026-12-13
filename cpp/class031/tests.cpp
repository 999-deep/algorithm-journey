// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  tests.cpp
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests  期望输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_PowerOfTwo.cpp"
#include "Code02_PowerOfThree.cpp"
#include "Code03_Near2power.cpp"
#include "Code04_LeftToRightAnd.cpp"
#include "Code05_ReverseBits.cpp"
#include "Code06_CountOnesBinarySystem.cpp"

#include <random>

using namespace std;

static int g_fail = 0;

static void check(bool ok, const string &what) {
    if (!ok) {
        cout << "FAIL: " << what << '\n';
        ++g_fail;
    }
}

// ---------- 暴力实现 ----------
static bool brutePowerOfTwo(int n) {
    if (n <= 0) return false;
    while (n % 2 == 0) n /= 2;
    return n == 1;
}

static bool brutePowerOfThree(int n) {
    if (n <= 0) return false;
    while (n % 3 == 0) n /= 3;
    return n == 1;
}

// 暴力：从 1 开始一直乘 2，用 long long 防溢出
static int bruteNear2power(int n) {
    if (n <= 0) return 1;
    long long p = 1;
    while (p < n) p <<= 1;
    if (p > INT_MAX) return INT_MIN;
    return static_cast<int>(p);
}

// 暴力：区间逐个数按位与（只用于小区间）
static int bruteRangeAnd(int left, int right) {
    int r = left;
    for (long long v = (long long)left + 1; v <= right; ++v) r &= (int)v;
    return r;
}

// 独立实现：左右一起右移，记录移了多少位再补回来
static int altRangeAnd(int left, int right) {
    int shift = 0;
    while (left < right) {
        left >>= 1;
        right >>= 1;
        ++shift;
    }
    return left << shift;
}

// 暴力：逐位翻转
static uint32_t bruteReverseBits(uint32_t x) {
    uint32_t r = 0;
    for (int i = 0; i < 32; ++i) {
        r = (r << 1) | (x & 1u);
        x >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ===== 1. 2 的幂 =====
    for (int n = -1000; n <= (1 << 20); ++n) {
        check(Code01_PowerOfTwo::isPowerOfTwo(n) == brutePowerOfTwo(n),
              "PowerOfTwo " + to_string(n));
    }
    check(Code01_PowerOfTwo::isPowerOfTwo(1), "PowerOfTwo 1");
    check(!Code01_PowerOfTwo::isPowerOfTwo(0), "PowerOfTwo 0");
    check(Code01_PowerOfTwo::isPowerOfTwo(1 << 30), "PowerOfTwo 2^30");
    check(!Code01_PowerOfTwo::isPowerOfTwo(INT_MIN), "PowerOfTwo INT_MIN");
    check(!Code01_PowerOfTwo::isPowerOfTwo(INT_MAX), "PowerOfTwo INT_MAX");
    check(Code01_PowerOfTwo::isPowerOfTwo(65536), "PowerOfTwo 65536");
    check(!Code01_PowerOfTwo::isPowerOfTwo(65535), "PowerOfTwo 65535");

    // ===== 2. 3 的幂 =====
    for (int n = -1000; n <= (1 << 20); ++n) {
        check(Code02_PowerOfThree::isPowerOfThree(n) == brutePowerOfThree(n),
              "PowerOfThree " + to_string(n));
    }
    check(Code02_PowerOfThree::isPowerOfThree(1), "PowerOfThree 1");
    check(!Code02_PowerOfThree::isPowerOfThree(0), "PowerOfThree 0");
    check(Code02_PowerOfThree::isPowerOfThree(1162261467), "PowerOfThree 3^19");
    // 3^20 超出 int，最小负的 3 的幂也要判负
    check(!Code02_PowerOfThree::isPowerOfThree(-3), "PowerOfThree -3");
    check(Code02_PowerOfThree::isPowerOfThree(387420489), "PowerOfThree 3^18");
    check(!Code02_PowerOfThree::isPowerOfThree(45), "PowerOfThree 45");

    // ===== 3. near2power =====
    for (int n = 0; n <= 200000; ++n) {
        check(Code03_Near2power::near2power(n) == bruteNear2power(n),
              "near2power " + to_string(n));
    }
    // 2 的幂边界
    for (int k = 0; k <= 30; ++k) {
        int p = 1 << k;
        check(Code03_Near2power::near2power(p) == p, "near2power pow2 " + to_string(p));
        if (p > 1) {
            // p = 2 时 p - 1 = 1 本身就是 2 的幂，答案应为 1 而不是 2
            int expectPrev = (p == 2 ? 1 : p);
            check(Code03_Near2power::near2power(p - 1) == expectPrev,
                  "near2power pow2-1 " + to_string(p - 1));
            check(Code03_Near2power::near2power(p + 1) == (k == 30 ? INT_MIN : (p << 1)),
                  "near2power pow2+1 " + to_string(p + 1));
        }
    }
    // 最大边界：INT_MAX 需要 2^31，按约定返回 INT_MIN
    check(Code03_Near2power::near2power(INT_MAX) == INT_MIN, "near2power INT_MAX");
    check(Code03_Near2power::near2power(INT_MAX - 1) == INT_MIN, "near2power INT_MAX-1");
    check(Code03_Near2power::near2power(1 << 30) == (1 << 30), "near2power 2^30");
    check(Code03_Near2power::near2power(0) == 1, "near2power 0");
    check(Code03_Near2power::near2power(-5) == 1, "near2power -5");

    // ===== 4. 区间按位与 =====
    for (int l = 0; l <= 300; ++l) {
        for (int r = l; r <= 400; ++r) {
            check(Code04_LeftToRightAnd::rangeBitwiseAnd(l, r) == bruteRangeAnd(l, r),
                  "rangeAnd " + to_string(l) + "," + to_string(r));
        }
    }
    // 大区间：用独立实现交叉验证
    mt19937 rng(20261211);
    for (int it = 0; it < 200000; ++it) {
        int l = (int)(rng() & 0x7fffffffu);
        int r = (int)(rng() & 0x7fffffffu);
        if (l > r) swap(l, r);
        check(Code04_LeftToRightAnd::rangeBitwiseAnd(l, r) == altRangeAnd(l, r),
              "rangeAnd big " + to_string(l) + "," + to_string(r));
    }
    check(Code04_LeftToRightAnd::rangeBitwiseAnd(0, INT_MAX) == 0, "rangeAnd full");
    check(Code04_LeftToRightAnd::rangeBitwiseAnd(INT_MAX, INT_MAX) == INT_MAX,
          "rangeAnd single max");
    check(Code04_LeftToRightAnd::rangeBitwiseAnd(5, 7) == 4, "rangeAnd 5..7");
    check(Code04_LeftToRightAnd::rangeBitwiseAnd(1, 1) == 1, "rangeAnd 1..1");

    // ===== 5. 翻转二进制位 =====
    for (int it = 0; it < 200000; ++it) {
        uint32_t x = rng();
        uint32_t got = (uint32_t)Code05_ReverseBits::reverseBits((int)x);
        uint32_t exp = bruteReverseBits(x);
        check(got == exp, "reverseBits " + to_string(x));
    }
    check(Code05_ReverseBits::reverseBits(43261596) == 964176192, "reverseBits leetcode 样例");
    check(Code05_ReverseBits::reverseBits(0) == 0, "reverseBits 0");
    check(Code05_ReverseBits::reverseBits(-1) == -1, "reverseBits -1");
    check(Code05_ReverseBits::reverseBits(1) == INT_MIN, "reverseBits 1");
    check(Code05_ReverseBits::reverseBits(INT_MIN) == 1, "reverseBits INT_MIN");
    // 两次翻转应还原
    for (int it = 0; it < 100000; ++it) {
        int x = (int)rng();
        check(Code05_ReverseBits::reverseBits(Code05_ReverseBits::reverseBits(x)) == x,
              "reverseBits involution " + to_string(x));
    }

    // ===== 6. 二进制中 1 的个数 / 汉明距离 =====
    for (int it = 0; it < 200000; ++it) {
        int x = (int)rng();
        check(Code06_CountOnesBinarySystem::cntOnes(x) == __builtin_popcount((unsigned)x),
              "cntOnes " + to_string(x));
    }
    check(Code06_CountOnesBinarySystem::cntOnes(0) == 0, "cntOnes 0");
    check(Code06_CountOnesBinarySystem::cntOnes(-1) == 32, "cntOnes -1");
    check(Code06_CountOnesBinarySystem::cntOnes(INT_MIN) == 1, "cntOnes INT_MIN");
    check(Code06_CountOnesBinarySystem::cntOnes(INT_MAX) == 31, "cntOnes INT_MAX");
    for (int it = 0; it < 200000; ++it) {
        int x = (int)rng(), y = (int)rng();
        int exp = __builtin_popcount((unsigned)(x ^ y));
        check(Code06_CountOnesBinarySystem::hammingDistance(x, y) == exp,
              "hammingDistance " + to_string(x) + "," + to_string(y));
    }
    check(Code06_CountOnesBinarySystem::hammingDistance(1, 4) == 2, "hamming 1,4");
    check(Code06_CountOnesBinarySystem::hammingDistance(3, 1) == 1, "hamming 3,1");

    if (g_fail == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << g_fail << " case(s) failed\n";
    return 1;
}