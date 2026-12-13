// ============================================================
// 087【必备】动态规划中根据数据量猜解法的技巧  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 4 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       所以每个实现文件只需要编译一次、测试也只写一份。
// 检查内容：
//   1. 贿赂怪兽：4 个版本 vs 指数暴力（必须贿赂/可以选择贿赂两分支），
//      另外分三组数据：a、b 都不大 / a 很大 / b 很大，覆盖“根据数据量猜解法”。
//   2. 选 k 个数：枚举子集暴力判可行 + 结果合法性校验 + n = 10^6 边界。
//   3. 两个排列的 LCS：O(n^2) LCS 对拍 + n = 10^5 边界。
//   4. 严格递增最小操作数：带记忆的暴力搜索对拍 + n = m = 2000 边界。
// ============================================================
#define NO_MAIN
#include "Code01_BuyMonster.cpp"
#include "Code02_PickNumbersClosedSum.cpp"
#include "Code03_PermutationLCS.cpp"
#include "Code04_MakeArrayStrictlyIncreasing.cpp"

#include <random>
#include <chrono>

static mt19937_64 rng(20251211);

static int rnd(int l, int r) {
    return (int)(rng() % (unsigned long long)(r - l + 1)) + l;
}

static long long checks = 0;

static void expect(bool cond, const string& what) {
    if (!cond) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
    checks++;
}

// ============================================================
// 1. 贿赂怪兽
// 暴力：i 号怪兽能力 <= 当前能力时可以“过”或“贿赂”两条路，否则只能贿赂
// ============================================================
static int bruteBuy(int i, int n, long long ability, long long money,
                    const vector<int>& a, const vector<int>& b) {
    if (i > n) {
        return (int)money;
    }
    if (ability >= (long long)a[i]) {
        int r1 = bruteBuy(i + 1, n, ability, money, a, b);
        int r2 = bruteBuy(i + 1, n, ability + a[i], money + b[i], a, b);
        return min(r1, r2);
    }
    return bruteBuy(i + 1, n, ability + a[i], money + b[i], a, b);
}

