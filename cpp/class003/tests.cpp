// ============================================================
// 第 003 集【入门】二进制和位运算  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe    期望输出 all pass
// ============================================================
#define NO_MAIN
#include "BinarySystem.cpp"

static int failed = 0;

#define CHECK(cond, what)                                          \
    do {                                                           \
        if (!(cond)) {                                             \
            ++failed;                                              \
            ostringstream failMsg_;                                \
            failMsg_ << what;                                      \
            cout << "FAIL: " << failMsg_.str()                     \
                 << "  (line " << __LINE__ << ")\n";               \
        }                                                          \
    } while (0)

// 独立参考实现：用无符号位运算逐位取，不经过 printBinary 的任何逻辑
static string refBinary(int num) {
    uint32_t u = (uint32_t)num;
    string s;
    s.reserve(32);
    for (int i = 31; i >= 0; --i) {
        s.push_back(((u >> i) & 1u) ? '1' : '0');
    }
    return s;
}

// 捕获 printBinary 的输出，和参考串比较
static string capturePrint(int num) {
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());
    BinarySystem::printBinary(num);
    cout.rdbuf(old);
    string s = oss.str();
    // 去掉末尾换行
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
    return s;
}

static string captureBoolCall(bool (*fn)()) {
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());
    bool r = fn();
    cout.rdbuf(old);
    (void)r;
    return oss.str();
}

static void testPrintBinary() {
    const int edges[] = {
        0, 1, -1, 2, -2, 78, -6, 10, 12, 26,
        INT_MAX, INT_MAX - 1, INT_MIN, INT_MIN + 1,
        -12345678, 12345678, 0x0F0F0F0F, (int)0xF0F0F0F0u,
        0x55555555, (int)0xAAAAAAAAu, 0x7FFFFFFF
    };
    for (int v : edges) {
        CHECK(capturePrint(v) == refBinary(v), "printBinary edge " << v);
        CHECK(capturePrint(v).size() == 32, "printBinary length " << v);
    }
    // 随机 20000 个 int 全量对拍
    mt19937 rng(20261211);
    for (int t = 0; t < 20000; ++t) {
        int v = (int)(uint32_t)rng();
        string got = capturePrint(v);
        if (got != refBinary(v)) {
            CHECK(false, "printBinary random " << v << " got " << got
                                              << " want " << refBinary(v));
            if (failed > 5) return;
        }
    }
    // 单位置位：第 i 位必须恰好是 1，其余为 0
    for (int i = 0; i < 32; ++i) {
        string s = capturePrint((int)(1u << i));
        string want(32, '0');
        want[31 - i] = '1';
        CHECK(s == want, "single bit " << i);
    }
}

static void testShift() {
    // 非负数的 >> 等价于除法
    const int nonNeg[] = {0, 1, 2, 3, 26, 78, 1024, 123456789, INT_MAX};
    for (int v : nonNeg) {
        for (int k = 0; k <= 30; ++k) {
            CHECK((v >> k) == v / (1 << k), "arith shift " << v << " >> " << k);
            CHECK((int)((uint32_t)v >> k) == v / (1 << k),
                  "logical shift nonneg " << v << " >> " << k);
        }
    }
    // 负数的逻辑右移：高位补 0，结果一定是非负数，且等于无符号参考
    const int negs[] = {-1, -6, -12345678, INT_MIN, INT_MIN + 1, (int)0x80000001u};
    for (int v : negs) {
        for (int k = 0; k <= 31; ++k) {
            int got = (int)((uint32_t)v >> k);
            // k == 0 时位模式不变，负数转回来仍是负数，只有 k >= 1 才必然非负
            if (k > 0) CHECK(got >= 0, "logical shift sign " << v << " >> " << k);
            CHECK((uint32_t)got == ((uint32_t)v >> k),
                  "logical shift value " << v << " >> " << k);
        }
        // 负数算术右移：符号位保持，只对最高位段判断，不假设具体实现值
        CHECK((v >> 31) == -1, "arith shift neg sign " << v);
    }
    // 原演示里的 j = 0b11110000000000000000000000000000 就是 -268435456
    int j = (int)0b11110000000000000000000000000000u;
    CHECK(j == -268435456, "j literal");
    CHECK((j >> 2) == -67108864, "j arith");
    CHECK((int)((uint32_t)j >> 2) == 0x3C000000, "j logical");
    // 非负数 << k == *2^k
    const int pos[] = {1, 10, 26, 78, 1234};
    for (int v : pos) {
        for (int k = 0; k <= 15; ++k) {
            CHECK((v << k) == v * (1 << k), "left shift " << v << " << " << k);
        }
    }
}

