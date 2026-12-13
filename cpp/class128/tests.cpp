// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  tests.cpp
// 对拍思路：
//   1) 每题都用一份「暴力/枚举」独立实现做标准答案，随机小数据对拍；
//   2) 大边界单独跑：n=10^5 / 10^6 级别，确认不崩、答案合理（与独立算法或
//      构造好的已知答案比对）；
//   3) 同一题的多版本（best1/best2、lcs1/lcs2、superEggDrop1/2）互相交叉验证。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
//       （递归不深，无需加大栈；Code03 的 next 表约 100MB，属正常静态内存）
// 运行：.\tests.exe   必须打印 all pass
// ============================================================
#define NO_MAIN

#include "Code01_ApplesPlates.cpp"
#include "Code01_SplitNumber.cpp"
#include "Code02_BestDeploy1.cpp"
#include "Code02_BestDeploy2.cpp"
#include "Code03_AddLimitLcs.cpp"
#include "Code04_EggDrop.cpp"
#include "Code05_MaximizeMedian1.cpp"
#include "Code05_MaximizeMedian2.cpp"
#include "Code06_MarblesInBags.cpp"

static mt19937_64 rng(20261211ULL);

static int rndInt(int l, int r) {
    return l + (int)(rng() % (unsigned long long)(r - l + 1));
}

static int failCount = 0;

static void checkTrue(bool cond, const string& msg) {
    if (!cond) {
        ++failCount;
        cout << "[FAIL] " << msg << '\n';
    }
}

static void checkEq(long long got, long long expect, const string& msg) {
    if (got != expect) {
        ++failCount;
        cout << "[FAIL] " << msg << " got=" << got << " expect=" << expect << '\n';
    }
}

// ------------------------------------------------------------
// 1. 苹果和盘子：暴力枚举「非降序列」，最多 n 项，和为 m
// ------------------------------------------------------------
static int bruteApplesRec(int rem, int platesLeft, int last) {
    if (rem == 0) {
        return 1;
    }
    if (platesLeft == 0) {
        return 0;
    }
    int ans = 0;
    for (int v = last; v <= rem; v++) {
        ans += bruteApplesRec(rem - v, platesLeft - 1, v);
    }
    return ans;
}

static int bruteApples(int m, int n) {
    return bruteApplesRec(m, n, 1);
}

static void testApplesPlates() {
    for (int m = 0; m <= 10; m++) {
        for (int n = 0; n <= 10; n++) {
            int got = Code01_ApplesPlates::compute(m, n);
            int expect = bruteApples(m, n);
            checkEq(got, expect, "ApplesPlates m=" + to_string(m) + " n=" + to_string(n));
        }
    }
    // n > m 时应当与 n = m 相同
    checkEq(Code01_ApplesPlates::compute(3, 10), Code01_ApplesPlates::compute(3, 3), "ApplesPlates n>m");
    // 最大边界 m=n=10
    checkEq(Code01_ApplesPlates::compute(10, 10), bruteApples(10, 10), "ApplesPlates 10,10");
}

// ------------------------------------------------------------
// 2. 数的划分：暴力枚举「恰好 n 个正整数」的非降序列
// ------------------------------------------------------------
static int bruteSplitRec(int rem, int partsLeft, int last) {
    if (partsLeft == 0) {
        return rem == 0 ? 1 : 0;
    }
    if ((long long)last * partsLeft > rem) {
        return 0;
    }
    int ans = 0;
    for (int v = last; (long long)v * partsLeft <= rem; v++) {
        ans += bruteSplitRec(rem - v, partsLeft - 1, v);
    }
    return ans;
}

static int bruteSplit(int m, int n) {
    return bruteSplitRec(m, n, 1);
}

static void testSplitNumber() {
    for (int m = 1; m <= 60; m++) {
        for (int n = 1; n <= 6; n++) {
            int got = Code01_SplitNumber::compute(m, n);
            int expect = bruteSplit(m, n);
            checkEq(got, expect, "SplitNumber m=" + to_string(m) + " n=" + to_string(n));
        }
    }
    // 边界：n > m 必为 0；m = n 必为 1
    checkEq(Code01_SplitNumber::compute(5, 6), 0, "SplitNumber n>m");
    checkEq(Code01_SplitNumber::compute(200, 2), 100, "SplitNumber 200,2");
    checkEq(Code01_SplitNumber::compute(200, 1), 1, "SplitNumber 200,1");
    checkEq(Code01_SplitNumber::compute(200, 6), bruteSplit(200, 6), "SplitNumber 200,6");
}

