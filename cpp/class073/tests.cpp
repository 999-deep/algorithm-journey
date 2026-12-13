// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_01Knapsack.cpp"
#include "Code02_BuyGoodsHaveDiscount.cpp"
#include "Code03_TargetSum.cpp"
#include "Code04_LastStoneWeightII.cpp"
#include "Code05_DependentKnapsack.cpp"
#include "Code06_TopKMinimumSubsequenceSum.cpp"
#include "Code07_FindKthSum.cpp"

static int failures = 0;
static std::mt19937 rng(20261211u);

static void check(bool ok, const std::string& what) {
    if (!ok) {
        ++failures;
        std::cout << "FAIL: " << what << '\n';
    }
}

static int rnd(int l, int r) {
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

// ============================ Code01 ============================
static void testCode01() {
    for (int it = 0; it < 300; ++it) {
        int t = rnd(0, 40);
        int n = rnd(1, 8);
        std::vector<int> c(n + 1), v(n + 1);
        for (int i = 1; i <= n; ++i) {
            c[i] = rnd(1, 12);
            v[i] = rnd(1, 20);
        }
        int best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int cc = 0, vv = 0;
            for (int i = 1; i <= n; ++i) {
                if (mask >> (i - 1) & 1) {
                    cc += c[i];
                    vv += v[i];
                }
            }
            if (cc <= t) best = std::max(best, vv);
        }
        Code01_01Knapsack::t = t;
        Code01_01Knapsack::n = n;
        for (int i = 1; i <= n; ++i) {
            Code01_01Knapsack::cost[i] = c[i];
            Code01_01Knapsack::val[i] = v[i];
        }
        check(Code01_01Knapsack::compute2() == best, "Code01 compute2 vs brute");
        check(Code01_01Knapsack::compute1() == best, "Code01 compute1 vs brute");
    }
    // 边界：n = 100, t = 1000（洛谷 P1048 上限），二维与一维互相验证
    int n = 100, t = 1000;
    Code01_01Knapsack::t = t;
    Code01_01Knapsack::n = n;
    for (int i = 1; i <= n; ++i) {
        Code01_01Knapsack::cost[i] = rnd(1, 50);
        Code01_01Knapsack::val[i] = rnd(1, 1000);
    }
    int a = Code01_01Knapsack::compute1();
    int b = Code01_01Knapsack::compute2();
    check(a == b, "Code01 最大数据 compute1 == compute2");
    std::cout << "Code01 ok, 边界答案 = " << b << '\n';
}

// ============================ Code02 ============================
static void testCode02() {
    for (int it = 0; it < 400; ++it) {
        int n = rnd(1, 10);
        int x = rnd(0, 30);
        std::vector<std::array<long long, 3>> items(n);
        for (int i = 0; i < n; ++i) {
            int pre = rnd(0, 20);
            int cur = rnd(0, pre);
            int happy = rnd(0, 50);
            items[i] = {pre, cur, happy};
        }
        long long best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            long long discount = 0, spend = 0, happy = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) {
                    discount += items[i][0] - items[i][1];
                    spend += items[i][1];
                    happy += items[i][2];
                }
            }
            if (discount + x >= spend) best = std::max(best, happy);
        }
        long long got = Code02_BuyGoodsHaveDiscount::run(n, x, items);
        check(got == best, "Code02 run vs brute");
    }
    // 边界：n = 500, x = 100000，和测试里独立写的二维 01 背包交叉验证
    int n = 500, x = 100000;
    std::vector<std::array<long long, 3>> items(n);
    for (int i = 0; i < n; ++i) {
        int pre = rnd(1, 1000);
        int cur = rnd(0, pre);
        int happy = rnd(0, 10000);
        items[i] = {pre, cur, happy};
    }
    long long got = Code02_BuyGoodsHaveDiscount::run(n, x, items);
    // 独立实现：先按原版规则拆分，再做二维 01 背包
    int cap = x;
    long long forced = 0;
    std::vector<std::pair<int, long long>> others;
    for (int i = 0; i < n; ++i) {
        long long well = items[i][0] - 2 * items[i][1];
        if (well >= 0) {
            cap += (int)well;
            forced += items[i][2];
        } else {
            others.push_back({(int)(-well), items[i][2]});
        }
    }
    std::vector<std::vector<long long>> dp2(others.size() + 1, std::vector<long long>(cap + 1, 0));
    for (size_t i = 1; i <= others.size(); ++i) {
        for (int j = 0; j <= cap; ++j) {
            dp2[i][j] = dp2[i - 1][j];
            if (j - others[i - 1].first >= 0) {
                dp2[i][j] = std::max(dp2[i][j], dp2[i - 1][j - others[i - 1].first] + others[i - 1].second);
            }
        }
    }
    check(got == forced + dp2[others.size()][cap], "Code02 最大数据 vs 独立二维背包");
    std::cout << "Code02 ok, 边界答案 = " << got << '\n';
}

