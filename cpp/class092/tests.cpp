// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_MinimizeDeviation.cpp"
#include "Code02_RabbitsInForest.cpp"
#include "Code03_MinimumOperationsMakeSimilar.cpp"
#include "Code04_Quiz.cpp"
#include "Code05_DivideArrayIncreasingSequences.cpp"
#include "Code06_MinimumNumberRefuelingStops.cpp"

#include <random>

static mt19937 rng(20261211u);
static int failed = 0;

#define CHECK(cond, msg)                                                   \
    do {                                                                   \
        if (!(cond)) {                                                     \
            printf("FAIL: %s  (line %d)\n", (msg), __LINE__);              \
            failed++;                                                      \
        }                                                                  \
    } while (0)

static int rnd(int l, int r) {
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

// ------------------------------------------------------------
// Code01 数组的最小偏移量：暴力枚举每个元素的全部可达取值
// 偶数只能不断 /2；奇数只能 *2 一次（再 /2 就回到自己）
// ------------------------------------------------------------
static void reachable(int v, vector<int>& out) {
    out.clear();
    if (v % 2 == 0) {
        while (v % 2 == 0) {
            out.push_back(v);
            v /= 2;
        }
        out.push_back(v);
    } else {
        out.push_back(v);
        out.push_back(v * 2);
    }
}

static int bruteDeviation(const vector<int>& nums, int idx, vector<int>& cur) {
    if (idx == (int)nums.size()) {
        int mn = cur[0], mx = cur[0];
        for (int x : cur) {
            mn = min(mn, x);
            mx = max(mx, x);
        }
        return mx - mn;
    }
    // 每层用自己的 buf，避免深层递归覆盖掉外层正在遍历的取值表
    vector<int> buf;
    reachable(nums[idx], buf);
    int best = INT_MAX;
    for (int x : buf) {
        cur.push_back(x);
        best = min(best, bruteDeviation(nums, idx + 1, cur));
        cur.pop_back();
    }
    return best;
}

static void testCode01() {
    // 题面样例
    {
        vector<int> a = {1, 2, 3, 4};
        CHECK(Code01_MinimizeDeviation::minimumDeviation(a) == 1, "Code01 sample1");
        vector<int> b = {4, 1, 5, 20, 3};
        CHECK(Code01_MinimizeDeviation::minimumDeviation(b) == 3, "Code01 sample2");
        vector<int> c = {2, 10, 8};
        CHECK(Code01_MinimizeDeviation::minimumDeviation(c) == 3, "Code01 sample3");
    }
    // 随机小数据暴力对拍
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 4);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 30);
        }
        vector<int> cur;
        int want = bruteDeviation(a, 0, cur);
        vector<int> b = a;
        int got = Code01_MinimizeDeviation::minimumDeviation(b);
        if (got != want) {
            printf("FAIL Code01: n=%d [", n);
            for (int x : a) printf("%d,", x);
            printf("] got=%d want=%d\n", got, want);
            failed++;
            return;
        }
    }
    // 边界：n=5*10^4，值域 10^9
    {
        int n = 50000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 1000000000);
        }
        int got = Code01_MinimizeDeviation::minimumDeviation(a);
        CHECK(got >= 0, "Code01 large non-negative");
    }
    // 边界：全是 2 的幂，最终可以全部相等，偏差 0
    {
        vector<int> a = {1073741824, 536870912, 268435456, 134217728};
        CHECK(Code01_MinimizeDeviation::minimumDeviation(a) == 0, "Code01 powers of two");
    }
    {
        vector<int> a = {1000000000, 999999999};
        int got = Code01_MinimizeDeviation::minimumDeviation(a);
        CHECK(got >= 0, "Code01 int-range");
    }
}

// ------------------------------------------------------------
// Code02 森林中的兔子：独立实现（哈希计数 + 向上取整）
// ------------------------------------------------------------
static int bruteRabbits(const vector<int>& arr) {
    map<int, int> cnt;
    for (int x : arr) cnt[x]++;
    int ans = 0;
    for (auto& kv : cnt) {
        int a = kv.first, c = kv.second;
        int groups = (c + a) / (a + 1); // ceil(c / (a+1))
        ans += groups * (a + 1);
    }
    return ans;
}

