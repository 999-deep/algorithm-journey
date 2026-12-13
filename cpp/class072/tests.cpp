// ============================================================
// 第 072 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：5 个 cpp 的暴力对拍 + 题目最大数据边界检查
//   Code01 : 严格 LIS / 最长不下降子序列，O(n^2) 暴力 + 两版互拍
//   Code02 : 套娃信封，O(n^2) DP 暴力 + 1e5 规模交叉验证
//   Code03 : K 递增，逐组 O(m^2) LNDS 暴力 + 1e5 边界
//   Code04 : 数对链，O(n^2) DP 暴力 + 两版互拍 + 1000 边界
//   Code05 : 一次修改机会，枚举「块起点 × 修改值」的全暴力 + O(n^2) 参考解 + 1e5 边界
// ============================================================
#define NO_MAIN
#include "Code01_LongestIncreasingSubsequence.cpp"
#include "Code02_RussianDollEnvelopes.cpp"
#include "Code03_MinimumOperationsToMakeArraykIncreasing.cpp"
#include "Code04_MaximumLengthOfPairChain.cpp"
#include "Code05_LongestNoDecreaseModifyKSubarray.cpp"

#include <random>

static std::mt19937 rng(72);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// ------------------------------------------------------------
// 通用暴力：最长（严格 / 不下降）子序列，O(n^2)
// ------------------------------------------------------------
static int bruteLIS(const std::vector<int>& a, bool strict) {
    int n = (int)a.size();
    if (n == 0) return 0;
    std::vector<int> dp(n, 1);
    int best = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            bool ok = strict ? (a[j] < a[i]) : (a[j] <= a[i]);
            if (ok) dp[i] = std::max(dp[i], dp[j] + 1);
        }
        best = std::max(best, dp[i]);
    }
    return best;
}

// ============================================================
// Code01：最长递增 / 最长不下降子序列
// ============================================================
// 用原文件的 bs2 复现「最长不下降子序列」的流程（原注释说把 bs1 换成 bs2）
static int lisNoDecreaseByBs2(const std::vector<int>& a) {
    int n = (int)a.size();
    std::vector<int> ends(n, 0);
    int len = 0;
    for (int i = 0; i < n; i++) {
        int find = Code01_LongestIncreasingSubsequence::bs2(ends, len, a[i]);
        if (find == -1) ends[len++] = a[i];
        else ends[find] = a[i];
    }
    return len;
}

static void test01() {
    using C = Code01_LongestIncreasingSubsequence;
    // 小数据全类型随机：重复值多，专门压 >= / > 的边界
    for (int tc = 0; tc < 3000; tc++) {
        int n = rnd(1, 12);
        std::vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 5);
        int wantStrict = bruteLIS(a, true);
        int wantNoDec = bruteLIS(a, false);
        std::vector<int> b = a, c = a;
        int got1 = C::lengthOfLIS1(b);
        int got2 = C::lengthOfLIS2(c);
        int got3 = lisNoDecreaseByBs2(a);
        if (got1 != wantStrict || got2 != wantStrict || got3 != wantNoDec) {
            std::cout << "Code01 FAIL tc=" << tc << " wantStrict=" << wantStrict
                      << " wantNoDec=" << wantNoDec << " got1=" << got1
                      << " got2=" << got2 << " got3=" << got3 << "  arr:";
            for (int x : a) std::cout << ' ' << x;
            std::cout << "\n";
            std::exit(1);
        }
    }
    // 单点
    {
        std::vector<int> a = { 42 };
        if (C::lengthOfLIS1(a) != 1 || C::lengthOfLIS2(a) != 1) {
            std::cout << "Code01 FAIL single\n";
            std::exit(1);
        }
    }
    // 边界：n = 2500（LeetCode 上限），两版互拍
    {
        int n = 2500;
        std::vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000000000, 1000000000);
        std::vector<int> b = a;
        int got1 = C::lengthOfLIS1(a);
        int got2 = C::lengthOfLIS2(b);
        if (got1 != got2) {
            std::cout << "Code01 BIG FAIL got1=" << got1 << " got2=" << got2 << "\n";
            std::exit(1);
        }
        // 全相同：严格是 1，不下降是 n
        std::vector<int> same(n, 7);
        if (C::lengthOfLIS1(same) != 1) { std::cout << "Code01 SAME strict FAIL\n"; std::exit(1); }
        if (lisNoDecreaseByBs2(same) != n) { std::cout << "Code01 SAME nodec FAIL\n"; std::exit(1); }
        // 严格递增 / 严格递减
        std::vector<int> inc(n), dec(n);
        for (int i = 0; i < n; i++) { inc[i] = i; dec[i] = n - i; }
        if (C::lengthOfLIS2(inc) != n) { std::cout << "Code01 INC FAIL\n"; std::exit(1); }
        if (C::lengthOfLIS2(dec) != 1) { std::cout << "Code01 DEC FAIL\n"; std::exit(1); }
    }
    std::cout << "Code01_LongestIncreasingSubsequence ok\n";
}

