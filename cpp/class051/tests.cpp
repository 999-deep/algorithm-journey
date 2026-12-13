// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   ->  all pass
// ============================================================
#define NO_MAIN
#include "Code01_KokoEatingBananas.cpp"
#include "Code02_SplitArrayLargestSum.cpp"
#include "Code03_RobotPassThroughBuilding.cpp"
#include "Code04_FindKthSmallestPairDistance.cpp"
#include "Code05_MaximumRunningTimeOfNComputers.cpp"
#include "Code06_WaitingTime.cpp"
#include "Code06_WaitingTime2.cpp"
#include "Code07_CutOrPoison.cpp"

#include <random>

static std::mt19937 rng(20241211u);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static long long rndLong(long long lo, long long hi) {
    std::uniform_int_distribution<long long> d(lo, hi);
    return d(rng);
}

static int failures = 0;

static void check(bool cond, const std::string& msg) {
    if (!cond) {
        std::cout << "FAIL: " << msg << "\n";
        failures++;
    }
}

// ============================================================
// Code01 爱吃香蕉的珂珂
// 暴力：k 从 1 枚举到 max(piles)
// ============================================================
static long long kokoHours(const std::vector<int>& piles, long long k) {
    long long ans = 0;
    for (int p : piles) ans += (p + k - 1) / k;
    return ans;
}

static int kokoBrute(const std::vector<int>& piles, int h) {
    int mx = 0;
    for (int p : piles) mx = std::max(mx, p);
    for (int k = 1; k <= mx; k++) {
        if (kokoHours(piles, k) <= h) return k;
    }
    return -1;
}

static void testCode01() {
    for (int t = 0; t < 20000; t++) {
        int n = rndInt(1, 12);
        std::vector<int> piles(n);
        int mx = 0;
        for (int i = 0; i < n; i++) {
            piles[i] = rndInt(1, 40);
            mx = std::max(mx, piles[i]);
        }
        // h 至少要 >= n（每堆至少一小时），否则无解；题面保证有解
        int h = rndInt(n, n + 60);
        check(Code01_KokoEatingBananas::minEatingSpeed(piles, h) == kokoBrute(piles, h),
              "Code01 random");
        // f 的返回值与暴力小时数一致
        int k = rndInt(1, mx);
        check(Code01_KokoEatingBananas::f(piles, k) == kokoHours(piles, k), "Code01 f");
    }

    // 边界
    check(Code01_KokoEatingBananas::minEatingSpeed({3}, 1) == 3, "Code01 one");
    check(Code01_KokoEatingBananas::minEatingSpeed({1, 1, 1, 1}, 4) == 1, "Code01 four ones");
    check(Code01_KokoEatingBananas::minEatingSpeed({30, 11, 23, 4, 20}, 5) == 30, "Code01 leetcode 5h");
    check(Code01_KokoEatingBananas::minEatingSpeed({30, 11, 23, 4, 20}, 6) == 23, "Code01 leetcode 6h");

    // 最大边界：n = 1e4，pile = 1e9，h = 1e4 -> 答案 1e9
    std::vector<int> big(10000, 1000000000);
    check(Code01_KokoEatingBananas::minEatingSpeed(big, 10000) == 1000000000, "Code01 big h=n");
    check(Code01_KokoEatingBananas::minEatingSpeed(big, 1000000000) == 10000, "Code01 big h=1e9");
}

// ============================================================
// Code02 分割数组的最大值
// 暴力：DFS 枚举所有切分点
// ============================================================
static void splitDfs(const std::vector<int>& nums, int idx, int left, long long cur,
                     long long best, long long& ans) {
    int n = (int) nums.size();
    if (left == 1) {
        long long s = cur;
        for (int i = idx; i < n; i++) s += nums[i];
        ans = std::min(ans, std::max(best, s));
        return;
    }
    long long s = cur;
    for (int i = idx; i <= n - left; i++) {
        s += nums[i];
        splitDfs(nums, i + 1, left - 1, 0, std::max(best, s), ans);
    }
}

static int splitBrute(const std::vector<int>& nums, int k) {
    long long ans = LLONG_MAX;
    splitDfs(nums, 0, k, 0, 0, ans);
    return (int) ans;
}