static void testBuyMonster() {
    // 1.1 a、b 都不大：4 个版本全部和暴力对齐
    int T = 400;
    for (int t = 0; t < T; t++) {
        int n = rnd(1, 9);
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(0, 6);
            b[i] = rnd(1, 6);
        }
        int want = bruteBuy(1, n, 0, 0, a, b);
        int v1 = Code01_BuyMonster::compute1(n, a, b);
        int v2 = Code01_BuyMonster::compute2(n, a, b);
        int v3 = Code01_BuyMonster::compute3(n, a, b);
        int v4 = Code01_BuyMonster::compute4(n, a, b);
        if (!(v1 == want && v2 == want && v3 == want && v4 == want)) {
            cout << "buy fail: n=" << n << " want=" << want
                 << " v1=" << v1 << " v2=" << v2 << " v3=" << v3 << " v4=" << v4 << "\n";
            for (int i = 1; i <= n; i++) cout << "(" << a[i] << "," << b[i] << ") ";
            cout << "\n";
        }
        expect(v1 == want, "BuyMonster compute1 == brute");
        expect(v2 == want, "BuyMonster compute2 == brute");
        expect(v3 == want, "BuyMonster compute3 == brute");
        expect(v4 == want, "BuyMonster compute4 == brute");
    }

    // 1.2 a 很大（最高 1e8）、b 很小：compute1 / compute2 才是可行解法
    for (int t = 0; t < 80; t++) {
        int n = rnd(1, 14);
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 100000000);
            b[i] = rnd(1, 5);
        }
        int want = bruteBuy(1, n, 0, 0, a, b);
        int v1 = Code01_BuyMonster::compute1(n, a, b);
        int v2 = Code01_BuyMonster::compute2(n, a, b);
        expect(v1 == want, "BuyMonster compute1 == brute (a 很大)");
        expect(v2 == want, "BuyMonster compute2 == brute (a 很大)");
    }

    // 1.3 a 很小、b 很大（最高 1e8）：compute3 / compute4 才是可行解法
    for (int t = 0; t < 80; t++) {
        int n = rnd(1, 14);
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(0, 5);
            b[i] = rnd(1, 100000000);
        }
        int want = bruteBuy(1, n, 0, 0, a, b);
        int v3 = Code01_BuyMonster::compute3(n, a, b);
        int v4 = Code01_BuyMonster::compute4(n, a, b);
        expect(v3 == want, "BuyMonster compute3 == brute (b 很大)");
        expect(v4 == want, "BuyMonster compute4 == brute (b 很大)");
    }

    // 1.4 中等规模交叉验证：n 大一些，4 个版本必须一致
    for (int t = 0; t < 20; t++) {
        int n = rnd(100, 300);
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 4);
            b[i] = rnd(1, 3);
        }
        int v1 = Code01_BuyMonster::compute1(n, a, b);
        int v2 = Code01_BuyMonster::compute2(n, a, b);
        int v3 = Code01_BuyMonster::compute3(n, a, b);
        int v4 = Code01_BuyMonster::compute4(n, a, b);
        expect(v1 == v2 && v2 == v3 && v3 == v4, "BuyMonster 4 版本一致 (n 中等)");
    }

    // 1.5 手造边界
    {
        // n = 1，能力 0 < a[1]：必须贿赂
        vector<int> a1 = {0, 5}, b1 = {0, 7};
        expect(Code01_BuyMonster::compute1(1, a1, b1) == 7, "BuyMonster n=1 必须贿赂");
        expect(Code01_BuyMonster::compute3(1, a1, b1) == 7, "BuyMonster n=1 必须贿赂 v3");
        // n = 1，a[1] = 0：能力 0 >= 0，直接通过
        vector<int> a2 = {0, 0}, b2 = {0, 5};
        expect(Code01_BuyMonster::compute1(1, a2, b2) == 0, "BuyMonster n=1 可以直接过");
        expect(Code01_BuyMonster::compute4(1, a2, b2) == 0, "BuyMonster n=1 可以直接过 v4");
        // 全部 a = 0：一分钱不花
        int n = 50;
        vector<int> a3(n + 1, 0), b3(n + 1, 3);
        expect(Code01_BuyMonster::compute1(n, a3, b3) == 0, "BuyMonster 全 0 能力");
        expect(Code01_BuyMonster::compute2(n, a3, b3) == 0, "BuyMonster 全 0 能力 v2");
        expect(Code01_BuyMonster::compute3(n, a3, b3) == 0, "BuyMonster 全 0 能力 v3");
        expect(Code01_BuyMonster::compute4(n, a3, b3) == 0, "BuyMonster 全 0 能力 v4");
        // 能力永远追不上下一只怪兽：只能一路贿赂，答案 = 全部 b 之和
        // 0 -> 1 -> 4 -> 11 -> 26，始终小于下一只怪兽的能力
        vector<int> a4 = {0, 1, 3, 7, 15, 31};
        vector<int> b4 = {0, 1, 2, 3, 4, 5};
        expect(Code01_BuyMonster::compute1(5, a4, b4) == 15, "BuyMonster 全贿赂");
        expect(Code01_BuyMonster::compute3(5, a4, b4) == 15, "BuyMonster 全贿赂 v3");
        expect(bruteBuy(1, 5, 0, 0, a4, b4) == 15, "BuyMonster 全贿赂 == 暴力");
    }
    cout << "  [1/4] BuyMonster ok\n";
}

// ============================================================
// 2. 选 k 个数使两集合和相差 <= 1
// ============================================================
static bool validPick(int n, int k, const vector<int>& ans) {
    if (ans.empty()) {
        return true;   // 空数组表示“做不到”，由调用方再判定是否真的做不到
    }
    if ((int)ans.size() != k) {
        return false;
    }
    vector<char> seen(n + 1, 0);
    long long s = 0;
    for (int x : ans) {
        if (x < 1 || x > n || seen[x]) {
            return false;
        }
        seen[x] = 1;
        s += x;
    }
    long long S = (long long)(n + 1) * n / 2;
    return llabs(s - (S - s)) <= 1;
}

// 暴力：枚举所有 k 元子集，看最小差能否 <= 1
static bool brutePossible(int n, int k) {
    long long S = (long long)(n + 1) * n / 2;
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount((unsigned)mask) != k) {
            continue;
        }
        long long s = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                s += i + 1;
            }
        }
        best = min(best, llabs(2 * s - S));
    }
    return best <= 1;
}

// 独立判定：能凑出的 k 个数的和落在 [minKSum, maxKSum] 连续区间上
static bool formulaPossible(int n, int k) {
    long long S = (long long)(n + 1) * n / 2;
    long long minKSum = (long long)(k + 1) * k / 2;
    long long maxKSum = minKSum + (long long)(n - k) * k;
    long long need = S / 2;
    if (need >= minKSum && need <= maxKSum) {
        return true;
    }
    if ((S & 1) == 1) {
        need = S / 2 + 1;
        if (need >= minKSum && need <= maxKSum) {
            return true;
        }
    }
    return false;
}

