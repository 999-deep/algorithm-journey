// ============================================================
// 第 083 集【必备】动态规划中用观察优化枚举的技巧-下  ·  tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp && .\tests.exe
// 内容：暴力对拍（小数据）+ 独立实现交叉验证 + 题目最大数据边界
// ============================================================
#define NO_MAIN
#include "Code01_MaximumProfitInJobScheduling.cpp"
#include "Code02_KInversePairsArray.cpp"
#include "Code03_FreedomTrail.cpp"
#include "Code04_LongestSubarraySumNoMoreK.cpp"

static long long g_checks = 0;

static void check(bool cond, const string& what) {
    g_checks++;
    if (!cond) {
        printf("FAIL: %s\n", what.c_str());
        exit(1);
    }
}

// ---------------- 随机数（xorshift64） ----------------
static uint64_t g_seed = 88172645463325252ULL;

static uint64_t nextRand() {
    g_seed ^= g_seed << 13;
    g_seed ^= g_seed >> 7;
    g_seed ^= g_seed << 17;
    return g_seed;
}

static int rndInt(int lo, int hi) {
    return lo + (int) (nextRand() % (uint64_t) (hi - lo + 1));
}

static string toString(long long v) {
    char b[64];
    snprintf(b, sizeof(b), "%lld", v);
    return string(b);
}

// ============================================================
// 题目1 规划兼职工作
// ============================================================
// 暴力：n 很小，枚举所有子集，按开始时间排序后检查是否互不重叠
static int bruteJobSched(const vector<int>& st, const vector<int>& en, const vector<int>& pr) {
    int n = (int) st.size();
    vector<int> idx(n);
    for (int i = 0; i < n; i++) {
        idx[i] = i;
    }
    sort(idx.begin(), idx.end(), [&](int a, int b) { return st[a] < st[b]; });
    int best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int lastEnd = -1;
        long long val = 0;
        bool ok = true;
        for (int k = 0; k < n; k++) {
            if ((mask >> k) & 1) {
                int i = idx[k];
                if (st[i] < lastEnd) {
                    ok = false;
                    break;
                }
                lastEnd = en[i];
                val += pr[i];
            }
        }
        if (ok) {
            best = max(best, (int) val);
        }
    }
    return best;
}

// 独立实现：结束时间排序 + 前缀最大值 + upper_bound（和原版「dp + 手写二分」写法不同）
static int refJobSched(const vector<int>& st, const vector<int>& en, const vector<int>& pr) {
    int n = (int) st.size();
    vector<int> idx(n);
    for (int i = 0; i < n; i++) {
        idx[i] = i;
    }
    sort(idx.begin(), idx.end(), [&](int a, int b) { return en[a] < en[b]; });
    vector<int> ends(n), best(n, 0);
    for (int i = 0; i < n; i++) {
        ends[i] = en[idx[i]];
    }
    for (int i = 0; i < n; i++) {
        int job = idx[i];
        int v = pr[job];
        int pos = (int) (upper_bound(ends.begin(), ends.begin() + i, st[job]) - ends.begin()) - 1;
        if (pos >= 0) {
            v += best[pos];
        }
        best[i] = max(v, i > 0 ? best[i - 1] : 0);
    }
    return best[n - 1];
}

