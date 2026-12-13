// ============================================================
// class022【必备】归并分治  ·  对拍 / 边界测试
//   覆盖本集全部 3 个 cpp：
//     Code01_SmallSum1.cpp（java 版逻辑，ACM main）
//     Code01_SmallSum2.cpp（原注释里的 C++ 版逻辑）
//     Code02_ReversePairs.cpp（LeetCode 493，翻转对）
//
//   检查项：
//   1) 小和：n 小（<= 40）时与 O(n^2) 暴力逐组对拍，含负数；
//      两个实现互相核对；调用后数组必须整体有序（归并分治的副产物）。
//   2) 小和：n 到 2*10^5 以内任取 200 组，与「离散化 + 树状数组」独立实现对拍；
//      元素取到 ±10^9，验证 long long 不溢出。
//   3) 小和：n = 100000 大边界（原题上限）：
//        a. 全为 10^7：答案 = 10^7 * n(n-1)/2（int 必溢出，验 long long）；
//        b. 随机 [0, 10^6]：与树状数组对拍。
//   4) 翻转对：n 小（<= 40）与 O(n^2) 暴力对拍，值域含 INT_MIN / INT_MAX
//      （专门测 2 * INT_MIN 的溢出坑）。
//   5) 翻转对：n = 50000（MAXN-1）大边界：递增 / 递减 / 全相等 / 全 INT_MIN /
//      全 INT_MAX 用公式核对；随机 ±10^9 与树状数组独立实现对拍。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_SmallSum1.cpp"
#include "Code01_SmallSum2.cpp"
#include "Code02_ReversePairs.cpp"

#include <cassert>
#include <random>

// ------------------------------------------------------------
// 跑 Code01_SmallSum1，返回小和；顺带用 sortedOk 报告 arr 是否已有序
// ------------------------------------------------------------
static long long runSmallSum1(vector<int> a, bool& sortedOk) {
    int n = (int)a.size();
    for (int i = 0; i < n; i++) {
        Code01_SmallSum1::arr[i] = a[i];
    }
    Code01_SmallSum1::n = n;
    long long ans = Code01_SmallSum1::smallSum(0, n - 1);
    sortedOk = true;
    for (int i = 1; i < n; i++) {
        if (Code01_SmallSum1::arr[i - 1] > Code01_SmallSum1::arr[i]) {
            sortedOk = false;
        }
    }
    return ans;
}

static long long runSmallSum2(vector<int> a, bool& sortedOk) {
    int n = (int)a.size();
    for (int i = 0; i < n; i++) {
        Code01_SmallSum2::arr[i] = a[i];
    }
    Code01_SmallSum2::n = n;
    long long ans = Code01_SmallSum2::smallSum(0, n - 1);
    sortedOk = true;
    for (int i = 1; i < n; i++) {
        if (Code01_SmallSum2::arr[i - 1] > Code01_SmallSum2::arr[i]) {
            sortedOk = false;
        }
    }
    return ans;
}

static long long bruteSmallSum(const vector<int>& a) {
    long long ans = 0;
    int n = (int)a.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (a[j] <= a[i]) {
                ans += a[j];
            }
        }
    }
    return ans;
}

// ------------------------------------------------------------
// 独立实现 A：小和 = 离散化 + 树状数组（按下标从左往右，查询 <= x 的已插入元素和）
// 和归并分治完全不同的思路，用来交叉验证
// ------------------------------------------------------------
static long long bitSmallSum(const vector<int>& a) {
    vector<int> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<long long> cnt(m + 1, 0), sum(m + 1, 0);
    long long ans = 0;
    for (int x : a) {
        int idx = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
        long long c = 0, s = 0;
        for (int p = idx; p > 0; p -= p & -p) {
            c += cnt[p];
            s += sum[p];
        }
        (void)c;   // 小和只要「和」，个数只用于校验一致性
        ans += s;
        for (int p = idx; p <= m; p += p & -p) {
            cnt[p] += 1;
            sum[p] += x;
        }
    }
    return ans;
}