static void testPickNumbers() {
    // 2.1 小规模：和枚举子集的暴力完全一致
    for (int n = 2; n <= 12; n++) {
        for (int k = 1; k <= n; k++) {
            vector<int> ans = Code02_PickNumbersClosedSum::pick(n, k);
            bool want = brutePossible(n, k);
            expect(validPick(n, k, ans), "Pick 结果合法 n=" + to_string(n) + " k=" + to_string(k));
            expect(!ans.empty() == want, "Pick 可行性与暴力一致 n=" + to_string(n) + " k=" + to_string(k));
            expect(Code02_PickNumbersClosedSum::pass(n, k, ans),
                   "Pick pass() 通过 n=" + to_string(n) + " k=" + to_string(k));
        }
    }

    // 2.2 大边界：n 到 10^6，校验结果合法性 + 可行性判定
    vector<pair<int, int>> cases = {
        {1000000, 1}, {1000000, 2}, {1000000, 3}, {1000000, 499999},
        {1000000, 500000}, {1000000, 500001}, {1000000, 999999}, {1000000, 1000000},
        {999999, 1}, {999999, 500000}, {2, 1}, {2, 2}, {3, 1}, {3, 2}, {3, 3}};
    for (int t = 0; t < 300; t++) {
        int n = rnd(2, 1000000);
        int k = rnd(1, n);
        cases.push_back({n, k});
    }
    for (auto& c : cases) {
        int n = c.first, k = c.second;
        vector<int> ans = Code02_PickNumbersClosedSum::pick(n, k);
        expect(validPick(n, k, ans), "Pick 大边界结果合法 n=" + to_string(n) + " k=" + to_string(k));
        expect(!ans.empty() == formulaPossible(n, k),
               "Pick 大边界可行性 n=" + to_string(n) + " k=" + to_string(k));
    }
    cout << "  [2/4] PickNumbersClosedSum ok\n";
}

// ============================================================
// 3. 两个排列的最长公共子序列
// ============================================================
static int bruteLCS(const vector<int>& a, const vector<int>& b) {
    int n = (int)a.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[n][n];
}

static int runPermutationLCS(const vector<int>& pa, const vector<int>& pb) {
    int n = (int)pa.size();
    expect((int)pb.size() == n, "PermutationLCS 两个排列等长");
    Code03_PermutationLCS::n = n;
    for (int i = 0; i < n; i++) {
        Code03_PermutationLCS::a[i] = pa[i];
        Code03_PermutationLCS::b[i] = pb[i];
    }
    return Code03_PermutationLCS::compute();
}

static void testPermutationLCS() {
    // 3.1 小规模随机排列 vs O(n^2) LCS
    for (int t = 0; t < 600; t++) {
        int n = rnd(1, 9);
        vector<int> p(n), q(n);
        for (int i = 0; i < n; i++) {
            p[i] = i + 1;
            q[i] = i + 1;
        }
        shuffle(p.begin(), p.end(), rng);
        shuffle(q.begin(), q.end(), rng);
        int want = bruteLCS(p, q);
        int got = runPermutationLCS(p, q);
        expect(got == want, "PermutationLCS == brute n=" + to_string(n));
    }

    // 3.2 n = 10^5 边界
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = i + 1;
        }
        // 两个排列相同 -> LCS = n
        expect(runPermutationLCS(p, p) == n, "PermutationLCS 相同排列 = n");
        // 两个排列互为逆序 -> LCS = 1
        vector<int> r(p.rbegin(), p.rend());
        expect(runPermutationLCS(p, r) == 1, "PermutationLCS 互为逆序 = 1");
        // 随机排列 vs 自己 -> LCS = n
        vector<int> s(n);
        for (int i = 0; i < n; i++) {
            s[i] = i + 1;
        }
        shuffle(s.begin(), s.end(), rng);
        expect(runPermutationLCS(s, s) == n, "PermutationLCS 随机排列 vs 自己 = n");
        // a 逆序、b 正序 -> 映射后是严格递减，LIS = 1
        expect(runPermutationLCS(r, p) == 1, "PermutationLCS 逆序 vs 正序 = 1");
        // a 正序、b 是 a 的“前后两半交换”：b = n/2+1..n, 1..n/2
        // 映射到 a 的下标后是 n/2+1..n, 1..n/2，LIS = n/2
        vector<int> rot(n);
        for (int i = 0; i < n; i++) {
            rot[i] = (i + n / 2) % n + 1;
        }
        expect(runPermutationLCS(p, rot) == n / 2, "PermutationLCS 两半交换 = n/2");
    }
    cout << "  [3/4] PermutationLCS ok\n";
}

