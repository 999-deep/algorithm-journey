// ============================================================
// 第 006 集【入门】二分搜索  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   ->  all pass
// ============================================================
#define NO_MAIN
#include "Code01_FindNumber.cpp"
#include "Code02_FindLeft.cpp"
#include "Code03_FindRight.cpp"
#include "Code04_FindPeakElement.cpp"

#include <random>

static std::mt19937 rng(20241211u);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static int failures = 0;

static void check(bool cond, const std::string& msg) {
    if (!cond) {
        std::cout << "FAIL: " << msg << "\n";
        failures++;
    }
}

// ---------- Code01 : 有序数组中是否存在 num ----------
static void testFindNumber() {
    // 1. 暴力对拍
    for (int t = 0; t < 100000; t++) {
        int n = rndInt(0, 40);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rndInt(1, 30);
        std::sort(arr.begin(), arr.end());
        int num = rndInt(0, 32);
        bool expect = false;
        for (int v : arr) if (v == num) expect = true;
        check(Code01_FindNumber::exist(arr, num) == expect, "Code01 random exist");
        check(Code01_FindNumber::right(arr, num) == expect, "Code01 random right");
    }

    // 2. 边界：空数组、单元素、首尾、重复元素
    check(Code01_FindNumber::exist({}, 5) == false, "Code01 empty");
    check(Code01_FindNumber::exist({7}, 7) == true, "Code01 single hit");
    check(Code01_FindNumber::exist({7}, 6) == false, "Code01 single miss");
    check(Code01_FindNumber::exist({1, 3, 3, 3, 9}, 3) == true, "Code01 dup hit");
    check(Code01_FindNumber::exist({1, 3, 3, 3, 9}, 10) == false, "Code01 miss high");
    check(Code01_FindNumber::exist({1, 3, 3, 3, 9}, 0) == false, "Code01 miss low");

    // 3. 最大数据边界：1e6 个元素，和 STL binary_search 交叉验证
    const int N = 1000000;
    std::vector<int> big(N);
    for (int i = 0; i < N; i++) big[i] = i * 2;   // 0,2,...,1999998
    check(Code01_FindNumber::exist(big, -1) == false, "Code01 big -1");
    check(Code01_FindNumber::exist(big, 0) == true, "Code01 big 0");
    check(Code01_FindNumber::exist(big, 1) == false, "Code01 big 1");
    check(Code01_FindNumber::exist(big, 1000000) == true, "Code01 big 1000000");
    check(Code01_FindNumber::exist(big, 1999998) == true, "Code01 big last");
    check(Code01_FindNumber::exist(big, 1999999) == false, "Code01 big beyond");
    for (int q = 0; q < 2000; q++) {
        int num = rndInt(-5, 2000003);
        bool ref = std::binary_search(big.begin(), big.end(), num);
        check(Code01_FindNumber::exist(big, num) == ref, "Code01 big cross-check");
    }
}

// ---------- Code02 : 找 >= num 的最左位置 ----------
static void testFindLeft() {
    for (int t = 0; t < 100000; t++) {
        int n = rndInt(0, 40);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rndInt(1, 30);
        std::sort(arr.begin(), arr.end());
        int num = rndInt(0, 32);
        int expect = -1;
        for (int i = 0; i < n; i++) {
            if (arr[i] >= num) { expect = i; break; }
        }
        check(Code02_FindLeft::findLeft(arr, num) == expect, "Code02 random");
        check(Code02_FindLeft::right(arr, num) == expect, "Code02 random right");
    }

    check(Code02_FindLeft::findLeft({}, 5) == -1, "Code02 empty");
    check(Code02_FindLeft::findLeft({7}, 8) == -1, "Code02 single none");
    check(Code02_FindLeft::findLeft({7}, 7) == 0, "Code02 single equal");
    check(Code02_FindLeft::findLeft({7}, 6) == 0, "Code02 single all >= ");
    check(Code02_FindLeft::findLeft({1, 3, 3, 3, 9}, 3) == 1, "Code02 dup leftmost");
    check(Code02_FindLeft::findLeft({1, 3, 3, 3, 9}, 10) == -1, "Code02 above all");

    const int N = 1000000;
    std::vector<int> big(N);
    for (int i = 0; i < N; i++) big[i] = i * 2;
    for (int q = 0; q < 2000; q++) {
        int num = rndInt(-5, 2000003);
        auto it = std::lower_bound(big.begin(), big.end(), num);
        int expect = (it == big.end()) ? -1 : (int)(it - big.begin());
        check(Code02_FindLeft::findLeft(big, num) == expect, "Code02 big cross-check");
    }
    check(Code02_FindLeft::findLeft(big, 1999999) == -1, "Code02 big none");
    check(Code02_FindLeft::findLeft(big, 1999998) == N - 1, "Code02 big last");
}