static void testCode01() {
    // 官方三个示例
    {
        vector<int> st = {1, 2, 3, 3}, en = {3, 4, 6, 6}, pr = {50, 10, 40, 70};
        check(Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr) == 120, "job 官方示例1 = 120");
    }
    {
        vector<int> st = {1, 2, 3, 4, 6}, en = {3, 5, 10, 6, 9}, pr = {20, 20, 100, 70, 60};
        check(Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr) == 150, "job 官方示例2 = 150");
    }
    {
        vector<int> st = {1, 1, 1}, en = {2, 3, 4}, pr = {5, 6, 4};
        check(Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr) == 6, "job 官方示例3 = 6");
    }
    // 首尾相接：end == 下一份的 start 允许同时做
    {
        vector<int> st = {0, 2, 4}, en = {2, 4, 6}, pr = {1, 1, 1};
        check(Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr) == 3, "job 首尾相接可全做");
    }
    // 小数据三方对拍：官方实现 vs 子集暴力 vs 独立实现
    for (int t = 0; t < 3000; t++) {
        int n = rndInt(1, 10);
        vector<int> st(n), en(n), pr(n);
        for (int i = 0; i < n; i++) {
            st[i] = rndInt(0, 15);
            en[i] = st[i] + rndInt(1, 5);
            pr[i] = rndInt(1, 30);
        }
        int a = Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr);
        int b = bruteJobSched(st, en, pr);
        int c = refJobSched(st, en, pr);
        check(a == b && b == c, "job 随机对拍 t=" + toString(t) + " got=" + toString(a) + " brute=" + toString(b)
                                         + " ref=" + toString(c));
    }
    // 最大数据：n = 50000 首尾相接，全部能做
    {
        int n = 50000;
        vector<int> st(n), en(n), pr(n);
        for (int i = 0; i < n; i++) {
            st[i] = i * 2;
            en[i] = i * 2 + 1;
            pr[i] = 1;
        }
        check(Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr) == n, "job n=50000 全不重叠 = 50000");
    }
    // 最大数据：n = 50000 全部重叠，只能选一份
    {
        int n = 50000;
        vector<int> st(n), en(n), pr(n);
        int mx = 0;
        for (int i = 0; i < n; i++) {
            st[i] = 0;
            en[i] = 1000000000;   // 时间上界
            pr[i] = rndInt(1, 10000);
            mx = max(mx, pr[i]);
        }
        check(Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr) == mx, "job n=50000 全重叠 = 最大单份报酬");
    }
    // 最大数据随机：与独立实现交叉验证，且答案不超过 50000*10000
    for (int t = 0; t < 5; t++) {
        int n = 50000;
        vector<int> st(n), en(n), pr(n);
        for (int i = 0; i < n; i++) {
            st[i] = rndInt(0, 999999999);
            en[i] = st[i] + rndInt(1, 1000000000 - st[i] > 0 ? 1000000000 - st[i] : 1);
            pr[i] = rndInt(1, 10000);
        }
        int a = Code01_MaximumProfitInJobScheduling::jobScheduling(st, en, pr);
        int c = refJobSched(st, en, pr);
        check(a == c, "job n=50000 随机交叉 t=" + toString(t) + " got=" + toString(a) + " ref=" + toString(c));
        check(a >= 0 && (long long) a <= 50000LL * 10000, "job n=50000 答案范围");
    }
    printf("Code01_MaximumProfitInJobScheduling ... done, checks = %lld\n", g_checks);
}

// ============================================================
// 题目2 K个逆序对数组
// ============================================================
// 独立实现：滚动数组 + 上一行前缀和（rolling sum 换成前缀和数组，写法完全不同）
static int refKInverse(int n, int k) {
    const int mod = 1000000007;
    vector<int> prev(k + 1, 0), cur(k + 1, 0);
    vector<long long> pre(k + 2, 0);
    prev[0] = 1;
    for (int i = 1; i <= n; i++) {
        fill(cur.begin(), cur.end(), 0);
        cur[0] = 1;
        pre[0] = 0;
        for (int j = 0; j <= k; j++) {
            pre[j + 1] = (pre[j] + prev[j]) % mod;
        }
        for (int j = 1; j <= k; j++) {
            int lo = max(0, j - i + 1);
            cur[j] = (int) ((pre[j + 1] - pre[lo] + mod) % mod);
        }
        prev = cur;
    }
    return prev[k];
}