// ------------------------------------------------------------
// 3/4. 最好的部署：枚举全部部署顺序（n <= 7）
// ------------------------------------------------------------
static int bruteDeploy(int n, const vector<int>& a, const vector<int>& b, const vector<int>& c) {
    vector<int> perm(n);
    for (int i = 0; i < n; i++) {
        perm[i] = i + 1;
    }
    int best = 0;
    bool first = true;
    do {
        vector<char> done(n + 2, 0);
        int gain = 0;
        for (int x : perm) {
            int cnt = 0;
            if (x > 1 && done[x - 1]) {
                cnt++;
            }
            if (x < n && done[x + 1]) {
                cnt++;
            }
            gain += cnt == 0 ? a[x] : (cnt == 1 ? b[x] : c[x]);
            done[x] = 1;
        }
        if (first || gain > best) {
            best = gain;
            first = false;
        }
    } while (next_permutation(perm.begin(), perm.end()));
    return best;
}

static void testBestDeploy() {
    for (int iter = 0; iter < 300; iter++) {
        int n = rndInt(1, 7);
        vector<int> a(n + 1), b(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rndInt(0, 100);
            b[i] = rndInt(0, 100);
            c[i] = rndInt(0, 100);
        }
        int expect = bruteDeploy(n, a, b, c);

        // Code02_BestDeploy1：区间 dp 和线性 dp 两版都要对上暴力
        Code02_BestDeploy1::n = n;
        for (int i = 1; i <= n; i++) {
            Code02_BestDeploy1::no[i] = a[i];
            Code02_BestDeploy1::one[i] = b[i];
            Code02_BestDeploy1::both[i] = c[i];
        }
        int got1 = Code02_BestDeploy1::best1();
        int got2 = Code02_BestDeploy1::best2();
        checkEq(got1, expect, "BestDeploy1.best1 n=" + to_string(n));
        checkEq(got2, expect, "BestDeploy1.best2 n=" + to_string(n));

        // Code02_BestDeploy2：CF 版的 O(n) 解
        Code02_BestDeploy2::n = n;
        for (int i = 1; i <= n; i++) {
            Code02_BestDeploy2::a[i] = a[i];
            Code02_BestDeploy2::b[i] = b[i];
            Code02_BestDeploy2::c[i] = c[i];
        }
        checkEq(Code02_BestDeploy2::compute(), expect, "BestDeploy2 n=" + to_string(n));
    }
    // 全 0 收益：任意顺序都是 0
    Code02_BestDeploy2::n = 3;
    for (int i = 1; i <= 3; i++) {
        Code02_BestDeploy2::a[i] = Code02_BestDeploy2::b[i] = Code02_BestDeploy2::c[i] = 0;
    }
    checkEq(Code02_BestDeploy2::compute(), 0, "BestDeploy2 all zero");
    // 大边界：n = 3000 全 1，答案应当是 3000（每台机器无论邻居如何都得 1）
    int bigN = 3000;
    Code02_BestDeploy2::n = bigN;
    for (int i = 1; i <= bigN; i++) {
        Code02_BestDeploy2::a[i] = Code02_BestDeploy2::b[i] = Code02_BestDeploy2::c[i] = 1;
    }
    checkEq(Code02_BestDeploy2::compute(), bigN, "BestDeploy2 n=3000");
    // 大边界：a=0,b=0,c=1 -> 只有「左右邻居都先部署」的机器能拿 1。
    // 手工推导：奇数位的机器先全部署，再部署偶数位，偶数位都能拿 c，
    // 最多 (n-1)/2 台，所以 n=3000 时答案是 1499。
    for (int i = 1; i <= bigN; i++) {
        Code02_BestDeploy2::a[i] = 0;
        Code02_BestDeploy2::b[i] = 0;
        Code02_BestDeploy2::c[i] = 1;
    }
    checkEq(Code02_BestDeploy2::compute(), (bigN - 1) / 2, "BestDeploy2 c-only");
}