static void testCode02() {
    {
        vector<int> a = {1, 1, 2};
        CHECK(Code02_RabbitsInForest::numRabbits(a) == 5, "Code02 sample1");
        vector<int> b = {10, 10, 10};
        CHECK(Code02_RabbitsInForest::numRabbits(b) == 11, "Code02 sample2");
        vector<int> c = {};
        CHECK(Code02_RabbitsInForest::numRabbits(c) == 0, "Code02 empty");
    }
    for (int t = 0; t < 3000; t++) {
        int n = rnd(0, 12);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(0, 5);
        }
        int want = bruteRabbits(a);
        vector<int> b = a;
        int got = Code02_RabbitsInForest::numRabbits(b);
        if (got != want) {
            printf("FAIL Code02: got=%d want=%d\n", got, want);
            failed++;
            return;
        }
    }
    // 边界：1000 只兔子都回答 999 -> 恰好一组 1000 只
    {
        vector<int> a(1000, 999);
        CHECK(Code02_RabbitsInForest::numRabbits(a) == 1000, "Code02 all 999");
    }
    {
        vector<int> a(1000, 0);
        CHECK(Code02_RabbitsInForest::numRabbits(a) == 1000, "Code02 all 0");
    }
    {   // 1000 只都回答 2 -> 每组 3 只，需要 334 组 = 1002
        vector<int> a(1000, 2);
        CHECK(Code02_RabbitsInForest::numRabbits(a) == 1002, "Code02 all 2");
    }
}

// ------------------------------------------------------------
// Code03 使数组相似的最少操作次数：独立实现（奇偶分开收集再排序）
// ------------------------------------------------------------
static long long bruteSimilar(vector<int> nums, vector<int> target) {
    vector<int> no, ne, to, te;
    for (int x : nums) (x & 1 ? no : ne).push_back(x);
    for (int x : target) (x & 1 ? to : te).push_back(x);
    if (no.size() != to.size() || ne.size() != te.size()) return -1;
    sort(no.begin(), no.end());
    sort(ne.begin(), ne.end());
    sort(to.begin(), to.end());
    sort(te.begin(), te.end());
    long long d = 0;
    for (size_t i = 0; i < no.size(); i++) d += llabs((long long) no[i] - to[i]);
    for (size_t i = 0; i < ne.size(); i++) d += llabs((long long) ne[i] - te[i]);
    return d / 4;
}

static void testCode03() {
    {
        vector<int> a = {8, 12, 6};
        vector<int> b = {2, 14, 10};
        CHECK(Code03_MinimumOperationsMakeSimilar::makeSimilar(a, b) == 2, "Code03 sample1");
        vector<int> c = {1, 2, 5};
        vector<int> d = {4, 1, 3};
        CHECK(Code03_MinimumOperationsMakeSimilar::makeSimilar(c, d) == 1, "Code03 sample2");
    }
    // 随机：把 nums 的元素同奇偶内部挪位置/加减 2 的倍数，保证一定能变相似
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 10);
        vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = rnd(1, 20);
        vector<int> target = nums;
        // 保持总和不变的随机扰动：把差值 4 的倍数在两项间挪动会破坏奇偶，改为整体排序后调换
        shuffle(target.begin(), target.end(), rng);
        // 保证 nums 与 target 总和一致时结果才可比，这里直接把 target 归一化
        // 做法：让 target 就是 nums 的某个排列 + 每项加上 4 的倍数的内部调整会改变总和，
        // 因此换个思路：从同一个数组出发，分别做 +2/-2 的配对，构造真正的相似数组
        vector<int> base = nums;
        sort(base.begin(), base.end());
        for (int i = 0; i + 1 < n; i += 2) {
            // 同奇偶的两个数之间搬 2 的倍数，总和不变
            if ((base[i] & 1) == (base[i + 1] & 1)) {
                int delta = 2 * rnd(0, 3);
                if (base[i + 1] - delta >= 1) {
                    base[i] += delta;
                    base[i + 1] -= delta;
                }
            }
        }
        target = base;
        vector<int> a = nums, b = target;
        long long want = bruteSimilar(nums, target);
        long long got = Code03_MinimumOperationsMakeSimilar::makeSimilar(a, b);
        if (want != -1 && got != want) {
            printf("FAIL Code03: got=%lld want=%lld\n", got, want);
            failed++;
            return;
        }
    }
    // 边界：n=10^5，值 10^9 级别，验证 long long 不溢出
    {
        int n = 100000;
        vector<int> nums(n), target(n);
        for (int i = 0; i < n; i++) nums[i] = rnd(1, 1000000000);
        target = nums;
        long long got = Code03_MinimumOperationsMakeSimilar::makeSimilar(nums, target);
        CHECK(got == 0, "Code03 self similar");
    }
    {   // 尽可能大的差值
        int n = 100000;
        vector<int> nums(n, 1), target(n, 1);
        for (int i = 0; i < n; i++) {
            nums[i] = (i & 1) ? 999999999 : 1000000000;
            target[i] = (i & 1) ? 1 : 2;
        }
        // 总和不同时公式无意义，这里只检查不溢出、非负
        long long got = Code03_MinimumOperationsMakeSimilar::makeSimilar(nums, target);
        CHECK(got >= 0, "Code03 big non-negative");
    }
}