static void testCode02() {
    for (int t = 0; t < 8000; t++) {
        int n = rndInt(1, 9);
        std::vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = rndInt(0, 15);
        int k = rndInt(1, n);
        check(Code02_SplitArrayLargestSum::splitArray(nums, k) == splitBrute(nums, k),
              "Code02 random");
    }

    // 边界 / 特值
    check(Code02_SplitArrayLargestSum::splitArray({7}, 1) == 7, "Code02 single");
    check(Code02_SplitArrayLargestSum::splitArray({0, 0, 0}, 2) == 0, "Code02 zeros");
    check(Code02_SplitArrayLargestSum::splitArray({1, 2, 3, 4, 5}, 2) == 9, "Code02 sample1");
    check(Code02_SplitArrayLargestSum::splitArray({1, 4, 4}, 3) == 4, "Code02 sample2");
    check(Code02_SplitArrayLargestSum::splitArray({2, 3, 1, 2, 4, 3}, 5) == 4, "Code02 sample3");

    // 最大边界：n = 1000，每个 1e6，sum = 1e9
    std::vector<int> big(1000, 1000000);
    check(Code02_SplitArrayLargestSum::splitArray(big, 1) == 1000000000, "Code02 big k=1");
    check(Code02_SplitArrayLargestSum::splitArray(big, 1000) == 1000000, "Code02 big k=n");
    check(Code02_SplitArrayLargestSum::splitArray(big, 500) == 2000000, "Code02 big k=n/2");
}

// ============================================================
// Code03 机器人跳跃问题
// 暴力：初始能量从 0 枚举到 max，模拟
// ============================================================
static bool robotCanPass(long long energy, const std::vector<int>& h, int mx) {
    for (int x : h) {
        energy += (energy > x) ? (energy - x) : -(x - energy);
        if (energy >= mx) return true;
        if (energy < 0) return false;
    }
    return true;
}

static int robotBrute(const std::vector<int>& h) {
    int mx = 0;
    for (int x : h) mx = std::max(mx, x);
    for (int e = 0; e <= mx; e++) {
        if (robotCanPass(e, h, mx)) return e;
    }
    return -1;
}

// 把全局 arr / n 灌好再调用 compute
static int robotSolve(const std::vector<int>& h) {
    int mx = 0;
    for (int x : h) mx = std::max(mx, x);
    Code03_RobotPassThroughBuilding::n = (int) h.size();
    for (int i = 0; i < (int) h.size(); i++) {
        Code03_RobotPassThroughBuilding::arr[i + 1] = h[i];
    }
    return Code03_RobotPassThroughBuilding::compute(0, mx, mx);
}

static void testCode03() {
    for (int t = 0; t < 20000; t++) {
        int n = rndInt(1, 10);
        std::vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = rndInt(1, 30);
        check(robotSolve(h) == robotBrute(h), "Code03 random");
    }

    // 下面这些特值的期望由独立暴力脚本核对过：
    // {4,4}->3，{100}->50（2*50-100=0，能量 0 不算负数），
    // {1,100}->26（4e-102>=0），{100,1}->51
    check(robotSolve({3, 4, 3, 2, 4}) == 4, "Code03 sample");
    check(robotSolve({4, 4}) == 3, "Code03 flat");
    check(robotSolve({1}) == 1, "Code03 single1");
    check(robotSolve({100}) == 50, "Code03 single100");
    check(robotSolve({1, 100}) == 26, "Code03 rise");
    check(robotSolve({100, 1}) == 51, "Code03 fall");

    // 最大边界：n = 1e5，高度 1 与 1e5 交替，答案不会超过 max
    std::vector<int> big(100000);
    for (int i = 0; i < 100000; i++) big[i] = (i % 2 == 0) ? 1 : 100000;
    int ans = robotSolve(big);
    check(ans >= 0 && ans <= 100000, "Code03 big range");
    check(robotCanPass(ans, big, 100000), "Code03 big feasible");
    if (ans > 0) check(!robotCanPass(ans - 1, big, 100000), "Code03 big minimal");
}

// ============================================================
// Code04 第 K 小的数对距离
// 暴力：把所有数对距离排序
// ============================================================
static int pairBrute(const std::vector<int>& a, int k) {
    std::vector<int> d;
    int n = (int) a.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) d.push_back(std::abs(a[i] - a[j]));
    std::sort(d.begin(), d.end());
    return d[k - 1];
}

// 独立实现：对每个 i，用 upper_bound 数出 arr[j] - arr[i] <= limit 的 j 个数
static long long countPairsLE(const std::vector<int>& a, int limit) {
    long long cnt = 0;
    for (int i = 0; i < (int) a.size(); i++) {
        long long bound = (long long) a[i] + limit;
        cnt += std::upper_bound(a.begin() + i + 1, a.end(), (int) bound) - (a.begin() + i + 1);
    }
    return cnt;
}