// ------------------------------------------------------------
// 5. 增加限制的 LCS：小数据 lcs1 vs lcs2，大数据用构造答案
// ------------------------------------------------------------
static string rndString(int len, int alpha) {
    string s(len, 'a');
    for (int i = 0; i < len; i++) {
        s[i] = (char)('a' + rndInt(0, alpha - 1));
    }
    return s;
}

static void testAddLimitLcs() {
    for (int iter = 0; iter < 400; iter++) {
        int n = rndInt(1, 14);
        int m = rndInt(1, 10);
        int alpha = rndInt(1, 3); // 小字母表，保证有较多匹配
        string s1 = rndString(n, alpha);
        string s2 = rndString(m, alpha);
        int a1 = Code03_AddLimitLcs::lcs1(s1, s2);
        int a2 = Code03_AddLimitLcs::lcs2(s1, s2);
        checkEq(a2, a1, "AddLimitLcs s1=" + s1 + " s2=" + s2);
        checkTrue(a1 <= min(n, m), "AddLimitLcs <= min(n,m)");
    }
    // 边界：完全相同的短串
    checkEq(Code03_AddLimitLcs::lcs2("abc", "abc"), 3, "AddLimitLcs abc/abc");
    checkEq(Code03_AddLimitLcs::lcs2("a", "ba"), 1, "AddLimitLcs a/ba");
    // 大数据：s1 = "ab" 重复 n/2 次，s2 = "ab" 重复 m/2 次，答案必为 m
    {
        const int bigN = 1000000;
        const int bigM = 1000;
        string s1, s2;
        s1.reserve(bigN);
        s2.reserve(bigM);
        for (int i = 0; i < bigN / 2; i++) {
            s1 += "ab";
        }
        for (int i = 0; i < bigM / 2; i++) {
            s2 += "ab";
        }
        checkEq(Code03_AddLimitLcs::lcs2(s1, s2), bigM, "AddLimitLcs big ab");
    }
    // 大数据：s1 全是 a，s2 全是 a，答案 m
    {
        const int bigN = 1000000;
        const int bigM = 1000;
        string s1(bigN, 'a');
        string s2(bigM, 'a');
        checkEq(Code03_AddLimitLcs::lcs2(s1, s2), bigM, "AddLimitLcs big a");
    }
    // 大数据：s1 只有一个 a 在最前面，s2 有 1000 个 a，答案 1
    {
        string s1(1000000, 'z');
        s1[0] = 'a';
        string s2(1000, 'a');
        checkEq(Code03_AddLimitLcs::lcs2(s1, s2), 1, "AddLimitLcs big single a");
    }
}

// ------------------------------------------------------------
// 6. 扔鸡蛋：经典 O(k*n^2) 区间尝试做标准答案
// ------------------------------------------------------------
static int bruteEgg(int k, int n) {
    vector<vector<int>> dp(k + 1, vector<int>(n + 1, 0));
    for (int j = 1; j <= n; j++) {
        dp[1][j] = j;
    }
    for (int i = 2; i <= k; i++) {
        for (int j = 1; j <= n; j++) {
            int best = INT_MAX;
            for (int x = 1; x <= j; x++) {
                best = min(best, 1 + max(dp[i - 1][x - 1], dp[i][j - x]));
            }
            dp[i][j] = best;
        }
    }
    return dp[k][n];
}

static void testEggDrop() {
    for (int k = 1; k <= 5; k++) {
        for (int n = 1; n <= 40; n++) {
            int expect = bruteEgg(k, n);
            checkEq(Code04_EggDrop::superEggDrop1(k, n), expect,
                    "EggDrop1 k=" + to_string(k) + " n=" + to_string(n));
            checkEq(Code04_EggDrop::superEggDrop2(k, n), expect,
                    "EggDrop2 k=" + to_string(k) + " n=" + to_string(n));
        }
    }
    // 最大边界 k=100, n=10000：两版必须一致，且答案落在 [14, 10000]
    int big1 = Code04_EggDrop::superEggDrop1(100, 10000);
    int big2 = Code04_EggDrop::superEggDrop2(100, 10000);
    checkEq(big2, big1, "EggDrop big 100/10000");
    checkTrue(big1 >= 14 && big1 <= 10000, "EggDrop big range");
    // k 很大时等价于二分：2^t >= n+1 -> t = 14
    checkEq(Code04_EggDrop::superEggDrop1(100, 10000), 14, "EggDrop 100 eggs == binary search");
    // k=1 退化为线性：答案 n
    checkEq(Code04_EggDrop::superEggDrop1(1, 10000), 10000, "EggDrop k=1");
}

