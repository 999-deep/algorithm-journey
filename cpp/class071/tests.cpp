// ============================================================
// 第 071 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：6 个 cpp 的暴力对拍 + 独立实现交叉验证 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_MaximumProductSubarray.cpp"
#include "Code02_MaxSumDividedBy7.cpp"
#include "Code03_MagicScrollProbelm.cpp"
#include "Code04_MaximumSum3UnoverlappingSubarrays.cpp"
#include "Code05_ReverseArraySubarrayMaxSum.cpp"
#include "Code06_DeleteOneNumberLengthKMaxSum.cpp"

#include <random>

static mt19937 rng(71);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// ---------------- Code01 : 乘积最大子数组 ----------------
static int brute01(const vector<int>& a) {
    int n = (int)a.size();
    long long best = LLONG_MIN;
    for (int l = 0; l < n; l++) {
        long long p = 1;
        for (int r = l; r < n; r++) {
            p *= a[r];
            best = max(best, p);
        }
    }
    return (int)best;
}

static void test01() {
    // 小数据对拍（值域含 0、含负，能覆盖「负负得正」的翻转分支）
    for (int tc = 0; tc < 3000; tc++) {
        int n = rnd(1, 9);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-3, 3);
        int want = brute01(a);
        int got = Code01_MaximumProductSubarray::maxProduct(a);
        if (got != want) {
            cout << "Code01 FAIL n=" << n << " got=" << got << " want=" << want << "\n";
            for (int x : a) cout << x << " ";
            cout << "\n";
            exit(1);
        }
    }
    // LeetCode 官方示例
    {
        vector<int> a{2, 3, -2, 4};
        if (Code01_MaximumProductSubarray::maxProduct(a) != 6) {
            cout << "Code01 FAIL example1\n";
            exit(1);
        }
        vector<int> b{-2, 0, -1};
        if (Code01_MaximumProductSubarray::maxProduct(b) != 0) {
            cout << "Code01 FAIL example2\n";
            exit(1);
        }
        vector<int> c{2, -5, -2, -4, 3};
        if (Code01_MaximumProductSubarray::maxProduct(c) != 24) {
            cout << "Code01 FAIL example3\n";
            exit(1);
        }
        vector<int> d{-2};
        if (Code01_MaximumProductSubarray::maxProduct(d) != -2) {
            cout << "Code01 FAIL single\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000，全 1
    {
        int n = 100000;
        vector<int> a(n, 1);
        if (Code01_MaximumProductSubarray::maxProduct(a) != 1) {
            cout << "Code01 FAIL all one\n";
            exit(1);
        }
        // 1 和 -1 交替：乘积只能是 ±1，最大 1
        for (int i = 0; i < n; i++) a[i] = (i & 1) ? -1 : 1;
        if (Code01_MaximumProductSubarray::maxProduct(a) != 1) {
            cout << "Code01 FAIL alt\n";
            exit(1);
        }
        // 一个 -1 加一个 -2，其余全 1：答案是 2（两个负数配成对）
        for (int i = 0; i < n; i++) a[i] = 1;
        a[0] = -1;
        a[n / 2] = -2;
        if (Code01_MaximumProductSubarray::maxProduct(a) != 2) {
            cout << "Code01 FAIL one neg\n";
            exit(1);
        }
    }
    // 边界 2：30 个 2 被两个 -1 夹住，答案是 2^30（仍在 int 内）
    {
        vector<int> a;
        a.push_back(-1);
        for (int i = 0; i < 30; i++) a.push_back(2);
        a.push_back(-1);
        int want = 1 << 30;
        int got = Code01_MaximumProductSubarray::maxProduct(a);
        if (got != want) {
            cout << "Code01 FAIL pow2 got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 3：double 中间结果超 int（2^40 量级），验证饱和语义不崩
    {
        vector<int> a;
        a.push_back(-1);
        for (int i = 0; i < 40; i++) a.push_back(2);
        a.push_back(-1);
        int got = Code01_MaximumProductSubarray::maxProduct(a);
        if (got != INT_MAX) {
            cout << "Code01 FAIL saturate got=" << got << "\n";
            exit(1);
        }
    }
    cout << "Code01 ok\n";
}

// ---------------- Code02 : 子序列累加和必须被7整除的最大累加和 ----------------
// 独立实现：正向 push 式 DP（和原版的 pull + need 完全不同的转移写法）
static long long ref02(const vector<int>& a) {
    const long long NEG = LLONG_MIN / 4;
    vector<long long> dp(7, NEG);
    dp[0] = 0;
    for (int x : a) {
        vector<long long> nd = dp;
        for (int j = 0; j < 7; j++) {
            if (dp[j] != NEG) {
                int nj = (int)((j + (long long)x) % 7);
                nd[nj] = max(nd[nj], dp[j] + x);
            }
        }
        dp = nd;
    }
    return dp[0];
}

static void test02() {
    // 小数据：和文件里的递归暴力 maxSum1 对拍
    for (int tc = 0; tc < 2000; tc++) {
        int n = rnd(1, 12);
        int v = rnd(2, 30);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, v - 1);
        int want = Code02_MaxSumDividedBy7::maxSum1(a);
        int got = Code02_MaxSumDividedBy7::maxSum2(a);
        if (got != want) {
            cout << "Code02 FAIL vs brute n=" << n << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
        long long ref = ref02(a);
        if (ref != want) {
            cout << "Code02 REF FAIL n=" << n << " ref=" << ref << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000，值在 [0, 10000]，总和 < 1e9，和独立 DP 交叉验证
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 10000);
        int got = Code02_MaxSumDividedBy7::maxSum2(a);
        long long want = ref02(a);
        if (got != want) {
            cout << "Code02 FAIL big got=" << got << " want=" << want << "\n";
            exit(1);
        }
        if (got % 7 != 0) {
            cout << "Code02 FAIL not div7\n";
            exit(1);
        }
    }
    // 边界 2：全 7 的倍数 -> 全部选中，答案 = 总和
    {
        int n = 100000;
        vector<int> a(n, 7);
        if (Code02_MaxSumDividedBy7::maxSum2(a) != 7 * n) {
            cout << "Code02 FAIL all7\n";
            exit(1);
        }
        // 全 1：只能选 7 的倍数个，n = 100000 -> 99995
        vector<int> b(n, 1);
        if (Code02_MaxSumDividedBy7::maxSum2(b) != 99995) {
            cout << "Code02 FAIL all1\n";
            exit(1);
        }
    }
    // 边界 3：全 0 / 单个元素
    {
        vector<int> a(100000, 0);
        if (Code02_MaxSumDividedBy7::maxSum2(a) != 0) {
            cout << "Code02 FAIL zeros\n";
            exit(1);
        }
        vector<int> one{5};
        if (Code02_MaxSumDividedBy7::maxSum2(one) != 0) {
            cout << "Code02 FAIL one5\n";
            exit(1);
        }
        vector<int> one7{7};
        if (Code02_MaxSumDividedBy7::maxSum2(one7) != 7) {
            cout << "Code02 FAIL one7\n";
            exit(1);
        }
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03 : 魔法卷轴 ----------------
// 独立实现：答案 = 总和 - (最多两段互不重叠子数组的最小和)，用 Kadane 的最小版本算
static int ref03(const vector<int>& a) {
    int n = (int)a.size();
    if (n == 0) return 0;
    long long total = 0;
    for (int x : a) total += x;
    vector<long long> endHere(n), startHere(n);
    endHere[0] = a[0];
    for (int i = 1; i < n; i++) endHere[i] = min((long long)a[i], endHere[i - 1] + a[i]);
    startHere[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) startHere[i] = min((long long)a[i], startHere[i + 1] + a[i]);
    vector<long long> preMin(n), sufMin(n);
    preMin[0] = endHere[0];
    for (int i = 1; i < n; i++) preMin[i] = min(preMin[i - 1], endHere[i]);
    sufMin[n - 1] = startHere[n - 1];
    for (int i = n - 2; i >= 0; i--) sufMin[i] = min(sufMin[i + 1], startHere[i]);
    // 0 次 / 1 次卷轴
    long long removed = min(0LL, preMin[n - 1]);
    // 2 次卷轴：划一刀，左边一段、右边一段
    for (int i = 1; i < n; i++) removed = min(removed, preMin[i - 1] + sufMin[i]);
    return (int)(total - removed);
}

static void test03() {
    // 小数据：和文件里的暴力 maxSum1 对拍（暴力枚举所有卷轴区间，是真暴力）
    for (int tc = 0; tc < 1500; tc++) {
        int n = rnd(0, 12);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-10, 10);
        int want = Code03_MagicScrollProbelm::maxSum1(a);
        int got = Code03_MagicScrollProbelm::maxSum2(a);
        if (got != want) {
            cout << "Code03 FAIL n=" << n << " got=" << got << " want=" << want << "\n";
            for (int x : a) cout << x << " ";
            cout << "\n";
            exit(1);
        }
        int ref = ref03(a);
        if (ref != want) {
            cout << "Code03 REF FAIL n=" << n << " ref=" << ref << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000 随机，总和不溢出 int，和独立实现交叉验证
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000, 1000);
        int got = Code03_MagicScrollProbelm::maxSum2(a);
        int want = ref03(a);
        if (got != want) {
            cout << "Code03 FAIL big got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 2：全负 -> 一个卷轴把整段变 0，答案 0
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = -rnd(1, 1000);
        if (Code03_MagicScrollProbelm::maxSum2(a) != 0) {
            cout << "Code03 FAIL all neg\n";
            exit(1);
        }
        // 全正 -> 不用卷轴，答案 = 总和
        for (int i = 0; i < n; i++) a[i] = rnd(1, 1000);
        long long sum = 0;
        for (int x : a) sum += x;
        if (Code03_MagicScrollProbelm::maxSum2(a) != (int)sum) {
            cout << "Code03 FAIL all pos\n";
            exit(1);
        }
    }
    // 边界 3：n = 0 / n = 1
    {
        vector<int> empty;
        if (Code03_MagicScrollProbelm::maxSum2(empty) != 0) {
            cout << "Code03 FAIL empty\n";
            exit(1);
        }
        vector<int> a{-5};
        if (Code03_MagicScrollProbelm::maxSum2(a) != 0) {
            cout << "Code03 FAIL one neg\n";
            exit(1);
        }
        vector<int> b{5};
        if (Code03_MagicScrollProbelm::maxSum2(b) != 5) {
            cout << "Code03 FAIL one pos\n";
            exit(1);
        }
    }
    // 边界 4：中间一小段负数，两个卷轴分别盖住左右两端的大负数
    {
        vector<int> a{100, -1000, 100, 100, -1000, 100};
        int got = Code03_MagicScrollProbelm::maxSum2(a);
        int want = Code03_MagicScrollProbelm::maxSum1(a);
        if (got != want || got != 400) {
            cout << "Code03 FAIL hand got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "Code03 ok\n";
}

// ---------------- Code04 : 三个无重叠子数组的最大和 ----------------
static vector<int> brute04(const vector<int>& a, int k) {
    int n = (int)a.size();
    vector<int> sums(n, 0);
    for (int i = 0; i + k <= n; i++) {
        int s = 0;
        for (int j = i; j < i + k; j++) s += a[j];
        sums[i] = s;
    }
    int best = INT_MIN;
    int ba = 0, bb = 0, bc = 0;
    for (int i = 0; i + 3 * k <= n; i++) {
        for (int j = i + k; j + 2 * k <= n; j++) {
            for (int l = j + k; l + k <= n; l++) {
                int s = sums[i] + sums[j] + sums[l];
                if (s > best) {   // 严格大于：字典序靠前的三元组优先保留
                    best = s;
                    ba = i; bb = j; bc = l;
                }
            }
        }
    }
    return vector<int>{ba, bb, bc};
}

// 独立实现：只算最大和（不管下标），左中右三段拼
static int ref04sum(const vector<int>& a, int k) {
    int n = (int)a.size();
    int m = n - k + 1;                       // 长度为 k 的窗口个数
    vector<int> w(m, 0);
    for (int i = 0; i < k; i++) w[0] += a[i];
    for (int i = 1; i < m; i++) w[i] = w[i - 1] - a[i - 1] + a[i + k - 1];
    vector<int> leftMax(m), rightMax(m);
    leftMax[0] = w[0];
    for (int i = 1; i < m; i++) leftMax[i] = max(leftMax[i - 1], w[i]);
    rightMax[m - 1] = w[m - 1];
    for (int i = m - 2; i >= 0; i--) rightMax[i] = max(rightMax[i + 1], w[i]);
    int best = INT_MIN;
    for (int mid = k; mid + k < m; mid++) {
        best = max(best, leftMax[mid - k] + w[mid] + rightMax[mid + k]);
    }
    return best;
}

static void test04() {
    // 小数据对拍（值域 1..9，并混入大量等值制造字典序 tie）
    for (int tc = 0; tc < 2000; tc++) {
        int k = rnd(1, 4);
        int n = rnd(3 * k, 3 * k + 6);
        vector<int> a(n);
        int hi = (tc % 2) ? 2 : 9;
        for (int i = 0; i < n; i++) a[i] = rnd(1, hi);
        vector<int> want = brute04(a, k);
        vector<int> got = Code04_MaximumSum3UnoverlappingSubarrays::maxSumOfThreeSubarrays(a, k);
        if (got != want) {
            cout << "Code04 FAIL n=" << n << " k=" << k << " got=";
            for (int x : got) cout << x << " ";
            cout << "want=";
            for (int x : want) cout << x << " ";
            cout << "\n";
            exit(1);
        }
    }
    // 中等规模：n = 200, k = 20，用真暴力检查字典序最小
    {
        int n = 200, k = 20;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 3);
        vector<int> want = brute04(a, k);
        vector<int> got = Code04_MaximumSum3UnoverlappingSubarrays::maxSumOfThreeSubarrays(a, k);
        if (got != want) {
            cout << "Code04 FAIL mid n=200\n";
            exit(1);
        }
    }
    // 边界 1：n = 20000（题目上限 2*10^4），k = 1 / 6666，和独立实现比最大和
    {
        int n = 20000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 65535);
        int ks[2] = {1, 6666};
        for (int ki = 0; ki < 2; ki++) {
            int k = ks[ki];
            vector<int> got = Code04_MaximumSum3UnoverlappingSubarrays::maxSumOfThreeSubarrays(a, k);
            // 可行性：三段不重叠、都在界内
            if (!(got[0] + k <= got[1] && got[1] + k <= got[2] && got[2] + k <= n && got[0] >= 0)) {
                cout << "Code04 FAIL infeasible k=" << k << "\n";
                exit(1);
            }
            int sum = 0;
            for (int t = 0; t < 3; t++) {
                for (int i = got[t]; i < got[t] + k; i++) sum += a[i];
            }
            if (sum != ref04sum(a, k)) {
                cout << "Code04 FAIL big k=" << k << " sum=" << sum
                     << " want=" << ref04sum(a, k) << "\n";
                exit(1);
            }
        }
    }
    // 边界 2：全等值 -> 字典序必须是 (0, k, 2k)
    {
        int n = 30, k = 10;
        vector<int> a(n, 5);
        vector<int> got = Code04_MaximumSum3UnoverlappingSubarrays::maxSumOfThreeSubarrays(a, k);
        if (!(got[0] == 0 && got[1] == 10 && got[2] == 20)) {
            cout << "Code04 FAIL equal\n";
            exit(1);
        }
    }
    // 边界 3：只有最后三段有值 -> 必须选最后三段
    {
        int n = 30, k = 3;
        vector<int> a(n, 0);
        for (int i = 21; i < 30; i++) a[i] = 100;
        vector<int> got = Code04_MaximumSum3UnoverlappingSubarrays::maxSumOfThreeSubarrays(a, k);
        if (!(got[0] == 21 && got[1] == 24 && got[2] == 27)) {
            cout << "Code04 FAIL tail\n";
            exit(1);
        }
    }
    cout << "Code04 ok\n";
}

// ---------------- Code05 : 翻转 1 次后子数组最大累加和 ----------------
// 独立实现：Kadane 前缀 / 后缀拼
static long long ref05(const vector<int>& a) {
    int n = (int)a.size();
    vector<long long> pre(n), suf(n);
    pre[0] = a[0];
    for (int i = 1; i < n; i++) pre[i] = max((long long)a[i], pre[i - 1] + a[i]);
    suf[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) suf[i] = max((long long)a[i], suf[i + 1] + a[i]);
    long long best = LLONG_MIN;
    vector<long long> preBest(n), sufBest(n);
    preBest[0] = pre[0];
    for (int i = 1; i < n; i++) preBest[i] = max(preBest[i - 1], pre[i]);
    sufBest[n - 1] = suf[n - 1];
    for (int i = n - 2; i >= 0; i--) sufBest[i] = max(sufBest[i + 1], suf[i]);
    best = preBest[n - 1];
    for (int i = 1; i < n; i++) best = max(best, preBest[i - 1] + sufBest[i]);
    return best;
}

static void test05() {
    // 小数据：和文件里的真翻转暴力 maxSumReverse1 对拍
    for (int tc = 0; tc < 1200; tc++) {
        int n = rnd(1, 10);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-10, 10);
        int want = Code05_ReverseArraySubarrayMaxSum::maxSumReverse1(a);
        int got = Code05_ReverseArraySubarrayMaxSum::maxSumReverse2(a);
        if (got != want) {
            cout << "Code05 FAIL n=" << n << " got=" << got << " want=" << want << "\n";
            for (int x : a) cout << x << " ";
            cout << "\n";
            exit(1);
        }
        long long ref = ref05(a);
        if (ref != want) {
            cout << "Code05 REF FAIL n=" << n << " ref=" << ref << " want=" << want << "\n";
            exit(1);
        }
    }
    // 中等规模：n = 250 真翻转暴力（O(n^3)），核对正式方法
    for (int tc = 0; tc < 5; tc++) {
        int n = 250;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-100, 100);
        int want = Code05_ReverseArraySubarrayMaxSum::maxSumReverse1(a);
        int got = Code05_ReverseArraySubarrayMaxSum::maxSumReverse2(a);
        if (got != want) {
            cout << "Code05 FAIL mid n=250 got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 1：全正 -> 翻转不改变总和，答案 = 总和
    {
        int n = 100000;
        vector<int> a(n);
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 5000);
            sum += a[i];
        }
        if (Code05_ReverseArraySubarrayMaxSum::maxSumReverse2(a) != (int)sum) {
            cout << "Code05 FAIL all pos\n";
            exit(1);
        }
    }
    // 边界 2：全负 -> 答案 = 最大元素
    {
        int n = 100000;
        vector<int> a(n);
        int mx = INT_MIN;
        for (int i = 0; i < n; i++) {
            a[i] = -rnd(1, 5000);
            mx = max(mx, a[i]);
        }
        if (Code05_ReverseArraySubarrayMaxSum::maxSumReverse2(a) != mx) {
            cout << "Code05 FAIL all neg\n";
            exit(1);
        }
    }
    // 边界 3：n = 1；以及「翻转中间一段能把两段正数接起来」的构造
    {
        vector<int> one{-7};
        if (Code05_ReverseArraySubarrayMaxSum::maxSumReverse2(one) != -7) {
            cout << "Code05 FAIL n=1\n";
            exit(1);
        }
        // 1..5 正、中间一段负数反向变大？这里只验证和 ref05 一致
        vector<int> a;
        for (int i = 1; i <= 50; i++) a.push_back(i);
        for (int i = 0; i < 50; i++) a.push_back(-1);
        for (int i = 1; i <= 50; i++) a.push_back(i);
        long long want = ref05(a);
        if (Code05_ReverseArraySubarrayMaxSum::maxSumReverse2(a) != (int)want) {
            cout << "Code05 FAIL construct\n";
            exit(1);
        }
    }
    cout << "Code05 ok\n";
}

// ---------------- Code06 : 删掉 1 个数字后长度为 k 的子数组最大累加和 ----------------
// 独立实现：枚举每个长度 k+1 的窗口，减去窗口最小值（multiset 维护）
static int ref06(const vector<int>& a, int k) {
    int n = (int)a.size();
    if (n <= k) return 0;
    multiset<int> s;
    long long sum = 0;
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        s.insert(a[i]);
        sum += a[i];
        if (i >= k) {
            // 窗口 [i-k, i]，长度 k+1
            best = max(best, (int)(sum - *s.begin()));
            sum -= a[i - k];
            s.erase(s.find(a[i - k]));
        }
    }
    return best;
}

static void test06() {
    // 小数据：和文件里的暴力 maxSum1 对拍
    for (int tc = 0; tc < 1200; tc++) {
        int n = rnd(1, 40);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000, 1000);
        int k = rnd(1, n + 2);
        int want = Code06_DeleteOneNumberLengthKMaxSum::maxSum1(a, k);
        int got = Code06_DeleteOneNumberLengthKMaxSum::maxSum2(a, k);
        if (got != want) {
            cout << "Code06 FAIL n=" << n << " k=" << k
                 << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
        int ref = ref06(a, k);
        if (ref != want) {
            cout << "Code06 REF FAIL n=" << n << " k=" << k
                 << " ref=" << ref << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000, k = 50000，和 multiset 独立实现交叉验证
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000, 1000);
        int ks[3] = {1, 50000, 99999};
        for (int ki = 0; ki < 3; ki++) {
            int k = ks[ki];
            int got = Code06_DeleteOneNumberLengthKMaxSum::maxSum2(a, k);
            int want = ref06(a, k);
            if (got != want) {
                cout << "Code06 FAIL big k=" << k << " got=" << got
                     << " want=" << want << "\n";
                exit(1);
            }
        }
    }
    // 边界 2：n == k -> 删完不够 k 个，返回 0
    {
        int n = 100000;
        vector<int> a(n, 3);
        if (Code06_DeleteOneNumberLengthKMaxSum::maxSum2(a, n) != 0) {
            cout << "Code06 FAIL n==k\n";
            exit(1);
        }
        if (Code06_DeleteOneNumberLengthKMaxSum::maxSum2(a, n + 5) != 0) {
            cout << "Code06 FAIL n<k\n";
            exit(1);
        }
    }
    // 边界 3：n == k+1 -> 全部减去最小值
    {
        vector<int> a{5, -3, 8, 2};
        int got = Code06_DeleteOneNumberLengthKMaxSum::maxSum2(a, 3);
        if (got != 5 + 8 + 2) {
            cout << "Code06 FAIL k+1 got=" << got << "\n";
            exit(1);
        }
        // 全负：删掉最负的那个，剩下 k 个
        vector<int> b{-5, -9, -1, -4};
        got = Code06_DeleteOneNumberLengthKMaxSum::maxSum2(b, 3);
        if (got != -5 - 1 - 4) {
            cout << "Code06 FAIL neg got=" << got << "\n";
            exit(1);
        }
    }
    // 边界 4：k = 1 -> 答案 = 最大元素（删掉谁都不影响，取最大那个即可）
    {
        int n = 100000;
        vector<int> a(n);
        int mx = INT_MIN;
        for (int i = 0; i < n; i++) {
            a[i] = rnd(-1000, 1000);
            mx = max(mx, a[i]);
        }
        if (Code06_DeleteOneNumberLengthKMaxSum::maxSum2(a, 1) != mx) {
            cout << "Code06 FAIL k=1\n";
            exit(1);
        }
    }
    cout << "Code06 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    cout << "all pass\n";
    return 0;
}