static void testCode04() {
    for (int t = 0; t < 8000; t++) {
        int n = rndInt(2, 25);
        std::vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rndInt(0, 25);
        int total = n * (n - 1) / 2;
        int k = rndInt(1, total);
        std::vector<int> b = a;
        check(Code04_FindKthSmallestPairDistance::smallestDistancePair(b, k) == pairBrute(a, k),
              "Code04 random");
    }

    // 边界
    {
        std::vector<int> a{1, 3, 1};
        check(Code04_FindKthSmallestPairDistance::smallestDistancePair(a, 1) == 0, "Code04 sample1");
    }
    {
        std::vector<int> a{1, 1, 1};
        check(Code04_FindKthSmallestPairDistance::smallestDistancePair(a, 2) == 0, "Code04 all equal");
    }
    {
        std::vector<int> a{1, 6, 1};
        check(Code04_FindKthSmallestPairDistance::smallestDistancePair(a, 3) == 5, "Code04 sample2");
    }

    // 最大边界：n = 1e4，用独立计数实现交叉验证二分结果
    std::vector<int> big(10000);
    for (int i = 0; i < 10000; i++) big[i] = rndInt(0, 1000000);
    std::vector<int> sorted = big;
    std::sort(sorted.begin(), sorted.end());
    long long total = (long long) 10000 * 9999 / 2;
    int k = (int) rndLong(1, total);
    std::vector<int> bigCopy = big;
    int ans = Code04_FindKthSmallestPairDistance::smallestDistancePair(bigCopy, k);
    check(countPairsLE(sorted, ans) >= k, "Code04 big feasible");
    if (ans > 0) check(countPairsLE(sorted, ans - 1) < k, "Code04 big minimal");

    // 端点：k = 1 与 k = total
    std::vector<int> c1 = big;
    std::vector<int> s1 = sorted;
    // 用独立计数判断 k=1 的答案：最小的 d 使 count>=1，即最小相邻差
    long long minDiff = LLONG_MAX;
    for (int i = 1; i < (int) s1.size(); i++) minDiff = std::min(minDiff, (long long) s1[i] - s1[i - 1]);
    check(Code04_FindKthSmallestPairDistance::smallestDistancePair(c1, 1) == (int) minDiff,
          "Code04 big k=1");
    check(Code04_FindKthSmallestPairDistance::smallestDistancePair(s1, (int) total) ==
              sorted.back() - sorted.front(), "Code04 big k=max");
}

// ============================================================
// Code05 同时运行 N 台电脑的最长时间
// 独立判定：sum(min(b, t)) >= n * t
// ============================================================
static bool runFeasible(const std::vector<int>& b, int n, long long t) {
    long long s = 0;
    for (int x : b) s += std::min((long long) x, t);
    return s >= (long long) n * t;
}

static long long runBrute(const std::vector<int>& b, int n) {
    long long sum = 0;
    for (int x : b) sum += x;
    long long best = 0;
    for (long long t = 0; t <= sum; t++) {
        if (runFeasible(b, n, t)) best = t;
    }
    return best;
}

static void testCode05() {
    for (int t = 0; t < 8000; t++) {
        int len = rndInt(1, 8);
        int n = rndInt(1, len);
        std::vector<int> b(len);
        for (int i = 0; i < len; i++) b[i] = rndInt(1, 20);
        long long expect = runBrute(b, n);
        check(Code05_MaximumRunningTimeOfNComputers::maxRunTime1(n, b) == expect, "Code05 v1");
        check(Code05_MaximumRunningTimeOfNComputers::maxRunTime2(n, b) == expect, "Code05 v2");
    }

    // 边界
    check(Code05_MaximumRunningTimeOfNComputers::maxRunTime1(2, {3, 3, 3}) == 4, "Code05 sample1");
    check(Code05_MaximumRunningTimeOfNComputers::maxRunTime1(2, {1, 1, 1, 1}) == 2, "Code05 sample2");

    // 最大边界：num = 1，全部电池串联，答案 = sum = 1e14
    std::vector<int> big(100000, 1000000000);
    check(Code05_MaximumRunningTimeOfNComputers::maxRunTime1(1, big) == 100000000000000LL, "Code05 big n=1");
    check(Code05_MaximumRunningTimeOfNComputers::maxRunTime2(1, big) == 100000000000000LL, "Code05 big n=1 v2");
    // num = 1e5，每块 1e9 -> 正好 1e9
    check(Code05_MaximumRunningTimeOfNComputers::maxRunTime1(100000, big) == 1000000000LL, "Code05 big n=1e5");
    check(Code05_MaximumRunningTimeOfNComputers::maxRunTime2(100000, big) == 1000000000LL, "Code05 big n=1e5 v2");
}