static void testCode02() {
    // 全排列暴力：n = 1..7，统计每种逆序对数出现的排列个数
    for (int n = 1; n <= 7; n++) {
        int mx = n * (n - 1) / 2;
        vector<long long> cnt(mx + 1, 0);
        vector<int> perm(n);
        for (int i = 0; i < n; i++) {
            perm[i] = i + 1;
        }
        do {
            int inv = 0;
            for (int i = 0; i < n; i++) {
                for (int j = i + 1; j < n; j++) {
                    if (perm[i] > perm[j]) {
                        inv++;
                    }
                }
            }
            cnt[inv]++;
        } while (next_permutation(perm.begin(), perm.end()));
        for (int k = 0; k <= mx; k++) {
            int a = Code02_KInversePairsArray::kInversePairs1(n, k);
            int b = Code02_KInversePairsArray::kInversePairs2(n, k);
            check(a == cnt[k], "kInv 暴力 n=" + toString(n) + " k=" + toString(k) + " v1=" + toString(a)
                                     + " want=" + toString((long long) cnt[k]));
            check(b == cnt[k], "kInv 暴力 n=" + toString(n) + " k=" + toString(k) + " v2=" + toString(b)
                                     + " want=" + toString((long long) cnt[k]));
        }
        // k 超过最大逆序对数必须是 0
        check(Code02_KInversePairsArray::kInversePairs1(n, mx + 1) == 0, "kInv 超界 v1 n=" + toString(n));
        check(Code02_KInversePairsArray::kInversePairs2(n, mx + 1) == 0, "kInv 超界 v2 n=" + toString(n));
    }
    // 两版本 + 独立实现在中等规模三方对齐
    for (int n = 1; n <= 40; n++) {
        for (int k = 0; k <= 45; k++) {
            int a = Code02_KInversePairsArray::kInversePairs1(n, k);
            int b = Code02_KInversePairsArray::kInversePairs2(n, k);
            int c = refKInverse(n, k);
            check(a == b && b == c, "kInv 三方 n=" + toString(n) + " k=" + toString(k));
        }
    }
    // 数学不变量：n = 12 时所有 k 的答案之和 = 12!（mod 内不溢出）
    {
        int n = 12;
        int mx = n * (n - 1) / 2;
        long long sum = 0;
        for (int k = 0; k <= mx; k++) {
            sum += Code02_KInversePairsArray::kInversePairs2(n, k);
        }
        long long fact = 1;
        for (int i = 2; i <= n; i++) {
            fact *= i;
        }
        check(sum == fact, "kInv 总和 = 12! , got=" + toString(sum) + " want=" + toString(fact));
        // 对称性：k 与 最大逆序对数-k 的答案相同
        for (int k = 0; k <= mx; k++) {
            check(Code02_KInversePairsArray::kInversePairs2(n, k) == Code02_KInversePairsArray::kInversePairs2(n, mx - k),
                  "kInv 对称 n=12 k=" + toString(k));
        }
    }
    // 中等规模两版本互拍 n = 600, k = 600（v1 是 O(n*k*min(i,k))，跑到这个规模够说明问题）
    {
        int a = Code02_KInversePairsArray::kInversePairs1(600, 600);
        int b = Code02_KInversePairsArray::kInversePairs2(600, 600);
        check(a == b, "kInv n=600 k=600 v1=v2, got=" + toString(a) + "/" + toString(b));
    }
    // 最大边界 n = 1000, k = 1000：最优解 vs 独立实现
    {
        int a = Code02_KInversePairsArray::kInversePairs2(1000, 1000);
        int b = refKInverse(1000, 1000);
        check(a == b, "kInv n=1000 k=1000 最优解 vs 独立实现, got=" + toString(a) + "/" + toString(b));
    }
    // 小 k 的解析值：恰好 1 个逆序对的排列数 = n-1
    for (int n = 2; n <= 1000; n++) {
        check(Code02_KInversePairsArray::kInversePairs2(n, 1) == n - 1, "kInv k=1 应为 n-1, n=" + toString(n));
    }
    printf("Code02_KInversePairsArray .......... done, checks = %lld\n", g_checks);
}

// ============================================================
// 题目3 自由之路
// ============================================================
// 暴力：枚举 key[j] 在轮盘上的所有位置（不只用最近的两种），记忆化
static int bruteTrail(const string& r, const string& k) {
    int n = (int) r.size(), m = (int) k.size();
    vector<vector<int>> memo(n, vector<int>(m, -1));
    function<int(int, int)> f = [&](int i, int j) -> int {
        if (j == m) {
            return 0;
        }
        if (memo[i][j] != -1) {
            return memo[i][j];
        }
        int best = INT_MAX;
        for (int p = 0; p < n; p++) {
            if (r[p] == k[j]) {
                int d = abs(p - i);
                d = min(d, n - d);
                best = min(best, d + 1 + f(p, j + 1));
            }
        }
        return memo[i][j] = best;
    };
    return f(0, 0);
}

