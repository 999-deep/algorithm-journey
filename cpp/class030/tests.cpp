// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  对拍 & 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe   期望输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_SwapExclusiveOr.cpp"
#include "Code02_GetMaxWithoutJudge.cpp"
#include "Code03_MissingNumber.cpp"
#include "Code04_SingleNumber.cpp"
#include "Code05_DoubleNumber1.cpp"
#include "Code05_DoubleNumber2.cpp"
#include "Code06_OneKindNumberLessMtimes.cpp"

#include <random>

static mt19937 rng(20030101u);

static int rnd(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

static void check(bool ok, const string& what) {
    if (!ok) {
        fprintf(stderr, "FAIL: %s\n", what.c_str());
        exit(1);
    }
}

// ------------------------------------------------------------
// Code01：异或交换
// ------------------------------------------------------------
static void testCode01() {
    // i != j 时必须等价于普通交换（含负数、INT_MIN/INT_MAX 边界值）
    const int pool[] = { INT_MIN, INT_MIN + 1, -1000000000, -1, 0, 1, 7, 1000000000, INT_MAX - 1, INT_MAX };
    for (int t = 0; t < 20000; t++) {
        int n = rnd(2, 8);
        int a[8], b[8];
        for (int k = 0; k < n; k++) {
            a[k] = b[k] = pool[rnd(0, 9)];
        }
        int i = rnd(0, n - 1);
        int j = rnd(0, n - 2);
        if (j >= i) j++;
        Code01_SwapExclusiveOr::swap(a, i, j);
        for (int k = 0; k < n; k++) {
            int want = b[k];
            if (k == i) want = b[j];
            if (k == j) want = b[i];
            check(a[k] == want, "Code01 swap i!=j");
        }
    }
    // 原注释明说 i==j 会出错：自己异或自己两次就把自己清零
    int c[3] = { 7, 9, 11 };
    Code01_SwapExclusiveOr::swap(c, 1, 1);
    check(c[1] == 0, "Code01 swap i==j must zero out (原注释说的出错)");
    check(c[0] == 7 && c[2] == 11, "Code01 swap i==j 不影响别的位置");

    // 三步异或交换标量
    for (int t = 0; t < 20000; t++) {
        int a = pool[rnd(0, 9)], b = pool[rnd(0, 9)];
        int x = a, y = b;
        x = x ^ y;
        y = x ^ y;
        x = x ^ y;
        check(x == b && y == a, "Code01 标量异或交换");
    }
    printf("Code01_SwapExclusiveOr ok\n");
}

// ------------------------------------------------------------
// Code02：不用比较求最大值
// ------------------------------------------------------------
static void testCode02() {
    // 小范围穷举
    for (int a = -16; a <= 16; a++) {
        for (int b = -16; b <= 16; b++) {
            int want = max(a, b);
            check(Code02_GetMaxWithoutJudge::getMax1(a, b) == want, "Code02 getMax1 穷举");
            check(Code02_GetMaxWithoutJudge::getMax2(a, b) == want, "Code02 getMax2 穷举");
        }
    }
    // 随机（|a|,|b| <= 1e9，a-b 不溢出，getMax1 才在合法域内）
    for (int t = 0; t < 200000; t++) {
        int a = rnd(-1000000000, 1000000000);
        int b = rnd(-1000000000, 1000000000);
        int want = max(a, b);
        check(Code02_GetMaxWithoutJudge::getMax1(a, b) == want, "Code02 getMax1 随机");
        check(Code02_GetMaxWithoutJudge::getMax2(a, b) == want, "Code02 getMax2 随机");
    }
    // 边界：a-b 必然溢出，getMax2 仍然正确
    const int edge[][2] = {
        { INT_MIN, INT_MAX }, { INT_MAX, INT_MIN },
        { INT_MIN, 0 },       { 0, INT_MIN },
        { INT_MAX, 0 },       { 0, INT_MAX },
        { INT_MIN, INT_MIN }, { INT_MAX, INT_MAX },
        { INT_MIN, -1 },      { -1, INT_MIN },
        { INT_MAX, 1 },       { 1, INT_MAX },
        { INT_MIN + 1, INT_MAX }, { INT_MAX, INT_MIN + 1 }
    };
    for (auto& e : edge) {
        int a = e[0], b = e[1];
        check(Code02_GetMaxWithoutJudge::getMax2(a, b) == max(a, b), "Code02 getMax2 溢出边界");
    }
    // 这里不调用 getMax1(INT_MIN, INT_MAX)：a-b 在 C++ 里是有符号溢出（UB），
    // 原 java 能跑出错误答案，C++ 下连结果都不可依赖，故只记录不测。
    printf("Code02_GetMaxWithoutJudge ok\n");
}

// ------------------------------------------------------------
// Code03：缺一个数
// ------------------------------------------------------------
static void testCode03() {
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 60);
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        int missIdx = rnd(0, n);
        int want = p[missIdx];
        vector<int> nums;
        for (int k = 0; k <= n; k++) {
            if (k != missIdx) nums.push_back(p[k]);
        }
        check(Code03_MissingNumber::missingNumber(nums) == want, "Code03 对拍");
    }
    // 最小边界
    {
        vector<int> a = { 0 };
        vector<int> b = { 1 };
        check(Code03_MissingNumber::missingNumber(a) == 1, "Code03 n=1 缺1");
        check(Code03_MissingNumber::missingNumber(b) == 0, "Code03 n=1 缺0");
    }
    // 最大数据量
    {
        int n = 200000;
        vector<int> nums;
        nums.reserve(n);
        for (int k = 0; k <= n; k++) {
            if (k != 123456) nums.push_back(k);
        }
        check(Code03_MissingNumber::missingNumber(nums) == 123456, "Code03 大边界");
    }
    printf("Code03_MissingNumber ok\n");
}

