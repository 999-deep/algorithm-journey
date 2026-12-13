// ============================================================
// 第 047 集 测试：暴力对拍 + 最大数据边界
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_CorporateFlightBookings.cpp"
#include "Code02_ArithmeticSequenceDifference.cpp"
#include "Code03_WaterHeight.cpp"

#include <bits/stdc++.h>
using namespace std;

static int fails = 0;
static long long checks = 0;

static void check(bool ok, const string& msg, int line) {
    checks++;
    if (!ok) {
        if (fails < 20) printf("FAIL(line %d): %s\n", line, msg.c_str());
        fails++;
    }
}
#define CHECK(cond, msg) check((cond), (msg), __LINE__)

static mt19937 rng(20261211);

static int rnd(int l, int r) {           // [l, r]
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

// ------------------------------------------------------------
// Code01 航班预订统计
// ------------------------------------------------------------
static void testCode01() {
    // 1) 小数据随机对拍
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 60);
        int k = rnd(0, 20);
        vector<vector<int>> bookings;
        vector<int> brute(n + 1, 0);
        for (int i = 0; i < k; i++) {
            int f = rnd(1, n), l = rnd(f, n), s = rnd(1, 10000);
            bookings.push_back({f, l, s});
            for (int p = f; p <= l; p++) brute[p] += s;
        }
        vector<int> ans = Code01_CorporateFlightBookings::corpFlightBookings(bookings, n);
        CHECK((int)ans.size() == n, "Code01 返回长度");
        for (int i = 1; i <= n && i <= (int)ans.size(); i++) {
            CHECK(ans[i - 1] == brute[i], "Code01 小数据逐位相等");
        }
    }
    // 2) n = 1 边界
    {
        vector<vector<int>> b = {{1, 1, 7}};
        auto ans = Code01_CorporateFlightBookings::corpFlightBookings(b, 1);
        CHECK(ans.size() == 1 && ans[0] == 7, "Code01 n=1");
    }
    // 3) 最大规模：n = 20000, bookings = 20000，用求和恒等式验证
    {
        int n = 20000, k = 20000;
        vector<vector<int>> bookings;
        long long sum = 0;
        for (int i = 0; i < k; i++) {
            int f = rnd(1, n), l = rnd(f, n), s = rnd(1, 10000);
            bookings.push_back({f, l, s});
            sum += 1LL * s * (l - f + 1);
        }
        auto ans = Code01_CorporateFlightBookings::corpFlightBookings(bookings, n);
        long long got = 0;
        int mx = 0;
        for (int x : ans) { got += x; mx = max(mx, x); }
        CHECK(got == sum, "Code01 大规模总和恒等式");
        CHECK(mx <= sum, "Code01 大规模最大值上界");
    }
    printf("Code01 done, checks=%lld fails=%d\n", checks, fails);
}

// ------------------------------------------------------------
// Code02 等差数列差分（洛谷 P4231）
// ------------------------------------------------------------
static void clearCode02(int n) {
    Code02_ArithmeticSequenceDifference::n = n;
    fill(Code02_ArithmeticSequenceDifference::arr,
         Code02_ArithmeticSequenceDifference::arr + n + 3, 0LL);
}

// 收集 [1,n] 的 xor 和 max
static pair<long long, long long> collectCode02(int n) {
    long long mx = 0, xr = 0;
    for (int i = 1; i <= n; i++) {
        mx = max(mx, Code02_ArithmeticSequenceDifference::arr[i]);
        xr ^= Code02_ArithmeticSequenceDifference::arr[i];
    }
    return {xr, mx};
}