// ============================ Code03 ============================
static void testCode03() {
    for (int it = 0; it < 250; ++it) {
        int n = rnd(1, 9);
        std::vector<int> nums(n);
        int s = 0;
        for (int i = 0; i < n; ++i) {
            nums[i] = rnd(0, 5);
            s += nums[i];
        }
        int target = rnd(-s - 2, s + 2);
        std::vector<int> a1 = nums, a2 = nums, a3 = nums, a4 = nums;
        int r1 = Code03_TargetSum::findTargetSumWays1(a1, target);
        int r2 = Code03_TargetSum::findTargetSumWays2(a2, target);
        int r3 = Code03_TargetSum::findTargetSumWays3(a3, target);
        int r4 = Code03_TargetSum::findTargetSumWays4(a4, target);
        check(r1 == r2, "Code03 暴力递归 vs 记忆化");
        check(r1 == r3, "Code03 暴力递归 vs 平移DP");
        check(r1 == r4, "Code03 暴力递归 vs 01背包转化");
    }
    // 边界：n = 20，全是 1000，sum = 20000
    int n = 20;
    std::vector<int> nums(n, 1000);
    int s = 20000;
    std::vector<int> targets = {0, 20000, -20000, 1, 9999, 20001};
    for (int target : targets) {
        std::vector<int> a3 = nums, a4 = nums;
        int r3 = Code03_TargetSum::findTargetSumWays3(a3, target);
        int r4 = Code03_TargetSum::findTargetSumWays4(a4, target);
        check(r3 == r4, "Code03 最大数据 平移DP == 01背包");
        // 独立校验：target 必须是偶数且 |target| <= s，否则答案为 0
        if ((target & 1) != 0 || std::abs(target) > s) {
            check(r4 == 0, "Code03 最大数据 非法 target 必须为 0");
        }
    }
    // 全部是 0 的情况：2^n 种表达式都等于 0
    std::vector<int> zeros(10, 0);
    check(Code03_TargetSum::findTargetSumWays3(zeros, 0) == (1 << 10), "Code03 全 0 数组 = 2^n");
    check(Code03_TargetSum::findTargetSumWays4(zeros, 0) == (1 << 10), "Code03 全 0 数组(背包) = 2^n");
    std::cout << "Code03 ok\n";
}

// ============================ Code04 ============================
static void testCode04() {
    for (int it = 0; it < 300; ++it) {
        int n = rnd(1, 10);
        std::vector<int> nums(n);
        int s = 0;
        for (int i = 0; i < n; ++i) {
            nums[i] = rnd(1, 10);
            s += nums[i];
        }
        int best = INT_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int part = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) part += nums[i];
            }
            best = std::min(best, std::abs(s - 2 * part));
        }
        std::vector<int> a = nums;
        check(Code04_LastStoneWeightII::lastStoneWeightII(a) == best, "Code04 vs brute");
    }
    // 边界：n = 30，每块 1~100，sum <= 3000
    int n = 30;
    std::vector<int> nums(n);
    int s = 0;
    for (int i = 0; i < n; ++i) {
        nums[i] = rnd(1, 100);
        s += nums[i];
    }
    std::vector<int> a = nums;
    int got = Code04_LastStoneWeightII::lastStoneWeightII(a);
    // 独立实现：二维 01 背包求不超过 s/2 的最大可达累加和
    std::vector<char> can(s + 1, 0);
    can[0] = 1;
    for (int num : nums) {
        for (int j = s; j >= num; --j) {
            if (can[j - num]) can[j] = 1;
        }
    }
    int near = 0;
    for (int j = s / 2; j >= 0; --j) {
        if (can[j]) {
            near = j;
            break;
        }
    }
    check(got == s - 2 * near, "Code04 最大数据 vs 独立可达性检查");
    std::cout << "Code04 ok, 边界答案 = " << got << '\n';
}