// ------------------------------------------------------------
// Code04：一个数出现奇数次
// ------------------------------------------------------------
static void testCode04() {
    const int pool[] = { INT_MIN, INT_MIN + 1, -1000000, -3, -1, 0, 1, 2, 999, 1000000, INT_MAX };
    for (int t = 0; t < 3000; t++) {
        int target = pool[rnd(0, 10)];
        vector<int> nums;
        int odd = 2 * rnd(0, 5) + 1;          // 1,3,5,7,9,11
        for (int k = 0; k < odd; k++) nums.push_back(target);
        int kinds = rnd(0, 8);
        for (int k = 0; k < kinds; k++) {
            int v = pool[rnd(0, 10)];
            if (v == target) continue;
            int even = 2 * rnd(0, 4);         // 0,2,4,6,8
            for (int q = 0; q < even; q++) nums.push_back(v);
        }
        shuffle(nums.begin(), nums.end(), rng);
        check(Code04_SingleNumber::singleNumber(nums) == target, "Code04 对拍");
    }
    // 单个元素边界
    for (int v : { INT_MIN, 0, INT_MAX }) {
        vector<int> one = { v };
        check(Code04_SingleNumber::singleNumber(one) == v, "Code04 单元素");
    }
    // 最大数据量
    {
        vector<int> nums;
        nums.reserve(200001);
        for (int k = 0; k < 100000; k++) {
            nums.push_back(k); nums.push_back(k);
        }
        nums.push_back(INT_MIN);
        check(Code04_SingleNumber::singleNumber(nums) == INT_MIN, "Code04 大边界");
    }
    printf("Code04_SingleNumber ok\n");
}

// ------------------------------------------------------------
// Code05：两个数出现奇数次（两个版本交叉验证）
// ------------------------------------------------------------
static void testCode05() {
    const int pool[] = { INT_MIN, INT_MIN + 1, -999999, -2, -1, 0, 1, 3, 77, 1000000, INT_MAX };
    for (int t = 0; t < 3000; t++) {
        int ia = rnd(0, 10), ib = rnd(0, 9);
        if (ib >= ia) ib++;
        int a = pool[ia], b = pool[ib];
        vector<int> nums;
        int ca = 2 * rnd(0, 4) + 1;
        int cb = 2 * rnd(0, 4) + 1;
        for (int k = 0; k < ca; k++) nums.push_back(a);
        for (int k = 0; k < cb; k++) nums.push_back(b);
        int kinds = rnd(0, 6);
        for (int k = 0; k < kinds; k++) {
            int v = pool[rnd(0, 10)];
            if (v == a || v == b) continue;
            int even = 2 * rnd(0, 3);
            for (int q = 0; q < even; q++) nums.push_back(v);
        }
        shuffle(nums.begin(), nums.end(), rng);

        vector<int> want = { min(a, b), max(a, b) };
        vector<int> r1 = Code05_DoubleNumber1::singleNumber(nums);
        vector<int> r2 = Code05_DoubleNumber2::singleNumber(nums);
        sort(r1.begin(), r1.end());
        sort(r2.begin(), r2.end());
        check(r1 == want, "Code05 版本1 对拍");
        check(r2 == want, "Code05 版本2 对拍");
    }
    // 极值对：eor1 = INT_MIN ^ INT_MAX = -1，rightOne = 1，专门卡符号处理
    {
        vector<int> nums = { INT_MIN, INT_MAX, 5, 5, 0, 0 };
        vector<int> r1 = Code05_DoubleNumber1::singleNumber(nums);
        vector<int> r2 = Code05_DoubleNumber2::singleNumber(nums);
        sort(r1.begin(), r1.end());
        sort(r2.begin(), r2.end());
        check(r1 == vector<int>({ INT_MIN, INT_MAX }), "Code05 极值对 版本1");
        check(r2 == vector<int>({ INT_MIN, INT_MAX }), "Code05 极值对 版本2");
    }
    // 只有两个元素
    {
        vector<int> nums = { INT_MIN, INT_MAX };
        vector<int> r1 = Code05_DoubleNumber1::singleNumber(nums);
        sort(r1.begin(), r1.end());
        check(r1 == vector<int>({ INT_MIN, INT_MAX }), "Code05 两元素");
    }
    // 最大数据量
    {
        vector<int> nums;
        nums.reserve(200004);
        for (int k = 0; k < 100000; k++) {
            nums.push_back(k); nums.push_back(k);
        }
        nums.push_back(INT_MIN);
        nums.push_back(INT_MIN);
        nums.push_back(INT_MIN);      // 奇数次
        nums.push_back(123456789);
        nums.push_back(123456789);
        nums.push_back(123456789);    // 奇数次
        shuffle(nums.begin(), nums.end(), rng);
        vector<int> want = { INT_MIN, 123456789 };
        vector<int> r1 = Code05_DoubleNumber1::singleNumber(nums);
        vector<int> r2 = Code05_DoubleNumber2::singleNumber(nums);
        sort(r1.begin(), r1.end());
        sort(r2.begin(), r2.end());
        check(r1 == want, "Code05 大边界 版本1");
        check(r2 == want, "Code05 大边界 版本2");
    }
    printf("Code05_DoubleNumber1 / 2 ok\n");
}

