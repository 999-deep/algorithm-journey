// ============================================================
// 第 081 集【必备】状压dp-下  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests.exe   期望输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_NumberOfWaysWearDifferentHats.cpp"
#include "Code02_OptimalAccountBalancing.cpp"
#include "Code03_TheNumberOfGoodSubsets.cpp"
#include "Code04_DistributeRepeatingIntegers.cpp"

#include <random>

static mt19937 rng(20261211);

static int rnd(int l, int r) {
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

static int failCount = 0;

#define CHECK(cond, msg)                                                  \
    do {                                                                  \
        if (!(cond)) {                                                    \
            printf("FAIL: %s  (line %d)\n", msg, __LINE__);               \
            failCount++;                                                  \
        }                                                                 \
    } while (0)

// ============================================================
// Code01 : 每个人戴不同帽子的方案数
// 暴力：按人 DFS，枚举没被用过的喜欢的帽子
// ============================================================
static long long bruteHats(const vector<vector<int>>& arr, int pi, bool used[41]) {
    if (pi == (int)arr.size()) {
        return 1;
    }
    long long ans = 0;
    for (int hat : arr[pi]) {
        if (!used[hat]) {
            used[hat] = true;
            ans += bruteHats(arr, pi + 1, used);
            used[hat] = false;
        }
    }
    return ans;
}

static void testCode01() {
    // 小数据对拍
    for (int iter = 0; iter < 400; iter++) {
        int n = rnd(1, 4);
        int maxHat = rnd(1, 6);
        vector<vector<int>> arr(n);
        for (int i = 0; i < n; i++) {
            int k = rnd(1, maxHat);
            vector<int> pool(maxHat);
            for (int j = 0; j < maxHat; j++) pool[j] = j + 1;
            shuffle(pool.begin(), pool.end(), rng);
            arr[i].assign(pool.begin(), pool.begin() + k);
            sort(arr[i].begin(), arr[i].end());
        }
        bool used[41] = {false};
        long long expect = bruteHats(arr, 0, used) % 1000000007LL;
        int got = Code01_NumberOfWaysWearDifferentHats::numberWays(arr);
        if (expect != got) {
            printf("Code01 mismatch: n=%d expect=%lld got=%d\n", n, expect, got);
            failCount++;
        }
    }

    // 边界1：1 个人，1 顶帽子
    {
        vector<vector<int>> arr = {{1}};
        CHECK(Code01_NumberOfWaysWearDifferentHats::numberWays(arr) == 1, "Code01 n=1 单帽子");
    }
    // 边界2：人比帽子多，必然为 0
    {
        vector<vector<int>> arr(5, vector<int>{1, 2, 3});
        CHECK(Code01_NumberOfWaysWearDifferentHats::numberWays(arr) == 0, "Code01 人比帽子多");
    }
    // 边界3（最大数据）：10 个人都 40 顶帽子全能戴，答案 = P(40,10) mod
    {
        vector<vector<int>> arr(10);
        for (int i = 0; i < 10; i++) {
            for (int h = 1; h <= 40; h++) arr[i].push_back(h);
        }
        long long expect = 1;
        for (int i = 0; i < 10; i++) {
            expect = expect * (40 - i) % 1000000007LL;
        }
        int got = Code01_NumberOfWaysWearDifferentHats::numberWays(arr);
        CHECK(expect == got, "Code01 n=10 全 40 顶（P(40,10)）");
    }
    // 边界4：40 种帽子，10 个人只各自喜欢一顶且都不同 -> 1
    {
        vector<vector<int>> arr(10);
        for (int i = 0; i < 10; i++) arr[i].push_back(i + 1);
        CHECK(Code01_NumberOfWaysWearDifferentHats::numberWays(arr) == 1, "Code01 唯一解");
    }
}

// ============================================================
// Code02 : 最优账单平衡
// 暴力：把非零债务划分成若干组，统计「和为 0」的组数最大值 g，
//       答案 = 非零债务人数 n - g（组内 k 人还清只需 k-1 笔）
// ============================================================
static int bestZeroGroups;

static void partitionDfs(int idx, vector<long long>& groups, const vector<int>& d) {
    if (idx == (int)d.size()) {
        int c = 0;
        for (long long s : groups) {
            if (s == 0) c++;
        }
        bestZeroGroups = max(bestZeroGroups, c);
        return;
    }
    for (size_t i = 0; i < groups.size(); i++) {
        groups[i] += d[idx];
        partitionDfs(idx + 1, groups, d);
        groups[i] -= d[idx];
    }
    groups.push_back(d[idx]);
    partitionDfs(idx + 1, groups, d);
    groups.pop_back();
}

static vector<int> buildDebt(const vector<vector<int>>& tr) {
    map<int, long long> bal;
    for (const auto& t : tr) {
        bal[t[0]] -= t[2];
        bal[t[1]] += t[2];
    }
    vector<int> d;
    for (const auto& kv : bal) {
        if (kv.second != 0) d.push_back((int)kv.second);
    }
    return d;
}

static void testCode02() {
    for (int iter = 0; iter < 300; iter++) {
        int people = rnd(2, 5);
        int t = rnd(1, 6);
        vector<vector<int>> tr;
        for (int i = 0; i < t; i++) {
            int a = rnd(0, people - 1);
            int b = rnd(0, people - 1);
            while (b == a) b = rnd(0, people - 1);
            tr.push_back({a, b, rnd(1, 10)});
        }
        vector<int> d = buildDebt(tr);
        int n = (int)d.size();
        int expect;
        if (n == 0) {
            expect = 0;
        } else {
            bestZeroGroups = 0;
            vector<long long> groups;
            partitionDfs(0, groups, d);
            expect = n - bestZeroGroups;
        }
        int got = Code02_OptimalAccountBalancing::minTransfers(tr);
        if (expect != got) {
            printf("Code02 mismatch: n=%d expect=%d got=%d\n", n, expect, got);
            failCount++;
        }
    }

    // 边界：没有交易
    {
        vector<vector<int>> tr;
        CHECK(Code02_OptimalAccountBalancing::minTransfers(tr) == 0, "Code02 空交易");
    }
    // 边界：一条链 0->1->2 各 5 元，等价于 0->2，1 笔
    {
        vector<vector<int>> tr = {{0, 1, 5}, {1, 2, 5}};
        CHECK(Code02_OptimalAccountBalancing::minTransfers(tr) == 1, "Code02 链式抵扣");
    }
    // 边界：12 个非零债务（题目人员上限 0~12），两两互补 -> 6 笔
    {
        vector<vector<int>> tr;
        int amt[6] = {1, 1, 2, 2, 3, 3};
        for (int i = 0; i < 6; i++) {
            tr.push_back({i, i + 6, amt[i]});
        }
        CHECK(Code02_OptimalAccountBalancing::minTransfers(tr) == 6, "Code02 12 人 6 组");
    }
    // 边界：一个 3 人闭环 +1 +2 -3 -> 2 笔
    {
        vector<vector<int>> tr = {{0, 2, 1}, {1, 2, 2}};
        CHECK(Code02_OptimalAccountBalancing::minTransfers(tr) == 2, "Code02 三人闭环");
    }
    // 边界：13 号人（编号 12）可正常参与
    {
        vector<vector<int>> tr = {{12, 0, 7}};
        CHECK(Code02_OptimalAccountBalancing::minTransfers(tr) == 1, "Code02 编号 12");
    }
}

// ============================================================
// Code03 : 好子集的数目
// 暴力：枚举所有非空子集，直接算乘积，再判断乘积是否为「若干个互不相同质数之积」
// ============================================================
static bool squarefreeProduct(long long x) {
    if (x <= 1) return false;
    for (long long p = 2; p * p <= x; p++) {
        int e = 0;
        while (x % p == 0) {
            x /= p;
            e++;
        }
        if (e > 1) return false;
    }
    return true;
}

static int bruteGoodSubsets(const vector<int>& nums) {
    int n = (int)nums.size();
    long long ans = 0;
    for (int s = 1; s < (1 << n); s++) {
        long long prod = 1;
        for (int i = 0; i < n; i++) {
            if (s >> i & 1) prod *= nums[i];
        }
        if (squarefreeProduct(prod)) ans++;
    }
    return (int)(ans % 1000000007LL);
}

static void testCode03() {
    for (int iter = 0; iter < 300; iter++) {
        int n = rnd(1, 8);
        vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = rnd(1, 10);
        int expect = bruteGoodSubsets(nums);
        int got1 = Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets1(nums);
        int got2 = Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets2(nums);
        if (expect != got1 || expect != got2) {
            printf("Code03 mismatch: n=%d expect=%d v1=%d v2=%d\n", n, expect, got1, got2);
            failCount++;
        }
    }

    // 边界：全是 1 -> 0（乘积恒为 1）
    {
        vector<int> nums(100000, 1);
        CHECK(Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets1(nums) == 0, "Code03 全 1 v1");
        CHECK(Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets2(nums) == 0, "Code03 全 1 v2");
    }
    // 边界：1~30 各一个，两版一致
    {
        vector<int> nums;
        for (int i = 1; i <= 30; i++) nums.push_back(i);
        int a = Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets1(nums);
        int b = Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets2(nums);
        CHECK(a == b, "Code03 1~30 各一个 两版一致");
    }
    // 边界（最大数据）：10 万个元素，1~30 循环，两版一致
    {
        vector<int> nums(100000);
        for (int i = 0; i < 100000; i++) nums[i] = i % 30 + 1;
        int a = Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets1(nums);
        int b = Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets2(nums);
        CHECK(a == b, "Code03 10 万元素 两版一致");
        CHECK(a > 0, "Code03 10 万元素 答案非 0");
    }
    // 边界：10 万个 2，只能选一个 2 -> 答案 100000
    {
        vector<int> nums(100000, 2);
        CHECK(Code03_TheNumberOfGoodSubsets::numberOfGoodSubsets2(nums) == 100000, "Code03 全 2 -> 10 万");
    }
}

// ============================================================
// Code04 : 分配重复整数
// 暴力：按顾客 DFS，每个顾客挑一个「剩余个数够用」的值并扣掉 quota
// 注意：不同顾客可以拿同一个值，只要这个值的总数够分
// ============================================================
static bool bruteAssign(vector<int>& cnt, const vector<int>& quantity, int qi) {
    if (qi == (int)quantity.size()) return true;
    for (int v = 0; v < (int)cnt.size(); v++) {
        if (cnt[v] >= quantity[qi]) {
            cnt[v] -= quantity[qi];
            if (bruteAssign(cnt, quantity, qi + 1)) {
                cnt[v] += quantity[qi];
                return true;
            }
            cnt[v] += quantity[qi];
        }
    }
    return false;
}

static bool bruteDistribute(const vector<int>& nums, const vector<int>& quantity) {
    map<int, int> mp;
    for (int x : nums) mp[x]++;
    vector<int> cnt;
    for (const auto& kv : mp) cnt.push_back(kv.second);
    return bruteAssign(cnt, quantity, 0);
}

static void testCode04() {
    for (int iter = 0; iter < 300; iter++) {
        int n = rnd(1, 8);
        vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = rnd(1, 3);
        int m = rnd(1, 3);
        vector<int> quantity(m);
        for (int i = 0; i < m; i++) quantity[i] = rnd(1, 3);
        bool expect = bruteDistribute(nums, quantity);
        vector<int> nums2 = nums;
        bool got = Code04_DistributeRepeatingIntegers::canDistribute(nums2, quantity);
        if (expect != got) {
            printf("Code04 mismatch: expect=%d got=%d  nums:", (int)expect, (int)got);
            for (int x : nums) printf(" %d", x);
            printf("  q:");
            for (int x : quantity) printf(" %d", x);
            printf("\n");
            failCount++;
        }
    }

    // 边界：只有 1 个数，1 个顾客要 1 个 -> true
    {
        vector<int> nums = {5}, q = {1};
        CHECK(Code04_DistributeRepeatingIntegers::canDistribute(nums, q), "Code04 单值单顾客");
    }
    // 边界：订单总量超过总数 -> false
    {
        vector<int> nums = {1, 1, 2}, q = {2, 2};
        CHECK(!Code04_DistributeRepeatingIntegers::canDistribute(nums, q), "Code04 总量不够");
    }
    // 边界：同一个值被两位顾客抢 -> false
    {
        vector<int> nums = {1, 1, 1}, q = {2, 2};
        CHECK(!Code04_DistributeRepeatingIntegers::canDistribute(nums, q), "Code04 同值冲突");
    }
    // 边界（最大数据）：50 种值 × 2000 个 = 10 万个数，10 位顾客各要 1 个 -> true
    {
        vector<int> nums;
        for (int v = 1; v <= 50; v++) {
            for (int c = 0; c < 2000; c++) nums.push_back(v);
        }
        vector<int> q(10, 1);
        CHECK(Code04_DistributeRepeatingIntegers::canDistribute(nums, q), "Code04 10 万数据 10 位顾客");
    }
    // 边界（最大数据）：某位顾客要 2001 个，没有任何值够 -> false
    {
        vector<int> nums;
        for (int v = 1; v <= 50; v++) {
            for (int c = 0; c < 2000; c++) nums.push_back(v);
        }
        vector<int> q = {1, 1, 2001};
        CHECK(!Code04_DistributeRepeatingIntegers::canDistribute(nums, q), "Code04 单个订单超最大频次");
    }
    // 边界：10 位顾客各要 1000 个，50 种值各 2000 个，刚好两两分配 -> true
    {
        vector<int> nums;
        for (int v = 1; v <= 50; v++) {
            for (int c = 0; c < 2000; c++) nums.push_back(v);
        }
        vector<int> q(10, 1000);
        CHECK(Code04_DistributeRepeatingIntegers::canDistribute(nums, q), "Code04 每人 1000");
    }
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    if (failCount != 0) {
        printf("failed: %d checks\n", failCount);
        return 1;
    }
    printf("all pass\n");
    return 0;
}