// ============================ Code05 ============================
static void testCode05() {
    for (int it = 0; it < 300; ++it) {
        int m = rnd(1, 9);
        int n = rnd(0, 40);
        std::vector<std::array<int, 3>> items(m + 1);
        std::vector<int> fanCnt(m + 1, 0);
        for (int i = 1; i <= m; ++i) {
            int v = rnd(1, 15);
            int p = rnd(1, 5);
            int q = 0;
            // 一半概率当附件，附件必须挂到一个"已经是主件且附件数 < 2"的商品上
            if (i > 1 && rnd(0, 1) == 0) {
                std::vector<int> cand;
                for (int k = 1; k < i; ++k) {
                    if (items[k][2] == 0 && fanCnt[k] < 2) cand.push_back(k);
                }
                if (!cand.empty()) {
                    q = cand[rnd(0, (int)cand.size() - 1)];
                    ++fanCnt[q];
                }
            }
            items[i] = {v, p, q};
        }
        // 暴力：枚举子集，附件必须带着主件
        int best = 0;
        for (int mask = 0; mask < (1 << m); ++mask) {
            int money = 0, gain = 0;
            bool ok = true;
            for (int i = 1; i <= m && ok; ++i) {
                if (mask >> (i - 1) & 1) {
                    if (items[i][2] != 0 && !(mask >> (items[i][2] - 1) & 1)) {
                        ok = false;
                        break;
                    }
                    money += items[i][0];
                    gain += items[i][0] * items[i][1];
                }
            }
            if (ok && money <= n) best = std::max(best, gain);
        }
        int got = Code05_DependentKnapsack::run(n, m, items);
        check(got == best, "Code05 run vs brute");
        check(Code05_DependentKnapsack::compute1() == best, "Code05 compute1 vs brute");
    }
    // 边界：m = 60（P1064 上限），n = 33000（数组上界，题目上限 32000），一维与二维互相验证
    int m = 60, n = 33000;
    std::vector<std::array<int, 3>> items(m + 1);
    std::vector<int> fanCnt(m + 1, 0);
    for (int i = 1; i <= m; ++i) {
        int v = rnd(1, 1000);
        int p = rnd(1, 5);
        int q = 0;
        if (i > 1 && rnd(0, 1) == 0) {
            std::vector<int> cand;
            for (int k = 1; k < i; ++k) {
                if (items[k][2] == 0 && fanCnt[k] < 2) cand.push_back(k);
            }
            if (!cand.empty()) {
                q = cand[rnd(0, (int)cand.size() - 1)];
                ++fanCnt[q];
            }
        }
        items[i] = {v, p, q};
    }
    int got = Code05_DependentKnapsack::run(n, m, items);
    int got2 = Code05_DependentKnapsack::compute1();
    check(got == got2, "Code05 最大数据 compute1 == compute2");
    std::cout << "Code05 ok, 边界答案 = " << got << '\n';
}