// ------------------------------------------------------------
// Code06：一种数出现少于 m 次
// ------------------------------------------------------------
static int bruteFind(const vector<int>& arr, int m) {
    // 独立的暴力实现：直接统计每种数的出现次数
    map<int, int> cnt;
    for (int x : arr) cnt[x]++;
    for (auto& kv : cnt) {
        if (kv.second % m != 0) return kv.first;
    }
    return 0;
}

static void testCode06() {
    const int pool[] = { INT_MIN, INT_MIN + 1, -1000000, -7, -1, 0, 1, 5, 88888, 1000000, INT_MAX };
    for (int m : { 2, 3, 5, 7 }) {
        for (int t = 0; t < 1200; t++) {
            int target = pool[rnd(0, 10)];
            int less = rnd(1, m - 1);      // 出现次数严格小于 m
            vector<int> arr;
            for (int k = 0; k < less; k++) arr.push_back(target);
            int kinds = rnd(0, 8);
            for (int k = 0; k < kinds; k++) {
                int v = pool[rnd(0, 10)];
                if (v == target) continue;
                for (int q = 0; q < m; q++) arr.push_back(v);
            }
            shuffle(arr.begin(), arr.end(), rng);
            int got = Code06_OneKindNumberLessMtimes::find(arr, m);
            check(got == target, "Code06 对拍 m=" + to_string(m));
            check(got == bruteFind(arr, m), "Code06 与暴力实现交叉验证 m=" + to_string(m));
        }
    }
    // LeetCode 原题入口：m 固定为 3
    {
        vector<int> a = { 2, 2, 3, 2 };
        check(Code06_OneKindNumberLessMtimes::singleNumber(a) == 3, "Code06 题面样例");
    }
    // 极值：target 是 INT_MIN / INT_MAX，第 31 位要能正确还原
    // 注意 target 必须出现 < m 次，否则就是「出现 m 次」的普通数了
    for (int target : { INT_MIN, INT_MAX }) {
        for (int less = 1; less <= 2; less++) {
            vector<int> arr;
            for (int k = 0; k < less; k++) arr.push_back(target);
            for (int k = 1; k <= 20; k++) {
                for (int q = 0; q < 3; q++) arr.push_back(k);
            }
            shuffle(arr.begin(), arr.end(), rng);
            check(Code06_OneKindNumberLessMtimes::find(arr, 3) == target, "Code06 极值 target");
        }
    }
    // 最大数据量：5 万种数各 3 次 + target 2 次
    {
        int m = 3;
        vector<int> arr;
        arr.reserve(150002);
        for (int k = 1; k <= 50000; k++) {
            for (int q = 0; q < 3; q++) arr.push_back(k);
        }
        arr.push_back(-987654321);
        arr.push_back(-987654321);
        shuffle(arr.begin(), arr.end(), rng);
        check(Code06_OneKindNumberLessMtimes::find(arr, m) == -987654321, "Code06 大边界");
    }
    printf("Code06_OneKindNumberLessMtimes ok\n");
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    cout << "all pass\n";
    return 0;
}