// ---------- Code03 : 找 <= num 的最右位置 ----------
static void testFindRight() {
    for (int t = 0; t < 100000; t++) {
        int n = rndInt(0, 40);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rndInt(1, 30);
        std::sort(arr.begin(), arr.end());
        int num = rndInt(0, 32);
        int expect = -1;
        for (int i = n - 1; i >= 0; i--) {
            if (arr[i] <= num) { expect = i; break; }
        }
        check(Code03_FindRight::findRight(arr, num) == expect, "Code03 random");
        check(Code03_FindRight::right(arr, num) == expect, "Code03 random right");
    }

    check(Code03_FindRight::findRight({}, 5) == -1, "Code03 empty");
    check(Code03_FindRight::findRight({7}, 6) == -1, "Code03 single none");
    check(Code03_FindRight::findRight({7}, 7) == 0, "Code03 single equal");
    check(Code03_FindRight::findRight({7}, 8) == 0, "Code03 single all <= ");
    check(Code03_FindRight::findRight({1, 3, 3, 3, 9}, 3) == 3, "Code03 dup rightmost");
    check(Code03_FindRight::findRight({1, 3, 3, 3, 9}, 0) == -1, "Code03 below all");

    const int N = 1000000;
    std::vector<int> big(N);
    for (int i = 0; i < N; i++) big[i] = i * 2;
    for (int q = 0; q < 2000; q++) {
        int num = rndInt(-5, 2000003);
        auto it = std::upper_bound(big.begin(), big.end(), num);
        int expect = (int)(it - big.begin()) - 1;
        check(Code03_FindRight::findRight(big, num) == expect, "Code03 big cross-check");
    }
    check(Code03_FindRight::findRight(big, -1) == -1, "Code03 big below all");
    check(Code03_FindRight::findRight(big, 4000000) == N - 1, "Code03 big above all");
}

// ---------- Code04 : 寻找峰值 ----------
static bool isPeak(const std::vector<int>& a, int i) {
    int n = (int)a.size();
    if (i < 0 || i >= n) return false;
    bool leftOk = (i == 0) || (a[i] > a[i - 1]);
    bool rightOk = (i == n - 1) || (a[i] > a[i + 1]);
    return leftOk && rightOk;
}

static void testPeak() {
    // 1. 单元素 / 两元素
    check(Code04_FindPeakElement::findPeakElement({5}) == 0, "Code04 single");
    check(Code04_FindPeakElement::findPeakElement({1, 2}) == 1, "Code04 two up");
    check(Code04_FindPeakElement::findPeakElement({2, 1}) == 0, "Code04 two down");

    // 2. 随机对拍：只要返回的下标真的是峰值即可（多峰值时位置不唯一）
    for (int t = 0; t < 200000; t++) {
        int n = rndInt(1, 40);
        std::vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rndInt(-100, 100);
            if (i > 0 && a[i] == a[i - 1]) a[i]++;
        }
        int idx = Code04_FindPeakElement::findPeakElement(a);
        check(isPeak(a, idx), "Code04 random peak");
    }

    // 3. 穷举 n<=6 的全部相邻不相等序列（值域 {0,1,2}）
    for (int n = 1; n <= 6; n++) {
        std::vector<int> a(n, 0);
        std::function<void(int)> dfs = [&](int p) {
            if (p == n) {
                int idx = Code04_FindPeakElement::findPeakElement(a);
                check(isPeak(a, idx), "Code04 exhaustive peak");
                return;
            }
            for (int v = 0; v < 3; v++) {
                if (p > 0 && v == a[p - 1]) continue;
                a[p] = v;
                dfs(p + 1);
            }
        };
        dfs(0);
    }

    // 4. 最大数据边界：1e6 的山形数组，峰值在中间
    const int N = 1000000;
    std::vector<int> mountain(N);
    for (int i = 0; i < N; i++) {
        mountain[i] = (i <= N / 2) ? i : N - i;
    }
    int idx = Code04_FindPeakElement::findPeakElement(mountain);
    check(isPeak(mountain, idx), "Code04 mountain peak");
    check(idx == N / 2, "Code04 mountain index");

    // 5. 最大数据边界：1e6 的严格递增 / 递减数组
    std::vector<int> inc(N);
    for (int i = 0; i < N; i++) inc[i] = i;
    check(Code04_FindPeakElement::findPeakElement(inc) == N - 1, "Code04 big inc");
    std::vector<int> dec(N);
    for (int i = 0; i < N; i++) dec[i] = N - i;
    check(Code04_FindPeakElement::findPeakElement(dec) == 0, "Code04 big dec");

    // 6. 最大数据边界：1e6 的随机相邻不相等数组
    std::vector<int> big(N);
    for (int i = 0; i < N; i++) {
        big[i] = rndInt(-1000000000, 1000000000);
        if (i > 0 && big[i] == big[i - 1]) big[i]++;
    }
    check(isPeak(big, Code04_FindPeakElement::findPeakElement(big)), "Code04 big random peak");
}

int main() {
    testFindNumber();
    testFindLeft();
    testFindRight();
    testPeak();
    if (failures == 0) {
        std::cout << "all pass" << std::endl;
        return 0;
    }
    std::cout << "failures: " << failures << std::endl;
    return 1;
}