// ============================ Code06 ============================
static void testCode06() {
    for (int it = 0; it < 400; ++it) {
        int n = rnd(1, 8);
        std::vector<int> nums(n);
        for (int i = 0; i < n; ++i) {
            nums[i] = rnd(0, 10);
        }
        int k = rnd(1, 1 << n);
        std::vector<int> a1 = nums, a2 = nums, a3 = nums;
        std::vector<int> r1 = Code06_TopKMinimumSubsequenceSum::topKSum1(a1, k);
        std::vector<int> r2 = Code06_TopKMinimumSubsequenceSum::topKSum2(a2, k);
        std::vector<long long> r3 = Code06_TopKMinimumSubsequenceSum::topKSum3(a3, k);
        check(Code06_TopKMinimumSubsequenceSum::equals(r1, r2), "Code06 暴力 vs 01背包");
        check(Code06_TopKMinimumSubsequenceSum::equals(r1, r3), "Code06 暴力 vs 堆");
    }
    // 中等数据：n = 100，用 01 背包（sum <= 100000）和堆交叉验证
    {
        int n = 100;
        std::vector<int> nums(n);
        int s = 0;
        for (int i = 0; i < n; ++i) {
            nums[i] = rnd(1, 1000);
            s += nums[i];
        }
        int k = 200;
        std::vector<int> a2 = nums, a3 = nums;
        std::vector<int> r2 = Code06_TopKMinimumSubsequenceSum::topKSum2(a2, k);
        std::vector<long long> r3 = Code06_TopKMinimumSubsequenceSum::topKSum3(a3, k);
        check(Code06_TopKMinimumSubsequenceSum::equals(r2, r3), "Code06 中等数据 01背包 vs 堆");
        std::cout << "Code06 中等数据 sum = " << s << '\n';
    }
    // 最大数据边界：n = 100000, k = 100000，只查不变量
    {
        int n = 100000, k = 100000;
        std::vector<int> nums(n);
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            nums[i] = rnd(1, 1000000);
            total += nums[i];
        }
        std::vector<int> a = nums;
        std::vector<long long> r = Code06_TopKMinimumSubsequenceSum::topKSum3(a, k);
        bool ok = (r.size() == (size_t)k && r[0] == 0);
        for (int i = 1; i < k; ++i) {
            if (r[i] < r[i - 1]) ok = false;
            if (r[i] > total) ok = false;
        }
        check(ok, "Code06 最大数据 单调 + 首项为 0 + 不超总和");
        std::cout << "Code06 ok, 第 " << k << " 小 = " << r[k - 1] << '\n';
    }
}

// ============================ Code07 ============================
static void testCode07() {
    for (int it = 0; it < 300; ++it) {
        int n = rnd(1, 8);
        std::vector<int> nums(n);
        for (int i = 0; i < n; ++i) {
            nums[i] = rnd(-10, 10);
        }
        std::vector<long long> sums;
        for (int mask = 0; mask < (1 << n); ++mask) {
            long long s = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) s += nums[i];
            }
            sums.push_back(s);
        }
        std::sort(sums.begin(), sums.end(), std::greater<long long>());
        int k = rnd(1, 1 << n);
        std::vector<int> a = nums;
        long long got = Code07_FindKthSum::kSum(a, k);
        check(got == sums[k - 1], "Code07 kSum vs brute");
    }
    // 最大数据：n = 100000, k = 100000，检查 k=1..10 单调不增 + 第 1 大 = 正数之和
    int n = 100000;
    std::vector<int> nums(n);
    long long posSum = 0;
    for (int i = 0; i < n; ++i) {
        nums[i] = rnd(-1000000000, 1000000000);
        if (nums[i] > 0) posSum += nums[i];
    }
    long long pre = LLONG_MAX;
    bool ok = true;
    for (int k = 1; k <= 10; ++k) {
        std::vector<int> a = nums;
        long long got = Code07_FindKthSum::kSum(a, k);
        if (k == 1 && got != posSum) ok = false;
        if (got > pre) ok = false;
        pre = got;
    }
    check(ok, "Code07 最大数据 单调不增 + 第 1 大 = 正数之和");
    // 全 0 / 全负数边界
    {
        std::vector<int> zeros(5, 0);
        std::vector<int> a = zeros;
        check(Code07_FindKthSum::kSum(a, 32) == 0, "Code07 全 0 第 32 大 = 0");
    }
    {
        std::vector<int> neg = {-1, -2, -3};
        std::vector<int> a = neg;
        // 所有子序列和：0,-1,-2,-3,-3,-4,-5,-6，第 1 大 = 0
        check(Code07_FindKthSum::kSum(a, 1) == 0, "Code07 全负 第 1 大 = 0");
        std::vector<int> b = neg;
        check(Code07_FindKthSum::kSum(b, 8) == -6, "Code07 全负 第 8 大 = -6");
    }
    std::cout << "Code07 ok\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    testCode07();
    if (failures == 0) {
        std::cout << "all pass\n";
        return 0;
    }
    std::cout << "failures = " << failures << '\n';
    return 1;
}