// ============================================================
// Code06 等位时间 / Code06_2 完成旅途的最少时间
// ============================================================
static void testCode06() {
    for (int t = 0; t < 8000; t++) {
        int n = rndInt(1, 8);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rndInt(1, 12);
        int m = rndInt(0, 400);
        int a = Code06_WaitingTime::waitingTime1(arr, m);
        int b = Code06_WaitingTime::waitingTime2(arr, m);
        check(a == b, "Code06 heap vs binary");
    }

    check(Code06_WaitingTime::waitingTime2({5}, 0) == 0, "Code06 m=0");
    check(Code06_WaitingTime::waitingTime2({5}, 1) == 5, "Code06 one server w=1");
    check(Code06_WaitingTime::waitingTime2({5}, 7) == 35, "Code06 one server w=7");

    // 大边界：1000 个服务员各 1 分钟，m = 1e9 -> 1e6
    std::vector<int> big(1000, 1);
    check(Code06_WaitingTime::waitingTime2(big, 1000000000) == 1000000, "Code06 big");
    check(Code06_WaitingTime::waitingTime1(big, 2000) ==
          Code06_WaitingTime::waitingTime2(big, 2000), "Code06 big heap vs binary");

    // Code06_WaitingTime2：完成 w 趟
    for (int t = 0; t < 8000; t++) {
        int n = rndInt(1, 8);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rndInt(1, 12);
        int w = rndInt(1, 200);
        long long brute = 0;
        while (true) {
            long long cnt = 0;
            for (int x : arr) cnt += brute / x;
            if (cnt >= w) break;
            brute++;
        }
        check(Code06_WaitingTime2::minimumTime(arr, w) == brute, "Code06_2 random");
    }

    check(Code06_WaitingTime2::minimumTime({1, 2, 3}, 5) == 3, "Code06_2 sample");
    check(Code06_WaitingTime2::minimumTime({2}, 1) == 2, "Code06_2 single");

    // 大边界：1000 辆 1 分钟的车，w = 1e9 -> 1e6
    std::vector<int> big2(1000, 1);
    check(Code06_WaitingTime2::minimumTime(big2, 1000000000) == 1000000, "Code06_2 big");
    check(Code06_WaitingTime2::minimumTime({1000000000}, 1) == 1000000000LL, "Code06_2 big single");
}

// ============================================================
// Code07 刀砍毒杀怪兽
// 暴力：枚举 2^n 种动作序列，按回合模拟
// ============================================================
static int cutPoisonBrute(const std::vector<int>& cuts, const std::vector<int>& posions, int hp) {
    int n = (int) cuts.size();
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long rem = hp;
        long long poison = 0;
        int death = -1;
        for (int t = 0; t < n; t++) {
            if (t > 0) {
                rem -= poison;
                if (rem <= 0) {
                    death = t + 1;
                    break;
                }
            }
            if ((mask >> t) & 1) {
                poison += posions[t];
            } else {
                rem -= cuts[t];
                if (rem <= 0) {
                    death = t + 1;
                    break;
                }
            }
        }
        if (death < 0) {
            if (poison > 0) {
                death = n + (int) ((rem + poison - 1) / poison);
            } else {
                death = INT_MAX;
            }
        }
        best = std::min(best, death);
    }
    return best;
}

static void testCode07() {
    for (int t = 0; t < 4000; t++) {
        int n = rndInt(1, 10);
        std::vector<int> cuts(n), posions(n);
        for (int i = 0; i < n; i++) {
            cuts[i] = rndInt(1, 12);
            posions[i] = rndInt(1, 12);
        }
        int hp = rndInt(1, 120);
        int expect = cutPoisonBrute(cuts, posions, hp);
        check(Code07_CutOrPoison::fast2(cuts, posions, hp) == expect, "Code07 fast2 random");
        check(Code07_CutOrPoison::fast1(cuts, posions, hp) == expect, "Code07 fast1 random");
    }

    // 边界
    check(Code07_CutOrPoison::fast2({5}, {1}, 5) == 1, "Code07 cut kills");
    check(Code07_CutOrPoison::fast2({1}, {9}, 9) == 2, "Code07 poison kills next");

    // 最大边界：n = 1e5，全 1e9
    {
        std::vector<int> cuts(100000, 1000000000);
        std::vector<int> posions(100000, 1000000000);
        check(Code07_CutOrPoison::fast2(cuts, posions, 1000000000) == 1, "Code07 big cut");
        std::vector<int> cuts2(100000, 1);
        std::vector<int> posions2(100000, 1000000000);
        // 第 1 回合毒杀（毒 1e9），第 2 回合开始掉 1e9 血 -> 2 回合
        check(Code07_CutOrPoison::fast2(cuts2, posions2, 1000000000) == 2, "Code07 big poison");
        // hp = 1e9、cuts 全 1、poisons 全 1e9 且 n 只有 1：第 1 回合毒，之后每回合 1e9
        check(Code07_CutOrPoison::fast2({1}, {1000000000}, 1000000000) == 2, "Code07 poison one round");
    }
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    testCode07();
    if (failures == 0) {
        std::cout << "all pass" << std::endl;
        return 0;
    }
    std::cout << "failures: " << failures << std::endl;
    return 1;
}