// ------------------------------------------------------------
// 7. 相邻必选的最大中位数：暴力枚举合法子集
// ------------------------------------------------------------
static void testMaximizeMedian1() {
    for (int iter = 0; iter < 400; iter++) {
        int n = rndInt(2, 10);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = rndInt(1, 30);
        }
        int expect = Code05_MaximizeMedian1::right(arr);
        int got = Code05_MaximizeMedian1::maximizeMedian(arr);
        checkEq(got, expect, "MaximizeMedian1 n=" + to_string(n));
    }
    // 全相同：答案就是该值
    vector<int> same(5, 7);
    checkEq(Code05_MaximizeMedian1::maximizeMedian(same), 7, "MaximizeMedian1 same");
    // 最大边界 n=10^5：只验证可跑、答案在 [min,max] 内
    {
        vector<int> big(100000);
        for (int i = 0; i < (int)big.size(); i++) {
            big[i] = rndInt(1, 1000000000);
        }
        int got = Code05_MaximizeMedian1::maximizeMedian(big);
        int mn = *min_element(big.begin(), big.end());
        int mx = *max_element(big.begin(), big.end());
        checkTrue(got >= mn && got <= mx, "MaximizeMedian1 big range");
    }
}

// ------------------------------------------------------------
// 8. 最大平均值 + 最大上中位数：暴力枚举合法子集
// ------------------------------------------------------------
static void bruteAvgMedian(const vector<int>& arr, double& bestAvg, int& bestMedian) {
    int n = (int)arr.size();
    bestAvg = -1e18;
    bestMedian = INT_MIN;
    for (int mask = 1; mask < (1 << n); mask++) {
        bool ok = true;
        for (int i = 0; i + 1 < n; i++) {
            if (!(mask >> i & 1) && !(mask >> (i + 1) & 1)) {
                ok = false;
                break;
            }
        }
        if (!ok) {
            continue;
        }
        vector<int> picked;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                picked.push_back(arr[i]);
            }
        }
        double sum = 0;
        for (int x : picked) {
            sum += x;
        }
        bestAvg = max(bestAvg, sum / (double)picked.size());
        sort(picked.begin(), picked.end());
        bestMedian = max(bestMedian, picked[(picked.size() - 1) / 2]);
    }
}

static void testMaximizeMedian2() {
    for (int iter = 0; iter < 300; iter++) {
        int n = rndInt(2, 12);
        vector<int> arr(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            arr[i] = rndInt(1, 50);
        }
        double expectAvg;
        int expectMedian;
        {
            vector<int> inner(arr.begin() + 1, arr.end());
            bruteAvgMedian(inner, expectAvg, expectMedian);
        }
        Code05_MaximizeMedian2::n = n;
        for (int i = 1; i <= n; i++) {
            Code05_MaximizeMedian2::arr[i] = arr[i];
        }
        double gotAvg = Code05_MaximizeMedian2::average();
        int gotMedian = Code05_MaximizeMedian2::median();
        checkTrue(fabs(gotAvg - expectAvg) < 1e-6,
                  "MaximizeMedian2 avg n=" + to_string(n) + " got=" + to_string(gotAvg) +
                      " expect=" + to_string(expectAvg));
        checkEq(gotMedian, expectMedian, "MaximizeMedian2 median n=" + to_string(n));
    }
    // 边界：n=2，约束只管「每一对相邻数至少选一个」，
    // 所以只选其中一个也合法，最大平均值 = 最大中位数 = 3
    {
        Code05_MaximizeMedian2::n = 2;
        Code05_MaximizeMedian2::arr[1] = 1;
        Code05_MaximizeMedian2::arr[2] = 3;
        checkTrue(fabs(Code05_MaximizeMedian2::average() - 3.0) < 1e-9, "MaximizeMedian2 avg 2 elems");
        checkEq(Code05_MaximizeMedian2::median(), 3, "MaximizeMedian2 median 2 elems");
    }
    // 大边界 n=10^5, arr[i] 全 = 1e9：平均 1e9，中位数 1e9
    {
        int bigN = 100000;
        Code05_MaximizeMedian2::n = bigN;
        for (int i = 1; i <= bigN; i++) {
            Code05_MaximizeMedian2::arr[i] = 1000000000;
        }
        checkTrue(fabs(Code05_MaximizeMedian2::average() - 1e9) < 1e-3, "MaximizeMedian2 big avg");
        checkEq(Code05_MaximizeMedian2::median(), 1000000000, "MaximizeMedian2 big median");
    }
    // 大边界：交替 1 和 1e9
    {
        int bigN = 100000;
        Code05_MaximizeMedian2::n = bigN;
        for (int i = 1; i <= bigN; i++) {
            Code05_MaximizeMedian2::arr[i] = (i & 1) ? 1000000000 : 1;
        }
        int gotMedian = Code05_MaximizeMedian2::median();
        checkEq(gotMedian, 1000000000, "MaximizeMedian2交替 median");
        double gotAvg = Code05_MaximizeMedian2::average();
        checkTrue(gotAvg > 1.0 && gotAvg <= 1e9, "MaximizeMedian2交替 avg range");
    }
}