static void testNegateComplement() {
    const int edges[] = {0, 1, -1, 78, -6, INT_MAX, INT_MIN, INT_MIN + 1,
                         -12345678, 987654321};
    for (int v : edges) {
        // Java 里 -MIN_VALUE 溢出回绕还是 MIN_VALUE，所以 INT_MIN 要单独当期望值
        long long want = (v == INT_MIN) ? (long long)INT_MIN : -(long long)v;
        int neg = (int)(0u - (uint32_t)v);
        CHECK((long long)neg == want, "negate " << v);
        int comp = (int)((uint32_t)(~v) + 1u);
        CHECK((long long)comp == want, "~x+1 " << v);
        CHECK((int)((uint32_t)(~v) + 1u) == (int)(0u - (uint32_t)v),
              "~x+1 == -x " << v);
    }
    // MIN_VALUE 的相反数还是自己
    CHECK((int)(0u - (uint32_t)INT_MIN) == INT_MIN, "negate INT_MIN");
    CHECK((int)((uint32_t)(~INT_MIN) + 1u) == INT_MIN, "~INT_MIN+1");
}

static void testBitOps() {
    mt19937 rng(777);
    for (int t = 0; t < 5000; ++t) {
        int a = (int)(uint32_t)rng();
        int b = (int)(uint32_t)rng();
        uint32_t ua = (uint32_t)a, ub = (uint32_t)b;
        CHECK((uint32_t)(a | b) == (ua | ub), "or " << a << "," << b);
        CHECK((uint32_t)(a & b) == (ua & ub), "and " << a << "," << b);
        CHECK((uint32_t)(a ^ b) == (ua ^ ub), "xor " << a << "," << b);
        // 恒等式：a ^ b == (a | b) - (a & b)，用位运算验证不等于逻辑
        CHECK((a ^ b) == ((a | b) - (a & b)), "xor identity " << a << "," << b);
    }
    // 演示用的 g、h
    int g = 0b0001010, h = 0b0001100;
    CHECK((g | h) == 0b0001110, "g|h");
    CHECK((g & h) == 0b0001000, "g&h");
    CHECK((g ^ h) == 0b0000110, "g^h");
}

static void testBooleanEvaluation() {
    // | 与 & 两侧都会求值：两个函数的输出都要出现
    string s1 = captureBoolCall(&BinarySystem::returnTrue);
    CHECK(s1.find("进入了returnTrue函数") != string::npos, "returnTrue output");
    string s0 = captureBoolCall(&BinarySystem::returnFalse);
    CHECK(s0.find("进入了returnFalse函数") != string::npos, "returnFalse output");

    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());
    bool r1 = BinarySystem::returnTrue();
    bool r0 = BinarySystem::returnFalse();
    cout.rdbuf(old);
    CHECK(r1 == true, "returnTrue value");
    CHECK(r0 == false, "returnFalse value");
    CHECK(oss.str().find("进入了returnTrue函数") != string::npos,
          "returnTrue captured output");
    CHECK(oss.str().find("进入了returnFalse函数") != string::npos,
          "returnFalse captured output");
    // ||、&& 的短路：左侧已决定结果时右侧不执行
    // 这里只验证布尔真值表，短路现象由 demo 的输出顺序体现（不做副作用断言）
    bool t = true, f = false;
    CHECK((t | f) == true, "true|false");
    CHECK((t & f) == false, "true&false");
    CHECK((t || f) == true, "true||false");
    CHECK((t && f) == false, "true&&false");
    CHECK((t ^ f) == true, "true^false");
    CHECK((f ^ f) == false, "false^false");
}

static void testLiteral() {
    int c = 0b1001110;
    CHECK(c == 78, "binary literal 0b1001110");
    int d = 0x4e;
    CHECK(d == 78, "hex literal 0x4e");
    int i = 0b0011010;
    CHECK(i == 26, "binary literal 0b0011010");
    CHECK((i << 1) == 52, "i<<1");
    CHECK((i << 2) == 104, "i<<2");
    CHECK((i << 3) == 208, "i<<3");
    CHECK((i >> 2) == 6, "i>>2");
    int k = 10;
    CHECK((k << 1) == 20 && (k << 2) == 40 && (k << 3) == 80, "k<<");
    CHECK((k >> 1) == 5 && (k >> 2) == 2 && (k >> 3) == 1, "k>>");
}

int main() {
    testPrintBinary();
    testShift();
    testNegateComplement();
    testBitOps();
    testBooleanEvaluation();
    testLiteral();

    if (failed == 0) {
        cout << "all pass" << endl;
        return 0;
    }
    cout << failed << " check(s) failed" << endl;
    return 1;
}