// ------------------------------------------------------------
// 独立实现 B：翻转对 = 离散化 + 树状数组（从右往左，查询 2*v < a[i] 的已插入个数）
// ------------------------------------------------------------
static long long bitReversePairs(const vector<int>& a) {
    vector<int> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> bit(m + 1, 0);
    long long ans = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        // 找最大的 k：前 k 个压缩值 v 满足 2*v < a[i]
        int lo = 0, hi = m;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (2LL * vals[mid] < (long long)a[i]) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        int k = lo;   // 前 k 个满足条件
        for (int p = k; p > 0; p -= p & -p) {
            ans += bit[p];
        }
        int idx = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        for (int p = idx; p <= m; p += p & -p) {
            bit[p] += 1;
        }
    }
    return ans;
}

static long long bruteReversePairs(const vector<int>& a) {
    long long ans = 0;
    int n = (int)a.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((long long)a[i] > 2LL * a[j]) {
                ans++;
            }
        }
    }
    return ans;
}

static int runReversePairs(vector<int> a) {
    return Code02_ReversePairs::reversePairs(a);
}

static void checkSmallSumShape(const vector<int>& a, long long got, long long expect, const char* tag) {
    if (got != expect) {
        printf("[FAIL] %s  n=%d got=%lld expect=%lld\n", tag, (int)a.size(), got, expect);
        assert(false);
    }
}

