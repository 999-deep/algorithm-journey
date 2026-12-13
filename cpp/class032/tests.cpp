// ============================================================
// 第 032 集【必备】位图  ·  tests.cpp
// 对拍 + 边界测试：
//   1) Code01_Bitset：随机 add/remove/reverse 序列与 vector<char> 暴力模型对拍；
//      每个下标单独 add → 全校验 → remove → 校验（覆盖 num%32 == 31 的位）；
//   2) Code01_Bitset：n = 10^6 边界下 20 万次操作；
//   3) Code02_DesignBitsetTest：fix/unfix/flip + all/one/count/toString
//      与暴力模型逐操作对拍，覆盖 n = 1、字边界 31/32/33/64/65、n = 10^5；
//   4) Code02：初始全 0、flip 后整串翻转、all/one 的极端状态。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_Bitset.cpp"
#include "Code02_DesignBitsetTest.cpp"

#include <random>

static std::mt19937 rng(20261211);
static long long checks = 0;

static void fail(const string& what) {
    cout << "FAIL: " << what << "\n";
    exit(1);
}

// ================= Code01_Bitset 对拍 =================
static void checkCode01(int n, int ops, const string& tag) {
    Code01_Bitset::Bitset bitSet(n);
    vector<char> model(n, 0);

    for (int t = 0; t < ops; t++) {
        int number = (int)(rng() % (unsigned)n);
        unsigned decide = rng() % 3u;
        if (decide == 0) {
            bitSet.add(number);
            model[number] = 1;
        } else if (decide == 1) {
            bitSet.remove(number);
            model[number] = 0;
        } else {
            bitSet.reverse(number);
            model[number] ^= 1;
        }
        // 中途抽查，避免只在最后发现错误
        if (t % 997 == 0) {
            for (int i = 0; i < n; i++) {
                if (bitSet.contains(i) != (model[i] == 1)) {
                    fail(tag + " 中途不一致, 第 " + to_string(t) + " 步, 下标 " + to_string(i));
                }
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (bitSet.contains(i) != (model[i] == 1)) {
            fail(tag + " 结果不一致, 下标 " + to_string(i));
        }
    }
    checks++;
}

// 逐位 exhaustive：每次只开一位，全覆盖校验，再关掉
static void checkCode01OneBitAtATime(int n, const string& tag) {
    Code01_Bitset::Bitset bitSet(n);
    for (int i = 0; i < n; i++) {
        bitSet.add(i);
        for (int j = 0; j < n; j++) {
            bool expect = (i == j);
            if (bitSet.contains(j) != expect) {
                fail(tag + " add(" + to_string(i) + ") 后下标 " + to_string(j) + " 错");
            }
        }
        bitSet.remove(i);
        if (bitSet.contains(i)) {
            fail(tag + " remove(" + to_string(i) + ") 后仍存在");
        }
    }
    checks++;
}

// 自增幂等：add 两次、remove 两次、reverse 两次，验证位运算的位对应关系
static void checkCode01Idempotent(int n, const string& tag) {
    Code01_Bitset::Bitset bitSet(n);
    for (int i = 0; i < n; i++) {
        bitSet.add(i);
        bitSet.add(i);
        if (!bitSet.contains(i)) {
            fail(tag + " add 两次后下标 " + to_string(i) + " 不存在");
        }
        bitSet.reverse(i);
        bitSet.reverse(i);
        if (!bitSet.contains(i)) {
            fail(tag + " reverse 两次后下标 " + to_string(i) + " 状态没还原");
        }
        bitSet.remove(i);
        bitSet.remove(i);
        if (bitSet.contains(i)) {
            fail(tag + " remove 两次后下标 " + to_string(i) + " 仍存在");
        }
    }
    checks++;
}

// ================= Code02_DesignBitsetTest 暴力模型 =================
struct Model02 {
    vector<char> b;

    Model02(int n) : b(n, 0) {}
    void fix(int i) { b[i] = 1; }
    void unfix(int i) { b[i] = 0; }
    void flip() { for (auto& c : b) c ^= 1; }
    bool all() { for (char c : b) if (!c) return false; return true; }
    bool one() { for (char c : b) if (c) return true; return false; }
    int count() { int s = 0; for (char c : b) s += c; return s; }
    string toString() { string s; for (char c : b) s.push_back((char)('0' + c)); return s; }
};

static void checkCode02(int n, int ops, const string& tag) {
    Code02_DesignBitsetTest::Bitset bitSet(n);
    Model02 model(n);

    auto checkState = [&](const string& where) {
        if (bitSet.all() != model.all()) fail(tag + " all() 错 @" + where);
        if (bitSet.one() != model.one()) fail(tag + " one() 错 @" + where);
        if (bitSet.count() != model.count()) fail(tag + " count() 错 @" + where);
    };
    auto checkString = [&](const string& where) {
        string got = bitSet.toString();
        string expect = model.toString();
        if (got != expect) {
            fail(tag + " toString() 错 @" + where + " got=" + got.substr(0, 80) +
                 " expect=" + expect.substr(0, 80));
        }
    };

    checkState("初始");
    checkString("初始");

    for (int t = 0; t < ops; t++) {
        int i = (int)(rng() % (unsigned)n);
        unsigned decide = rng() % 3u;
        if (decide == 0) {
            bitSet.fix(i);
            model.fix(i);
        } else if (decide == 1) {
            bitSet.unfix(i);
            model.unfix(i);
        } else {
            bitSet.flip();
            model.flip();
        }
        checkState("第 " + to_string(t) + " 步");
        if (n <= 1000 || t % 251 == 0) {
            checkString("第 " + to_string(t) + " 步");
        }
    }
    checkString("结束");
    checks++;
}

int main() {
    ios::sync_with_stdio(false);

    // ---------- 1. Code01 小规模随机对拍 ----------
    for (int iter = 0; iter < 200; iter++) {
        int n = 1 + (int)(rng() % 200);
        checkCode01(n, 300, "Code01 随机#" + to_string(iter) + " n=" + to_string(n));
    }

    // 取遍 32 的边界附近（含 num % 32 == 31 的最高位）
    for (int n : {1, 2, 31, 32, 33, 63, 64, 65, 96, 127, 128, 129}) {
        checkCode01(n, 500, "Code01 字边界 n=" + to_string(n));
        checkCode01OneBitAtATime(n <= 65 ? n : 40, "Code01 逐位 n=" + to_string(n));
        checkCode01Idempotent(n, "Code01 幂等 n=" + to_string(n));
    }

    // ---------- 2. Code01 大边界 ----------
    checkCode01(1000, 20000, "Code01 n=1000");
    checkCode01(100000, 20000, "Code01 n=100000");
    checkCode01(1000000, 200000, "Code01 n=1000000");
    // 只开最高位（第 999999 位所在字的第 31 位）
    {
        const int n = 1000000;
        Code01_Bitset::Bitset bitSet(n);
        bitSet.add(n - 1);
        if (!bitSet.contains(n - 1)) fail("Code01 最高位 add 后不存在");
        for (int i = 0; i < n - 1; i += 9973) {
            if (bitSet.contains(i)) fail("Code01 最高位 add 污染了下标 " + to_string(i));
        }
        bitSet.reverse(n - 1);
        if (bitSet.contains(n - 1)) fail("Code01 最高位 reverse 后仍存在");
        bitSet.reverse(n - 1);
        if (!bitSet.contains(n - 1)) fail("Code01 最高位 reverse 两次没还原");
        bitSet.remove(n - 1);
        if (bitSet.contains(n - 1)) fail("Code01 最高位 remove 后仍存在");
        checks++;
    }

    // ---------- 3. Code02 小规模对拍 ----------
    for (int iter = 0; iter < 300; iter++) {
        int n = 1 + (int)(rng() % 70);
        checkCode02(n, 120, "Code02 随机#" + to_string(iter) + " n=" + to_string(n));
    }
    for (int n : {1, 2, 31, 32, 33, 63, 64, 65, 96, 127, 128, 129, 1000}) {
        checkCode02(n, 400, "Code02 字边界 n=" + to_string(n));
    }

    // ---------- 4. Code02 边界与极端状态 ----------
    {
        // 单点：fix / unfix / flip 的完整状态机
        Code02_DesignBitsetTest::Bitset bitSet(1);
        if (bitSet.all() || bitSet.one() || bitSet.count() != 0 || bitSet.toString() != "0") {
            fail("Code02 n=1 初始状态错");
        }
        bitSet.fix(0);
        if (!bitSet.all() || !bitSet.one() || bitSet.count() != 1 || bitSet.toString() != "1") {
            fail("Code02 n=1 fix 后状态错");
        }
        bitSet.flip();
        if (bitSet.all() || bitSet.one() || bitSet.count() != 0 || bitSet.toString() != "0") {
            fail("Code02 n=1 flip 后状态错");
        }
        bitSet.fix(0);   // 翻转态下 fix 应该是把物理位清零 → 逻辑位变 1，显示 "1"
        if (!bitSet.all() || !bitSet.one() || bitSet.count() != 1 || bitSet.toString() != "1") {
            fail("Code02 n=1 翻转态 fix 语义错");
        }
        bitSet.flip();   // 回到正常态，物理位已是 0 → 显示 "0"
        if (bitSet.all() || bitSet.one() || bitSet.count() != 0 || bitSet.toString() != "0") {
            fail("Code02 n=1 二次 flip 后状态错");
        }
        checks++;
    }
    {
        // 第 31 位（1 << 31 的符号位）：32 位全 1
        Code02_DesignBitsetTest::Bitset bitSet(32);
        for (int i = 0; i < 32; i++) bitSet.fix(i);
        if (!bitSet.all() || bitSet.count() != 32) fail("Code02 n=32 全 fix 后 all() 错");
        if (bitSet.toString() != string(32, '1')) fail("Code02 n=32 全 1 串错");
        bitSet.unfix(31);
        if (bitSet.all() || bitSet.count() != 31) fail("Code02 n=32 unfix(31) 错");
        if (bitSet.toString() != string(31, '1') + "0") fail("Code02 n=32 unfix(31) 串错");
        bitSet.flip();
        if (bitSet.toString() != string(31, '0') + "1") fail("Code02 n=32 flip 串错");
        if (bitSet.count() != 1 || !bitSet.one()) fail("Code02 n=32 flip 后 count 错");
        checks++;
    }
    {
        // 全 1 之后 flip 变全 0：one() == false
        Code02_DesignBitsetTest::Bitset bitSet(1000);
        for (int i = 0; i < 1000; i++) bitSet.fix(i);
        if (!bitSet.all() || !bitSet.one()) fail("Code02 n=1000 全 1 状态错");
        bitSet.flip();
        if (bitSet.all() || bitSet.one() || bitSet.count() != 0) fail("Code02 n=1000 全 1 翻转后错");
        if (bitSet.toString() != string(1000, '0')) fail("Code02 n=1000 翻转后串错");
        checks++;
    }

    // ---------- 5. Code02 大边界 n = 10^5 ----------
    checkCode02(100000, 20000, "Code02 n=100000");
    {
        const int n = 100000;
        Code02_DesignBitsetTest::Bitset bitSet(n);
        for (int i = 0; i < n; i++) bitSet.fix(i);
        if (!bitSet.all() || bitSet.count() != n) fail("Code02 n=100000 全 fix 后 all() 错");
        string s = bitSet.toString();
        if ((int)s.size() != n) fail("Code02 n=100000 串长度错");
        for (int i = 0; i < n; i++) {
            if (s[i] != '1') fail("Code02 n=100000 串里出现 0, 位置 " + to_string(i));
        }
        // 最后一个字只有 100000 - 32*3125 = 0 位满，检查末尾字的处理
        bitSet.unfix(n - 1);
        if (bitSet.all() || bitSet.count() != n - 1) fail("Code02 n=100000 unfix 末位错");
        if (bitSet.toString()[n - 1] != '0') fail("Code02 n=100000 末位 unfix 串错");
        bitSet.flip();
        if (bitSet.count() != 1 || !bitSet.one()) fail("Code02 n=100000 末位翻转后 count 错");
        checks++;
    }

    cout << "all pass (" << checks << " 组检查)\n";
    return 0;
}