// ------------------------------------------------------------
// Code04 知识竞赛：暴力枚举所有 (i,j) 对
// ------------------------------------------------------------
static int bruteQuiz(vector<array<int, 2>>& v) {
    int best = 0;
    for (size_t i = 0; i < v.size(); i++) {
        for (size_t j = i + 1; j < v.size(); j++) {
            int x = v[i][0] + v[j][0];
            int y = v[i][1] + v[j][1];
            best = max(best, min(x, y));
        }
    }
    return best;
}

static void testCode04() {
    // 题面样例（来自牛客题面）：3 个人，输出最大值的一半
    for (int t = 0; t < 3000; t++) {
        int n = rnd(2, 8);
        vector<array<int, 2>> v(n);
        for (int i = 0; i < n; i++) {
            v[i][0] = rnd(1, 20);
            v[i][1] = rnd(1, 20);
        }
        int want = bruteQuiz(v);
        Code04_Quiz::n = n;
        for (int i = 0; i < n; i++) {
            Code04_Quiz::nums[i][0] = v[i][0];
            Code04_Quiz::nums[i][1] = v[i][1];
        }
        int got = Code04_Quiz::compute();
        if (got != want) {
            printf("FAIL Code04: got=%d want=%d\n", got, want);
            failed++;
            return;
        }
    }
    // 边界：n=2*10^5，值 10^9
    {
        int n = 200000;
        Code04_Quiz::n = n;
        for (int i = 0; i < n; i++) {
            Code04_Quiz::nums[i][0] = rnd(1, 1000000000);
            Code04_Quiz::nums[i][1] = rnd(1, 1000000000);
        }
        int got = Code04_Quiz::compute();
        CHECK(got >= 0, "Code04 large non-negative");
    }
    {   // 全是 ai=bi=10^9，答案 2*10^9（考验 int 上限）
        int n = 2;
        Code04_Quiz::n = n;
        Code04_Quiz::nums[0][0] = Code04_Quiz::nums[0][1] = 1000000000;
        Code04_Quiz::nums[1][0] = Code04_Quiz::nums[1][1] = 1000000000;
        CHECK(Code04_Quiz::compute() == 2000000000, "Code04 near int limit");
    }
}

// ------------------------------------------------------------
// Code05 分成递增序列：DFS 暴力分组（每个元素接到某个尾部更小的组，或新开一组）
// ------------------------------------------------------------
static bool dfsDivide(const vector<int>& a, int idx, vector<int>& last, vector<int>& sz, int k) {
    if (idx == (int)a.size()) {
        for (int s : sz) {
            if (s < k) return false;
        }
        return true;
    }
    int val = a[idx];
    for (size_t g = 0; g < last.size(); g++) {
        if (last[g] < val) {
            int oldLast = last[g];
            last[g] = val;
            sz[g]++;
            bool ok = dfsDivide(a, idx + 1, last, sz, k);
            last[g] = oldLast;
            sz[g]--;
            if (ok) return true;
        }
    }
    last.push_back(val);
    sz.push_back(1);
    bool ok = dfsDivide(a, idx + 1, last, sz, k);
    last.pop_back();
    sz.pop_back();
    return ok;
}

static bool bruteDivide(vector<int> a, int k) {
    sort(a.begin(), a.end());
    vector<int> last, sz;
    return dfsDivide(a, 0, last, sz, k);
}

static void testCode05() {
    {
        vector<int> a = {1, 2, 2, 3, 3, 4, 4};
        CHECK(Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(a, 3) == true, "Code05 sample1");
        vector<int> b = {5, 6, 6, 7, 8};
        CHECK(Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(b, 3) == false, "Code05 sample2");
    }
    for (int t = 0; t < 4000; t++) {
        int n = rnd(1, 7);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 5);
        sort(a.begin(), a.end());
        int k = rnd(1, 4);
        bool want = bruteDivide(a, k);
        vector<int> b = a;
        bool got = Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(b, k);
        if (got != want) {
            printf("FAIL Code05: k=%d [", k);
            for (int x : a) printf("%d,", x);
            printf("] got=%d want=%d\n", (int)got, (int)want);
            failed++;
            return;
        }
    }
    // 边界：n=10^5 全部相同，最大词频 = n
    {
        vector<int> a(100000, 7);
        CHECK(Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(a, 1) == true, "Code05 all same k=1");
        CHECK(Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(a, 2) == false, "Code05 all same k=2");
    }
    // 边界：n=10^5 严格递增，k=n
    {
        vector<int> a(100000);
        for (int i = 0; i < 100000; i++) a[i] = i + 1;
        CHECK(Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(a, 100000) == true, "Code05 strict inc");
        CHECK(Code05_DivideArrayIncreasingSequences::canDivideIntoSubsequences(a, 50000) == true, "Code05 strict inc 2");
    }
}