// ------------------------------------------------------------
// 9. 珠子放进背包：枚举所有切分点组合
// ------------------------------------------------------------
static long long bruteMarbles(const vector<int>& w, int k) {
    int n = (int)w.size();
    if (k == 1) {
        return 0;
    }
    long long mx = LLONG_MIN, mn = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        if (__builtin_popcount((unsigned)mask) != k - 1) {
            continue;
        }
        long long score = 0;
        int start = 0;
        for (int i = 1; i < n; i++) {
            if (mask >> (i - 1) & 1) {
                score += (long long)w[start] + w[i - 1];
                start = i;
            }
        }
        score += (long long)w[start] + w[n - 1];
        mx = max(mx, score);
        mn = min(mn, score);
    }
    return mx - mn;
}

static void testMarbles() {
    for (int iter = 0; iter < 400; iter++) {
        int n = rndInt(1, 11);
        vector<int> w(n);
        for (int i = 0; i < n; i++) {
            w[i] = rndInt(1, 1000000);
        }
        int k = rndInt(1, n);
        long long expect = bruteMarbles(w, k);
        long long got = Code06_MarblesInBags::putMarbles(w, k);
        checkEq(got, expect, "Marbles n=" + to_string(n) + " k=" + to_string(k));
    }
    // 边界：k = n，每个背包一个珠子，最大最小分相同 -> 0
    {
        vector<int> w{5, 1, 9, 3};
        checkEq(Code06_MarblesInBags::putMarbles(w, 4), 0, "Marbles k=n");
    }
    // 边界：n = 1, k = 1
    {
        vector<int> w{7};
        checkEq(Code06_MarblesInBags::putMarbles(w, 1), 0, "Marbles n=1");
    }
    // 最大边界：n = 10^5，weights 全 10^9，k = 10^5 -> 0
    {
        int bigN = 100000;
        vector<int> w(bigN, 1000000000);
        checkEq(Code06_MarblesInBags::putMarbles(w, bigN), 0, "Marbles big k=n");
        // k=2：只切一刀，答案 = 最大相邻和 - 最小相邻和（独立算一遍）
        long long mnAdj = LLONG_MAX, mxAdj = LLONG_MIN;
        for (int i = 1; i < bigN; i++) {
            long long v = (long long)w[i - 1] + w[i];
            mnAdj = min(mnAdj, v);
            mxAdj = max(mxAdj, v);
        }
        checkEq(Code06_MarblesInBags::putMarbles(w, 2), mxAdj - mnAdj, "Marbles big k=2");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "class128 tests start\n";

    testApplesPlates();
    cout << "  [1/9] ApplesPlates done\n";

    testSplitNumber();
    cout << "  [2/9] SplitNumber done\n";

    testBestDeploy();
    cout << "  [3-4/9] BestDeploy1 & BestDeploy2 done\n";

    testAddLimitLcs();
    cout << "  [5/9] AddLimitLcs done\n";

    testEggDrop();
    cout << "  [6/9] EggDrop done\n";

    testMaximizeMedian1();
    cout << "  [7/9] MaximizeMedian1 done\n";

    testMaximizeMedian2();
    cout << "  [8/9] MaximizeMedian2 done\n";

    testMarbles();
    cout << "  [9/9] MarblesInBags done\n";

    if (failCount == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "FAILED: " << failCount << " case(s)\n";
    return 1;
}