static void testCode03() {
    // 官方示例
    check(Code03_FreedomTrail::findRotateSteps("godding", "gd") == 4, "trail godding/gd = 4");
    check(Code03_FreedomTrail::findRotateSteps("godding", "godding") == 13, "trail godding/godding = 13");
    check(Code03_FreedomTrail::findRotateSteps("a", "a") == 1, "trail a/a = 1");
    check(Code03_FreedomTrail::findRotateSteps("abc", "abc") == 5, "trail abc/abc = 5");
    // 随机对拍：只枚举「顺时针最近 + 逆时针最近」 vs 枚举该字符的全部位置
    for (int t = 0; t < 1500; t++) {
        int alpha = rndInt(1, 4);
        int n = rndInt(1, 12);
        string r;
        for (int i = 0; i < n; i++) {
            r += (char) ('a' + rndInt(0, alpha - 1));
        }
        int m = rndInt(1, 6);
        string k;
        for (int i = 0; i < m; i++) {
            k += r[rndInt(0, n - 1)];   // 保证 key 的字符一定在 ring 上
        }
        int a = Code03_FreedomTrail::findRotateSteps(r, k);
        int b = bruteTrail(r, k);
        check(a == b, "trail 对拍 t=" + toString(t) + " ring=" + r + " key=" + k + " got=" + toString(a)
                              + " brute=" + toString(b));
    }
    // 最大边界：n = m = 100，字母表只有 4 个字符（每个字符重复 25 次，二分/环形距离都要走到）
    {
        string r, k;
        for (int i = 0; i < 100; i++) {
            r += (char) ('a' + rndInt(0, 3));
        }
        for (int i = 0; i < 100; i++) {
            k += r[rndInt(0, 99)];
        }
        int a = Code03_FreedomTrail::findRotateSteps(r, k);
        int b = bruteTrail(r, k);
        check(a == b, "trail n=m=100 大边界, got=" + toString(a) + " brute=" + toString(b));
    }
    // 最大边界：只有一个字符，key 全是它
    {
        string r(100, 'a'), k(100, 'a');
        check(Code03_FreedomTrail::findRotateSteps(r, k) == 100, "trail 全 a，100 个按键各 1 步");
    }
    printf("Code03_FreedomTrail ............... done, checks = %lld\n", g_checks);
}

// ============================================================
// 题目4 累加和不大于k的最长子数组
// ============================================================
// 暴力：枚举所有子数组
static int bruteSubarray(int n, int k) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) {
            s += Code04_LongestSubarraySumNoMoreK::nums[j];
            if (s <= k) {
                best = max(best, j - i + 1);
            }
        }
    }
    return best;
}

// 把数据塞进原版静态数组，然后两版都跑（顺带保证 compute1 == compute2）
static int runCode04(const vector<int>& a, int k) {
    Code04_LongestSubarraySumNoMoreK::n = (int) a.size();
    Code04_LongestSubarraySumNoMoreK::k = k;
    for (int i = 0; i < (int) a.size(); i++) {
        Code04_LongestSubarraySumNoMoreK::nums[i] = a[i];
    }
    int r1 = Code04_LongestSubarraySumNoMoreK::compute1();
    int r2 = Code04_LongestSubarraySumNoMoreK::compute2();
    check(r1 == r2, "sub sum compute1 != compute2 , " + toString(r1) + "/" + toString(r2));
    return r2;
}