// ============================================================
// Code02：俄罗斯套娃信封
// ============================================================
static int brute02(std::vector<std::vector<int>> env) {
    int n = (int)env.size();
    if (n == 0) return 0;
    std::sort(env.begin(), env.end(), [](const std::vector<int>& a, const std::vector<int>& b) {
        return a[0] != b[0] ? a[0] < b[0] : a[1] < b[1];
    });
    std::vector<int> dp(n, 1);
    int best = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (env[j][0] < env[i][0] && env[j][1] < env[i][1]) {
                dp[i] = std::max(dp[i], dp[j] + 1);
            }
        }
        best = std::max(best, dp[i]);
    }
    return best;
}

// 独立解：宽度升序、同宽高度降序，对高度做严格 LIS（lower_bound）
static int ref02(std::vector<std::vector<int>> env) {
    std::sort(env.begin(), env.end(), [](const std::vector<int>& a, const std::vector<int>& b) {
        return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
    });
    std::vector<int> tails;
    for (auto& e : env) {
        auto it = std::lower_bound(tails.begin(), tails.end(), e[1]);
        if (it == tails.end()) tails.push_back(e[1]);
        else *it = e[1];
    }
    return (int)tails.size();
}

static void test02() {
    using C = Code02_RussianDollEnvelopes;
    for (int tc = 0; tc < 3000; tc++) {
        int n = rnd(1, 9);
        std::vector<std::vector<int>> env(n, std::vector<int>(2));
        for (int i = 0; i < n; i++) {
            env[i][0] = rnd(1, 6);
            env[i][1] = rnd(1, 6);
        }
        int want = brute02(env);
        std::vector<std::vector<int>> a = env;
        int got = C::maxEnvelopes(a);
        if (got != want) {
            std::cout << "Code02 FAIL tc=" << tc << " want=" << want << " got=" << got << "\n";
            for (auto& e : env) std::cout << "  " << e[0] << ' ' << e[1] << "\n";
            std::exit(1);
        }
    }
    // 同宽同高的重复信封：只能挑一个
    {
        std::vector<std::vector<int>> env(5, std::vector<int>(2, 3));
        if (C::maxEnvelopes(env) != 1) { std::cout << "Code02 DUP FAIL\n"; std::exit(1); }
    }
    // 中等规模 2000：O(n^2) 暴力对拍
    {
        int n = 2000;
        std::vector<std::vector<int>> env(n, std::vector<int>(2));
        for (int i = 0; i < n; i++) { env[i][0] = rnd(1, 500); env[i][1] = rnd(1, 500); }
        int want = brute02(env);
        int got = C::maxEnvelopes(env);
        if (got != want) {
            std::cout << "Code02 MID FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 100000（LeetCode 上限），与独立解交叉验证
    {
        int n = 100000;
        std::vector<std::vector<int>> env(n, std::vector<int>(2));
        for (int i = 0; i < n; i++) { env[i][0] = rnd(1, 100000); env[i][1] = rnd(1, 100000); }
        int want = ref02(env);
        int got = C::maxEnvelopes(env);
        if (got != want) {
            std::cout << "Code02 BIG FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
        // 宽严格递增、高严格递增：答案必然是 n
        for (int i = 0; i < n; i++) { env[i][0] = i + 1; env[i][1] = i + 1; }
        got = C::maxEnvelopes(env);
        if (got != n) { std::cout << "Code02 BIG CHAIN FAIL got=" << got << "\n"; std::exit(1); }
    }
    std::cout << "Code02_RussianDollEnvelopes ok\n";
}

// ============================================================
// Code03：使数组 K 递增的最少操作次数
// ============================================================
static int brute03(const std::vector<int>& arr, int k) {
    int n = (int)arr.size();
    int ans = 0;
    for (int r = 0; r < k && r < n; r++) {
        std::vector<int> g;
        for (int j = r; j < n; j += k) g.push_back(arr[j]);
        int m = (int)g.size();
        std::vector<int> dp(m, 1);
        int best = 1;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < i; j++) {
                if (g[j] <= g[i]) dp[i] = std::max(dp[i], dp[j] + 1);
            }
            best = std::max(best, dp[i]);
        }
        ans += m - best;
    }
    return ans;
}

static void test03() {
    using C = Code03_MinimumOperationsToMakeArraykIncreasing;
    for (int tc = 0; tc < 3000; tc++) {
        int n = rnd(1, 12);
        int k = rnd(1, n);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(1, 5);
        int want = brute03(arr, k);
        std::vector<int> a = arr;
        int got = C::kIncreasing(a, k);
        if (got != want) {
            std::cout << "Code03 FAIL tc=" << tc << " n=" << n << " k=" << k
                      << " want=" << want << " got=" << got << "  arr:";
            for (int x : arr) std::cout << ' ' << x;
            std::cout << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 100000 = MAXN-1
    {
        int n = 100000;
        // k = n：每组只有一个数，答案 0
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(1, 1000000);
        if (C::kIncreasing(arr, n) != 0) { std::cout << "Code03 KEQN FAIL\n"; std::exit(1); }
        // k = 1 且整体递增：0；整体严格递减：n-1
        std::vector<int> inc(n), dec(n);
        for (int i = 0; i < n; i++) { inc[i] = i + 1; dec[i] = n - i; }
        if (C::kIncreasing(inc, 1) != 0) { std::cout << "Code03 INC FAIL\n"; std::exit(1); }
        if (C::kIncreasing(dec, 1) != n - 1) { std::cout << "Code03 DEC FAIL\n"; std::exit(1); }
        // k = 1000：每组 100 个数，用逐组暴力 O(m^2) 交叉验证（总代价 ~1e7）
        std::vector<int> rndArr(n);
        for (int i = 0; i < n; i++) rndArr[i] = rnd(1, 1000);
        int want = brute03(rndArr, 1000);
        int got = C::kIncreasing(rndArr, 1000);
        if (got != want) {
            std::cout << "Code03 BIG FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code03_MinimumOperationsToMakeArraykIncreasing ok\n";
}

// ============================================================
// Code04：最长数对链
// ============================================================
static int brute04(std::vector<std::vector<int>> pairs) {
    int n = (int)pairs.size();
    if (n == 0) return 0;
    std::sort(pairs.begin(), pairs.end(), [](const std::vector<int>& a, const std::vector<int>& b) {
        return a[0] < b[0];
    });
    std::vector<int> dp(n, 1);
    int best = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (pairs[j][1] < pairs[i][0]) dp[i] = std::max(dp[i], dp[j] + 1);
        }
        best = std::max(best, dp[i]);
    }
    return best;
}

static void test04() {
    using C = Code04_MaximumLengthOfPairChain;
    for (int tc = 0; tc < 3000; tc++) {
        int n = rnd(1, 10);
        std::vector<std::vector<int>> pairs(n, std::vector<int>(2));
        for (int i = 0; i < n; i++) {
            int l = rnd(1, 12);
            int r = l + rnd(1, 3);
            pairs[i][0] = l;
            pairs[i][1] = r;
        }
        int want = brute04(pairs);
        std::vector<std::vector<int>> a = pairs, b = pairs;
        int got1 = C::findLongestChain(a);
        int got2 = C::findLongestChain2(b);
        if (got1 != want || got2 != want) {
            std::cout << "Code04 FAIL tc=" << tc << " want=" << want
                      << " got1=" << got1 << " got2=" << got2 << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 1000（LeetCode 上限）
    {
        int n = 1000;
        std::vector<std::vector<int>> pairs(n, std::vector<int>(2));
        for (int i = 0; i < n; i++) {
            int l = rnd(1, 1000);
            pairs[i][0] = l;
            pairs[i][1] = l + rnd(1, 3);
        }
        int want = brute04(pairs);
        std::vector<std::vector<int>> a = pairs, b = pairs;
        int got1 = C::findLongestChain(a);
        int got2 = C::findLongestChain2(b);
        if (got1 != want || got2 != want) {
            std::cout << "Code04 BIG FAIL want=" << want << " got1=" << got1
                      << " got2=" << got2 << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code04_MaximumLengthOfPairChain ok\n";
}

// ============================================================
// Code05：有一次修改机会的最长不下降子序列
// ============================================================
// 全暴力：枚举修改块的起点与修改值，再 O(n^2) 求 LNDS
static int brute05(const std::vector<int>& arr, int k) {
    int n = (int)arr.size();
    if (k >= n) return n;
    std::vector<int> cand = arr;
    int mn = *std::min_element(arr.begin(), arr.end());
    int mx = *std::max_element(arr.begin(), arr.end());
    cand.push_back(mn - 1);
    cand.push_back(mx + 1);
    std::sort(cand.begin(), cand.end());
    cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
    int best = bruteLIS(arr, false);   // 机会不用
    for (int s = 0; s + k <= n; s++) {
        for (int v : cand) {
            std::vector<int> b = arr;
            for (int t = s; t < s + k; t++) b[t] = v;
            best = std::max(best, bruteLIS(b, false));
        }
    }
    return best;
}

// 独立参考解 O(n^2)：前缀 dp + 后缀 dp，按「块右端点」归并
static int ref05(const std::vector<int>& a, int k) {
    int n = (int)a.size();
    if (k >= n) return n;
    std::vector<int> dp(n, 1), rd(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (a[j] <= a[i]) dp[i] = std::max(dp[i], dp[j] + 1);
    }
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) if (a[i] <= a[j]) rd[i] = std::max(rd[i], rd[j] + 1);
    }
    int ans = 0;
    for (int i = 0; i < n; i++) ans = std::max(ans, dp[i]);   // 不用机会
    for (int j = k; j < n; j++) {
        int left = 0;
        for (int i = 0; i < j - k; i++) if (a[i] <= a[j]) left = std::max(left, dp[i]);
        ans = std::max(ans, left + k + rd[j]);
    }
    // 修改块一直顶到数组末尾：块右边没有元素可接，只接左边的子序列
    int leftEnd = 0;
    for (int i = 0; i < n - k; i++) leftEnd = std::max(leftEnd, dp[i]);
    ans = std::max(ans, leftEnd + k);
    return ans;
}

static int run05(const std::vector<int>& arr, int k) {
    using C = Code05_LongestNoDecreaseModifyKSubarray;
    C::n = (int)arr.size();
    C::k = k;
    for (int i = 0; i < C::n; i++) C::arr[i] = arr[i];
    return C::compute();
}

static void test05() {
    // 小数据：全暴力（枚举块 + 修改值）
    for (int tc = 0; tc < 1200; tc++) {
        int n = rnd(1, 9);
        int k = rnd(1, n);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(1, 5);
        int want = brute05(arr, k);
        int got = run05(arr, k);
        if (got != want) {
            std::cout << "Code05 FAIL tc=" << tc << " n=" << n << " k=" << k
                      << " want=" << want << " got=" << got << "  arr:";
            for (int x : arr) std::cout << ' ' << x;
            std::cout << "\n";
            std::exit(1);
        }
    }
    // 中等规模：O(n^2) 独立参考解
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(5, 120);
        int k = rnd(1, n);
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(1, 10);
        int want = ref05(arr, k);
        int got = run05(arr, k);
        if (got != want) {
            std::cout << "Code05 MID FAIL tc=" << tc << " n=" << n << " k=" << k
                      << " want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 100000 = MAXN-1
    {
        int n = 100000;
        // 整体递增：答案 n（怎么改都不亏）
        std::vector<int> inc(n), dec(n), same(n, 5);
        for (int i = 0; i < n; i++) { inc[i] = i + 1; dec[i] = n - i; }
        if (run05(inc, 1) != n) { std::cout << "Code05 BIG INC FAIL\n"; std::exit(1); }
        if (run05(inc, n / 2) != n) { std::cout << "Code05 BIG INC2 FAIL\n"; std::exit(1); }
        // 全相同：答案 n
        if (run05(same, 1) != n) { std::cout << "Code05 BIG SAME FAIL\n"; std::exit(1); }
        // 整体递减、k = 1：块 + 右侧一个数 = 2
        if (run05(dec, 1) != 2) { std::cout << "Code05 BIG DEC FAIL got=" << run05(dec, 1) << "\n"; std::exit(1); }
        // 整体递减、k = 50000：答案 k + 1
        if (run05(dec, 50000) != 50001) {
            std::cout << "Code05 BIG DEC2 FAIL got=" << run05(dec, 50000) << "\n";
            std::exit(1);
        }
        // 随机大数组：与 O(n^2) 参考解在小一档规模上再确认一次
        int m = 2000;
        std::vector<int> rndArr(m);
        for (int i = 0; i < m; i++) rndArr[i] = rnd(1, 1000);
        int want = ref05(rndArr, 300);
        int got = run05(rndArr, 300);
        if (got != want) {
            std::cout << "Code05 BIG RND FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code05_LongestNoDecreaseModifyKSubarray ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    std::cout << "all pass\n";
    return 0;
}