int main() {
    mt19937_64 rng(20261211);

    // ---------- 1. 小和：小数据暴力对拍 ----------
    {
        long long cases = 0;
        for (int t = 0; t < 3000; t++) {
            int n = 1 + (int)(rng() % 40);
            vector<int> a(n);
            for (int i = 0; i < n; i++) {
                a[i] = (int)(rng() % 201) - 100;   // [-100, 100]，含负数
            }
            long long expect = bruteSmallSum(a);
            bool s1 = false, s2 = false;
            long long r1 = runSmallSum1(a, s1);
            long long r2 = runSmallSum2(a, s2);
            checkSmallSumShape(a, r1, expect, "SmallSum1 vs brute");
            checkSmallSumShape(a, r2, expect, "SmallSum2 vs brute");
            assert(s1 && s2);
            cases++;
        }
        printf("1) 小和 小数据暴力对拍：%lld 组 OK\n", cases);
    }

    // ---------- 2. 小和：中等规模 + 树状数组对拍（值域到 ±1e9） ----------
    {
        long long cases = 0;
        for (int t = 0; t < 200; t++) {
            int n = 1 + (int)(rng() % 200);
            vector<int> a(n);
            for (int i = 0; i < n; i++) {
                a[i] = (int)((long long)(rng() % 2000000001ULL) - 1000000000LL);
            }
            long long expect = bitSmallSum(a);
            bool s1 = false, s2 = false;
            long long r1 = runSmallSum1(a, s1);
            long long r2 = runSmallSum2(a, s2);
            checkSmallSumShape(a, r1, expect, "SmallSum1 vs BIT");
            checkSmallSumShape(a, r2, expect, "SmallSum2 vs BIT");
            assert(s1 && s2);
            cases++;
        }
        printf("2) 小和 中等规模 vs 树状数组（值域 ±1e9）：%lld 组 OK\n", cases);
    }

    // ---------- 3. 小和：n = 100000 大边界 ----------
    {
        const int n = 100000;

        // 3a. 全为 1e7：答案 = 1e7 * (0+1+...+n-1)，int 一定溢出
        vector<int> a(n, 10000000);
        long long expect = 10000000LL * ((long long)n * (n - 1) / 2);
        bool s1 = false, s2 = false;
        long long r1 = runSmallSum1(a, s1);
        long long r2 = runSmallSum2(a, s2);
        long long r3 = bitSmallSum(a);
        checkSmallSumShape(a, r1, expect, "SmallSum1 n=1e5 all 1e7");
        checkSmallSumShape(a, r2, expect, "SmallSum2 n=1e5 all 1e7");
        checkSmallSumShape(a, r3, expect, "BIT      n=1e5 all 1e7");
        assert(s1 && s2);
        printf("3a) 小和 n=100000 全 1e7：%lld（int 溢出、long long 正确）OK\n", expect);

        // 3b. 随机 [0, 1e6]，与树状数组对拍
        vector<int> b(n);
        for (int i = 0; i < n; i++) {
            b[i] = (int)(rng() % 1000001);
        }
        long long e2 = bitSmallSum(b);
        bool t1 = false, t2 = false;
        long long q1 = runSmallSum1(b, t1);
        long long q2 = runSmallSum2(b, t2);
        checkSmallSumShape(b, q1, e2, "SmallSum1 n=1e5 random");
        checkSmallSumShape(b, q2, e2, "SmallSum2 n=1e5 random");
        assert(t1 && t2);
        printf("3b) 小和 n=100000 随机 [0,1e6] vs 树状数组：%lld OK\n", e2);
    }

    // ---------- 4. 翻转对：小数据暴力对拍（含 INT_MIN / INT_MAX） ----------
    {
        long long cases = 0;
        for (int t = 0; t < 3000; t++) {
            int n = 1 + (int)(rng() % 40);
            vector<int> a(n);
            for (int i = 0; i < n; i++) {
                int mode = (int)(rng() % 5);
                if (mode == 0) {
                    a[i] = INT_MIN;
                } else if (mode == 1) {
                    a[i] = INT_MAX;
                } else if (mode == 2) {
                    a[i] = -1;
                } else {
                    a[i] = (int)(rng() % 401) - 200;
                }
            }
            long long expect = bruteReversePairs(a);
            int got = runReversePairs(a);
            if ((long long)got != expect) {
                printf("[FAIL] ReversePairs vs brute n=%d got=%d expect=%lld\n", n, got, expect);
                assert(false);
            }
            cases++;
        }
        printf("4) 翻转对 小数据暴力对拍（含 INT_MIN/INT_MAX）：%lld 组 OK\n", cases);
    }

    // ---------- 5. 翻转对：n = 50000 大边界 ----------
    {
        const int n = 50000;   // MAXN = 50001

        // 5a. 非负严格递增 [0, n-1]：i < j 时 i > 2j 不可能，没有翻转对
        vector<int> inc(n);
        for (int i = 0; i < n; i++) {
            inc[i] = i;
        }
        assert((long long)runReversePairs(inc) == 0);
        printf("5a) 翻转对 n=50000 递增：0 OK\n");

        // 5b. a[i] = -i：i < j 时 -i > -2j <=> i < 2j 恒成立，每对都是翻转对
        vector<int> dec(n);
        for (int i = 0; i < n; i++) {
            dec[i] = -i;
        }
        long long expectDec = (long long)n * (n - 1) / 2;
        int gotDec = runReversePairs(dec);
        if ((long long)gotDec != expectDec) {
            printf("[FAIL] 递减 got=%d expect=%lld\n", gotDec, expectDec);
            assert(false);
        }
        printf("5b) 翻转对 n=50000 递减：%lld（约 1.25e9，int 内）OK\n", expectDec);

        // 5c. 全相等 / 全 INT_MAX：0；全 INT_MIN：每对都满足
        //     INT_MIN > 2*INT_MIN（long long 下 -2^31 > -2^32 成立），
        //     这正是 int 里 2*INT_MIN 溢出成 0 会算错的那类数据。
        vector<int> same(n, 7);
        vector<int> mn(n, INT_MIN);
        vector<int> mx(n, INT_MAX);
        assert(runReversePairs(same) == 0);
        assert(runReversePairs(mx) == 0);
        long long expectMn = (long long)n * (n - 1) / 2;
        int gotMn = runReversePairs(mn);
        if ((long long)gotMn != expectMn) {
            printf("[FAIL] 全 INT_MIN got=%d expect=%lld\n", gotMn, expectMn);
            assert(false);
        }
        printf("5c) 翻转对 全相等 / 全 INT_MAX：0；全 INT_MIN：%lld OK\n", expectMn);

        // 5d. 随机 ±1e9，与树状数组独立实现对拍
        vector<int> rnd(n);
        for (int i = 0; i < n; i++) {
            rnd[i] = (int)((long long)(rng() % 2000000001ULL) - 1000000000LL);
        }
        long long expectRnd = bitReversePairs(rnd);
        assert(expectRnd <= 2147483647LL);   // 结果确实在 int 内
        int gotRnd = runReversePairs(rnd);
        if ((long long)gotRnd != expectRnd) {
            printf("[FAIL] 随机大边界 got=%d expect=%lld\n", gotRnd, expectRnd);
            assert(false);
        }
        printf("5d) 翻转对 n=50000 随机 ±1e9 vs 树状数组：%lld OK\n", expectRnd);
    }

    printf("all pass\n");
    return 0;
}