static void testCode04() {
    // 构造用例
    {
        vector<int> a = {4, -3, -2, 1, 5};
        check(runCode04(a, 2) == 4, "sub {4,-3,-2,1,5} k=2 应为 4（前四个数累加和 0）");
        check(runCode04(a, -10) == 0, "sub k 太小应为 0");
    }
    // 随机对拍：n <= 40，含负数、0、正数
    for (int t = 0; t < 3000; t++) {
        int n = rndInt(1, 40);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rndInt(-10, 10);
        }
        int k = rndInt(-25, 25);
        int got = runCode04(a, k);
        int want = bruteSubarray(n, k);
        check(got == want, "sub 对拍 t=" + toString(t) + " n=" + toString(n) + " k=" + toString(k)
                                   + " got=" + toString(got) + " want=" + toString(want));
    }
    // 全负数：整段和最小，k = 0 时整段都合法
    {
        int n = 100000;
        vector<int> a(n, -1);
        check(runCode04(a, 0) == n, "sub 全 -1, k=0 应为 n");
        check(runCode04(a, -100000) == n, "sub 全 -1, k=-100000 应为 n");
        check(runCode04(a, -100001) == 0, "sub 全 -1, k=-100001 应为 0");
    }
    // 全正数：k 决定长度
    {
        int n = 100000;
        vector<int> a(n, 1);
        check(runCode04(a, 100000) == n, "sub 全 1, k=n 应为 n");
        check(runCode04(a, 99999) == 99999, "sub 全 1, k=n-1 应为 n-1");
        check(runCode04(a, 0) == 0, "sub 全 1, k=0 应为 0");
        check(runCode04(a, -1) == 0, "sub 全 1, k=-1 应为 0");
    }
    // 穷举小数据（比随机对拍更狠）：n <= 7、每个数取 -2..2、k 从 -10 到 10
    {
        long long cases = 0;
        bool bad = false;
        for (int n = 1; n <= 7 && !bad; n++) {
            vector<int> a(n, 0);
            long long total = 1;
            for (int i = 0; i < n; i++) {
                total *= 5;
            }
            for (long long code = 0; code < total && !bad; code++) {
                long long c = code;
                for (int i = 0; i < n; i++) {
                    a[i] = (int) (c % 5) - 2;
                    c /= 5;
                }
                for (int k = -10; k <= 10; k++) {
                    Code04_LongestSubarraySumNoMoreK::n = n;
                    Code04_LongestSubarraySumNoMoreK::k = k;
                    for (int i = 0; i < n; i++) {
                        Code04_LongestSubarraySumNoMoreK::nums[i] = a[i];
                    }
                    int r1 = Code04_LongestSubarraySumNoMoreK::compute1();
                    int r2 = Code04_LongestSubarraySumNoMoreK::compute2();
                    cases++;
                    if (r1 != r2) {
                        printf("FAIL: sub 穷举 n=%d k=%d arr=", n, k);
                        for (int i = 0; i < n; i++) {
                            printf("%d ", a[i]);
                        }
                        printf(" c1=%d c2=%d\n", r1, r2);
                        bad = true;
                        break;
                    }
                }
            }
        }
        check(!bad, "sub 穷举小数据全部一致");
        printf("  (sub 穷举 %lld 组小数据：n<=7, 值 -2..2, k -10..10)\n", cases);
    }
    // 最大数据随机（|a| 到 1e9，验证 long long 前缀和不溢出）
    for (int t = 0; t < 5; t++) {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rndInt(-1000000000, 1000000000);
        }
        int k = rndInt(-1000000000, 1000000000);
        int got = runCode04(a, k);
        check(got >= 0 && got <= n, "sub n=1e5 答案范围");
    }
    // 大值小数组：三个 1e9 相加会超过 int
    {
        vector<int> a = {1000000000, 1000000000, 1000000000};
        check(runCode04(a, 1000000000) == 1, "sub 三个 1e9, k=1e9 应为 1");
        check(runCode04(a, 2000000000) == 2, "sub 三个 1e9, k=2e9 应为 2");
        check(runCode04(a, 0) == 0, "sub 三个 1e9, k=0 应为 0");
    }
    // 随机游走（前缀和来回震荡，窗口的最坏情况）
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rndInt(-1000, 1000);
        }
        int got = runCode04(a, 500);
        check(got >= 0 && got <= n, "sub 随机游走答案范围");
        int got2 = runCode04(a, -500);
        check(got2 >= 0 && got2 <= n, "sub 随机游走 k<0 答案范围");
    }
    printf("Code04_LongestSubarraySumNoMoreK .. done, checks = %lld\n", g_checks);
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    printf("checks total = %lld\n", g_checks);
    printf("all pass\n");
    return 0;
}