static void testCode02() {
    // 1) 小数据随机对拍
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(2, 30);
        int m = rnd(0, 10);
        clearCode02(n);
        vector<long long> brute(n + 1, 0);
        for (int i = 0; i < m; i++) {
            int l = rnd(1, n - 1);
            int r = rnd(l + 1, n);
            int s = rnd(-50, 50);
            int d = rnd(-10, 10);
            int e = s + (r - l) * d;
            Code02_ArithmeticSequenceDifference::set(l, r, s, e, d);
            for (int p = l; p <= r; p++) brute[p] += s + (p - l) * d;
        }
        Code02_ArithmeticSequenceDifference::build();
        for (int i = 1; i <= n; i++) {
            CHECK(Code02_ArithmeticSequenceDifference::arr[i] == brute[i],
                  "Code02 小数据逐位相等");
        }
        auto [xr, mx] = collectCode02(n);
        long long bxr = 0, bmx = 0;
        for (int i = 1; i <= n; i++) { bxr ^= brute[i]; bmx = max(bmx, brute[i]); }
        CHECK(xr == bxr && mx == bmx, "Code02 小数据 xor/max");
    }

    // 2) 大值 + 大规模：n = 1e6, m = 1e5，每次整段 +1e9
    {
        int n = 1000000, m = 100000;
        clearCode02(n);
        for (int i = 0; i < m; i++) {
            Code02_ArithmeticSequenceDifference::set(1, n, 1000000000, 1000000000, 0);
        }
        Code02_ArithmeticSequenceDifference::build();
        long long expect = 1LL * 1000000000 * m;   // 1e14
        CHECK(Code02_ArithmeticSequenceDifference::arr[1] == expect, "Code02 大值 首位");
        CHECK(Code02_ArithmeticSequenceDifference::arr[n] == expect, "Code02 大值 末位");
        CHECK(Code02_ArithmeticSequenceDifference::arr[n / 2] == expect, "Code02 大值 中位");
        auto [xr, mx] = collectCode02(n);
        CHECK(mx == expect, "Code02 大值 max");
        CHECK(xr == (n % 2 ? expect : 0LL), "Code02 大值 xor");
        printf("Code02 大值: expect=%lld max=%lld xor=%lld\n", expect, mx, xr);
    }

    // 3) 最大 n = 1e7，单次操作覆盖全程：1..n
    {
        int n = 10000000;
        clearCode02(n);
        Code02_ArithmeticSequenceDifference::set(1, n, 1, n, 1);
        Code02_ArithmeticSequenceDifference::build();
        CHECK(Code02_ArithmeticSequenceDifference::arr[1] == 1, "Code02 1e7 首项");
        CHECK(Code02_ArithmeticSequenceDifference::arr[n] == n, "Code02 1e7 末项");
        CHECK(Code02_ArithmeticSequenceDifference::arr[n / 2] == n / 2, "Code02 1e7 中点");
        auto [xr, mx] = collectCode02(n);
        CHECK(mx == n, "Code02 1e7 max");
        // xor(1..n)，n % 4 == 0 时为 n
        CHECK(xr == (n % 4 == 0 ? (long long)n
                    : n % 4 == 1 ? 1LL
                    : n % 4 == 2 ? (long long)n + 1 : 0LL),
              "Code02 1e7 xor");
    }
    printf("Code02 done, checks=%lld fails=%d\n", checks, fails);
}

// ------------------------------------------------------------
// Code03 水位（洛谷 P5026）
// ------------------------------------------------------------
static const int BOFF = 40000;      // 暴力数组的偏移，覆盖 [-30001, m+30001]
static vector<int> bruteArr;

static void bruteRange(int l, int r, int s, int d) {
    if (l > r) return;
    for (int i = l; i <= r; i++) bruteArr[i + BOFF] += s + (i - l) * d;
}

static void bruteFall(int v, int x) {
    bruteRange(x - 3 * v + 1, x - 2 * v, 1, 1);
    bruteRange(x - 2 * v + 1, x, v - 1, -1);
    bruteRange(x + 1, x + 2 * v, -v + 1, 1);
    bruteRange(x + 2 * v + 1, x + 3 * v - 1, v - 1, -1);
}

static void clearCode03(int m) {
    // 数组总长 = OFFSET + MAXN + OFFSET，m 取到 1e6 时不能按 m + 3*OFFSET 清（会越界）
    const int total = Code03_WaterHeight::OFFSET + Code03_WaterHeight::MAXN
                    + Code03_WaterHeight::OFFSET;
    int len = min(total, m + 3 * Code03_WaterHeight::OFFSET + 16);
    memset(Code03_WaterHeight::arr, 0, sizeof(int) * len);
}

// 跑一遍并和暴力逐位比较
static void runCode03Case(int m, const vector<pair<int, int>>& falls) {
    Code03_WaterHeight::n = (int)falls.size();
    Code03_WaterHeight::m = m;
    clearCode03(m);
    bruteArr.assign(m + 2 * BOFF + 16, 0);
    for (auto& [v, x] : falls) {
        Code03_WaterHeight::fall(v, x);
        bruteFall(v, x);
    }
    Code03_WaterHeight::build();
    for (int i = 1; i <= m; i++) {
        int got = Code03_WaterHeight::arr[i + Code03_WaterHeight::OFFSET];
        int exp = bruteArr[i + BOFF];
        if (got != exp) {
            char buf[128];
            snprintf(buf, sizeof(buf), "Code03 m=%d 位置%d got=%d exp=%d", m, i, got, exp);
            CHECK(false, buf);
            return;
        }
    }
    checks++;
}

static void testCode03() {
    // 1) 小数据随机对拍（v 小，便于暴力）
    for (int iter = 0; iter < 300; iter++) {
        int m = rnd(1, 60);
        int n = rnd(0, 6);
        vector<pair<int, int>> falls;
        for (int i = 0; i < n; i++) falls.push_back({rnd(1, 6), rnd(1, m)});
        runCode03Case(m, falls);
    }
    // 2) 边界：v = 1
    runCode03Case(1, {{1, 1}});
    runCode03Case(10, {{1, 10}});
    runCode03Case(10, {{1, 1}, {1, 10}, {1, 5}});

    // 3) 极限：m = 1e6，v = 10000，落点在左/中/右边界
    for (int x : {1, 500000, 1000000}) {
        runCode03Case(1000000, {{10000, x}});
    }
    // 4) 极限混合：多个 v=10000 落在边界附近
    runCode03Case(1000000, {{10000, 1}, {10000, 1000000}, {10000, 30001}, {10000, 970000}});

    printf("Code03 done, checks=%lld fails=%d\n", checks, fails);
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    if (fails == 0) {
        printf("all pass (checks=%lld)\n", checks);
        return 0;
    }
    printf("FAILED: %d / %lld\n", fails, checks);
    return 1;
}