// ------------------------------------------------------------
// Code06 最低加油次数：暴力枚举加油站子集
// ------------------------------------------------------------
static int bruteRefuel(int target, int startFuel, vector<vector<int>> stations) {
    int m = (int)stations.size();
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << m); mask++) {
        long long pos = 0, fuel = startFuel;
        int cnt = 0;
        bool ok = true;
        for (int i = 0; i < m; i++) {
            if (!(mask >> i & 1)) continue;
            long long need = stations[i][0] - pos;
            if (fuel < need) {
                ok = false;
                break;
            }
            fuel -= need;
            pos = stations[i][0];
            fuel += stations[i][1];
            cnt++;
        }
        if (!ok) continue;
        if (fuel >= target - pos) best = min(best, cnt);
    }
    return best == INT_MAX ? -1 : best;
}

static void testCode06() {
    {
        vector<vector<int>> s = {{10, 60}, {20, 30}, {30, 30}, {60, 40}};
        CHECK(Code06_MinimumNumberRefuelingStops::minRefuelStops(100, 10, s) == 2, "Code06 sample1");
        // startFuel=50 时在 10 号站加 60 升就能一路到 100，加油 1 次
        vector<vector<int>> t = {{10, 60}, {20, 30}, {30, 30}, {60, 40}};
        CHECK(Code06_MinimumNumberRefuelingStops::minRefuelStops(100, 50, t) == 1, "Code06 sample2");
        vector<vector<int>> w = {{10, 100}};
        CHECK(Code06_MinimumNumberRefuelingStops::minRefuelStops(100, 1, w) == -1, "Code06 sample3");
        vector<vector<int>> u;
        CHECK(Code06_MinimumNumberRefuelingStops::minRefuelStops(1, 1, u) == 0, "Code06 sample4");
    }
    for (int t = 0; t < 3000; t++) {
        int target = rnd(1, 40);
        int startFuel = rnd(1, 20);
        int m = rnd(0, 7);
        vector<int> pos;
        for (int i = 0; i < m; i++) pos.push_back(rnd(1, target));
        sort(pos.begin(), pos.end());
        pos.erase(unique(pos.begin(), pos.end()), pos.end());
        vector<vector<int>> s;
        for (int p : pos) s.push_back({p, rnd(1, 20)});
        int want = bruteRefuel(target, startFuel, s);
        vector<vector<int>> c = s;
        int got = Code06_MinimumNumberRefuelingStops::minRefuelStops(target, startFuel, c);
        if (got != want) {
            printf("FAIL Code06: target=%d start=%d got=%d want=%d\n", target, startFuel, got, want);
            failed++;
            return;
        }
    }
    // 边界：target=10^9，最多 500 个加油站，每个 10^9 油
    {
        int target = 1000000000;
        vector<vector<int>> s;
        // 第一个站在 2000000，startFuel 正好够开过去，加一次 10^9 油直接到终点
        for (int i = 0; i < 500; i++) {
            s.push_back({(i + 1) * 2000000, 1000000000});
        }
        int got = Code06_MinimumNumberRefuelingStops::minRefuelStops(target, 2000000, s);
        CHECK(got == 1, "Code06 large reachable in 1");
    }
    {
        int target = 1000000000;
        vector<vector<int>> s;
        for (int i = 0; i < 500; i++) {
            s.push_back({(i + 1) * 1900000, 1});
        }
        int got = Code06_MinimumNumberRefuelingStops::minRefuelStops(target, 1, s);
        CHECK(got == -1, "Code06 large unreachable");
    }
    {   // 恰好到达，剩余 0 也算到达
        vector<vector<int>> s = {{5, 5}};
        CHECK(Code06_MinimumNumberRefuelingStops::minRefuelStops(10, 5, s) == 1, "Code06 exactly zero fuel");
    }
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    if (failed == 0) {
        printf("all pass\n");
        return 0;
    }
    printf("%d test(s) failed\n", failed);
    return 1;
}