// ============================================================
// 4. 使数组严格递增的最小操作数
// ============================================================
static int bruteMake(int i, int pre, const vector<int>& arr1, const vector<int>& arr2,
                     map<pair<int, int>, int>& memo) {
    if (i == (int)arr1.size()) {
        return 0;
    }
    pair<int, int> key = {i, pre};
    auto it = memo.find(key);
    if (it != memo.end()) {
        return it->second;
    }
    int ans = INT_MAX;
    if (arr1[i] > pre) {
        int r = bruteMake(i + 1, arr1[i], arr1, arr2, memo);
        if (r != INT_MAX) {
            ans = min(ans, r);
        }
    }
    for (int v : arr2) {
        if (v > pre) {
            int r = bruteMake(i + 1, v, arr1, arr2, memo);
            if (r != INT_MAX) {
                ans = min(ans, 1 + r);
            }
        }
    }
    memo[key] = ans;
    return ans;
}

static int runBruteMake(const vector<int>& arr1, const vector<int>& arr2) {
    map<pair<int, int>, int> memo;
    int r = bruteMake(0, INT_MIN, arr1, arr2, memo);
    return r == INT_MAX ? -1 : r;
}

static void testMakeArray() {
    // 4.1 小规模 vs 记忆化暴力
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 6);
        int m = rnd(1, 5);
        vector<int> arr1(n), arr2(m);
        for (int i = 0; i < n; i++) {
            arr1[i] = rnd(0, 10);
        }
        for (int i = 0; i < m; i++) {
            arr2[i] = rnd(0, 10);
        }
        int want = runBruteMake(arr1, arr2);
        int v1 = Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(arr1, arr2);
        int v2 = Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(arr1, arr2);
        expect(v1 == want, "MakeArray v1 == brute");
        expect(v2 == want, "MakeArray v2 == brute");
    }

    // 4.2 手造边界
    {
        vector<int> a1 = {1, 5, 3, 6, 7};
        vector<int> b1 = {1, 3, 2, 4};
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(a1, b1) == 1, "MakeArray 样例 1");
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(a1, b1) == 1, "MakeArray 样例 1 v2");

        vector<int> a2 = {1, 5, 3, 6, 7};
        vector<int> b2 = {4, 3, 1};
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(a2, b2) == 2, "MakeArray 样例 2");
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(a2, b2) == 2, "MakeArray 样例 2 v2");

        vector<int> a3 = {1, 5, 3, 6, 7};
        vector<int> b3 = {1, 6, 3, 3};
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(a3, b3) == -1, "MakeArray 无解");
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(a3, b3) == -1, "MakeArray 无解 v2");

        // 长度 1 的 arr1，本来就有序
        vector<int> a4 = {5};
        vector<int> b4 = {1};
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(a4, b4) == 0, "MakeArray 长度 1");
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(a4, b4) == 0, "MakeArray 长度 1 v2");

        // arr2 有重复：去重后是 {2,3}，把后两个 1 换成 2、3
        vector<int> a5 = {1, 1, 1};
        vector<int> b5 = {2, 2, 2, 3, 3};
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(a5, b5) == 2, "MakeArray arr2 去重");
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(a5, b5) == 2, "MakeArray arr2 去重 v2");
        expect(runBruteMake(a5, b5) == 2, "MakeArray arr2 去重 == 暴力");
    }

    // 4.3 n = m = 2000 边界（LeetCode 允许的最大规模）
    {
        int n = 2000;
        vector<int> arr1(n), arr2(n);
        for (int i = 0; i < n; i++) {
            arr1[i] = rnd(0, 1000000000);
            arr2[i] = rnd(0, 1000000000);
        }
        int v1 = Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(arr1, arr2);
        int v2 = Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(arr1, arr2);
        expect(v1 == v2, "MakeArray 2000 规模两版本一致");

        // 已经严格递增 -> 0 次操作
        for (int i = 0; i < n; i++) {
            arr1[i] = i;
        }
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(arr1, arr2) == 0, "MakeArray 已递增 = 0");
        expect(Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(arr1, arr2) == 0, "MakeArray 已递增 = 0 v2");

        // arr1 全是 0，arr2 = 1..n -> 保留第 1 个 0，剩下 n-1 个换成 1..n-1
        for (int i = 0; i < n; i++) {
            arr1[i] = 0;
            arr2[i] = i + 1;
        }
        int r1 = Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(arr1, arr2);
        int r2 = Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(arr1, arr2);
        expect(r1 == n - 1 && r2 == n - 1, "MakeArray 全 0 + 1..n 答案 n-1");
    }
    cout << "  [4/4] MakeArrayStrictlyIncreasing ok\n";
}

int main() {
    auto start = chrono::steady_clock::now();
    cout << "测试开始\n";
    testBuyMonster();
    testPickNumbers();
    testPermutationLCS();
    testMakeArray();
    auto end = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(end - start).count();
    cout << "测试结束，共 " << checks << " 项检查，用时 " << ms << " ms\n";
    cout << "all pass\n";
    return 0;
}