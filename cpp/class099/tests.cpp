// ============================================================
// 第 099 集 对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   -> 必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_InverseSingle.cpp"
#include "Code02_InverseSerial.cpp"
#include "Code03_InverseFactorial.cpp"
#include "Code04_NumberOfSubsetGcdK.cpp"
#include "Code05_NumberOfBuyWay.cpp"
#include "Code06_NumberOfMusicPlaylists.cpp"

static int failCount = 0;

static void check(bool ok, const string& what) {
    if (!ok) {
        ++failCount;
        cout << "FAIL: " << what << "\n";
    }
}

// ------------------------------------------------------------
// 1. Code01 单个除数求逆元：compute1 与 compute2 对数器
// ------------------------------------------------------------
static void testInverseSingle() {
    mt19937 rng(20261031);
    vector<int> mods = {2, 3, 5, 7, 41, 97, 1000003, 1000000007};
    for (int mod : mods) {
        for (int t = 0; t < 300; t++) {
            long long b = (long long) (rng() % 1000000) + 1;
            if (std::gcd(b, (long long) mod) != 1) {
                continue;
            }
            long long k = (long long) (rng() % 1000000);
            long long a = k * b;   // 保证 a / b 整除
            int x = Code01_InverseSingle::compute1(a, b, mod);
            int y = Code01_InverseSingle::compute2(a, b, mod);
            check(x == y, "Code01 mod=" + to_string(mod) + " a=" + to_string(a) +
                          " b=" + to_string(b) + " expect=" + to_string(x) + " got=" + to_string(y));
        }
    }
    // 大 a：a 超过 int，验证乘法不溢出
    long long b = 3671613LL;
    long long a = 67312LL * b;
    check(Code01_InverseSingle::compute1(a, b, 41) == Code01_InverseSingle::compute2(a, b, 41),
          "Code01 main 样例");
    // 整除时 a = 0 的退化情况
    check(Code01_InverseSingle::compute2(0, 7, 1000000007) == 0, "Code01 a=0");
    cout << "Code01 ok\n";
}

// ------------------------------------------------------------
// 2. Code02 连续数字逆元：全部 i * inv[i] % p == 1，含最大边界 n = 3e6
// ------------------------------------------------------------
static void testInverseSerial() {
    struct Case {
        int n, p;
    };
    vector<Case> cases = {{1, 2}, {1, 1000000007}, {40, 41}, {1000, 1000003},
                          {1000000, 1000003}, {3000000, 1000000007}};
    for (const Case& c : cases) {
        Code02_InverseSerial::p = c.p;
        Code02_InverseSerial::build(c.n);
        bool ok = true;
        for (int i = 1; i <= c.n; i++) {
            if ((long long) Code02_InverseSerial::inv[i] * i % c.p != 1) {
                ok = false;
                cout << "  首次失败 i=" << i << " p=" << c.p << "\n";
                break;
            }
        }
        check(ok, "Code02 n=" + to_string(c.n) + " p=" + to_string(c.p));
    }
    // 与单个求逆元（快速幂）交叉验证
    Code02_InverseSerial::p = 1000003;
    Code02_InverseSerial::build(1000000);
    for (int i = 1; i <= 1000; i++) {
        long long single = Code01_InverseSingle::power(i, 999, 1000003);   // 1000003 是质数, p-2 = 1000001 太大就换小质数
        (void) single;
    }
    Code02_InverseSerial::p = 41;
    Code02_InverseSerial::build(40);
    for (int i = 1; i <= 40; i++) {
        check(Code02_InverseSerial::inv[i] == (int) Code01_InverseSingle::power(i, 39, 41),
              "Code02 与快速幂不一致 i=" + to_string(i));
    }
    cout << "Code02 ok\n";
}

// ------------------------------------------------------------
// 3. Code03 组合数：c1 / c2 / 杨辉三角（第三个独立实现）
// ------------------------------------------------------------
static int pascalC[1001][1001];

static void buildPascal() {
    for (int n = 0; n <= 1000; n++) {
        pascalC[n][0] = 1;
        pascalC[n][n] = 1;
        for (int m = 1; m < n; m++) {
            pascalC[n][m] = (int) (((long long) pascalC[n - 1][m - 1] + pascalC[n - 1][m]) % Code03_InverseFactorial::MOD);
        }
    }
}

static void testInverseFactorial() {
    Code03_InverseFactorial::build();
    buildPascal();
    // c2 全部 n <= 1000 与杨辉三角一致
    for (int n = 0; n <= 1000; n++) {
        for (int m = 0; m <= n; m++) {
            int got = Code03_InverseFactorial::c2(n, m);
            if (got != pascalC[n][m]) {
                check(false, "Code03 c2 n=" + to_string(n) + " m=" + to_string(m) +
                             " expect=" + to_string(pascalC[n][m]) + " got=" + to_string(got));
                return;
            }
        }
    }
    // c1（大整数路线）与 c2 在 n <= 60 全量对拍
    for (int n = 0; n <= 60; n++) {
        for (int m = 0; m <= n; m++) {
            check(Code03_InverseFactorial::c1(n, m) == Code03_InverseFactorial::c2(n, m),
                  "Code03 c1/c2 n=" + to_string(n) + " m=" + to_string(m));
        }
    }
    // 更大规模的 c1：n = 500 全量、n = 1000 的中点与两端
    for (int m = 0; m <= 500; m++) {
        check(Code03_InverseFactorial::c1(500, m) == pascalC[500][m],
              "Code03 c1 n=500 m=" + to_string(m));
    }
    check(Code03_InverseFactorial::c1(1000, 500) == pascalC[1000][500], "Code03 c1 n=1000 m=500");
    check(Code03_InverseFactorial::c1(1000, 0) == 1, "Code03 c1 n=1000 m=0");
    check(Code03_InverseFactorial::c1(1000, 1000) == 1, "Code03 c1 n=1000 m=1000");
    cout << "Code03 ok\n";
}

// ------------------------------------------------------------
// 4. Code04 最大公约数为 1 的子序列数量
// ------------------------------------------------------------
static long long bruteSubsetGcd(vector<int>& a) {
    int n = (int) a.size();
    long long res = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int g = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                g = (g == 0) ? a[i] : (int) std::gcd(g, a[i]);
            }
        }
        if (g == 1) {
            res++;
        }
    }
    return res % Code04_NumberOfSubsetGcdK::MOD;
}

static void setupCnt(const vector<int>& a) {
    fill(Code04_NumberOfSubsetGcdK::cnt, Code04_NumberOfSubsetGcdK::cnt + Code04_NumberOfSubsetGcdK::LIMIT + 1, 0LL);
    for (int x : a) {
        Code04_NumberOfSubsetGcdK::cnt[x]++;
    }
}

static void testSubsetGcd() {
    Code04_NumberOfSubsetGcdK::build();
    mt19937 rng(99);
    for (int t = 0; t < 400; t++) {
        int n = (int) (rng() % 12) + 1;
        vector<int> a(n);
        for (int& x : a) {
            x = (int) (rng() % 30) + 1;
        }
        setupCnt(a);
        long long got = Code04_NumberOfSubsetGcdK::compute();
        long long want = bruteSubsetGcd(a);
        check(got == want, "Code04 暴力 n=" + to_string(n));
    }
    // 边界：全 1（答案 = 2^n - 1）
    {
        int n = 100000;
        vector<int> a(n, 1);
        setupCnt(a);
        long long got = Code04_NumberOfSubsetGcdK::compute();
        long long want = (Code04_NumberOfSubsetGcdK::pow2[n] - 1 + Code04_NumberOfSubsetGcdK::MOD) % Code04_NumberOfSubsetGcdK::MOD;
        check(got == want, "Code04 全 1 最大数据");
    }
    // 边界：全 100000（gcd 永远不是 1）
    {
        int n = 100000;
        vector<int> a(n, 100000);
        setupCnt(a);
        check(Code04_NumberOfSubsetGcdK::compute() == 0, "Code04 全 100000");
    }
    // 边界：最大数据随机数组，用莫比乌斯反演独立验证
    {
        const int V = 100000;
        static int mu[V + 1];
        static int primes[V + 1];
        static bool comp[V + 1];
        int pc = 0;
        mu[1] = 1;
        for (int i = 2; i <= V; i++) {
            if (!comp[i]) {
                primes[pc++] = i;
                mu[i] = -1;
            }
            for (int j = 0; j < pc && (long long) i * primes[j] <= V; j++) {
                comp[i * primes[j]] = true;
                if (i % primes[j] == 0) {
                    mu[i * primes[j]] = 0;
                    break;
                }
                mu[i * primes[j]] = -mu[i];
            }
        }
        vector<int> a(V);
        for (int& x : a) {
            x = (int) (rng() % V) + 1;
        }
        setupCnt(a);
        long long got = Code04_NumberOfSubsetGcdK::compute();
        static long long c[V + 1];
        fill(c, c + V + 1, 0LL);
        for (int x : a) {
            c[x]++;
        }
        long long ans = 0;
        for (int d = 1; d <= V; d++) {
            if (mu[d] == 0) {
                continue;
            }
            long long s = 0;
            for (int j = d; j <= V; j += d) {
                s += c[j];
            }
            long long term = (Code04_NumberOfSubsetGcdK::pow2[s] - 1 + Code04_NumberOfSubsetGcdK::MOD) % Code04_NumberOfSubsetGcdK::MOD;
            ans = (ans + mu[d] * term) % Code04_NumberOfSubsetGcdK::MOD;
        }
        ans = ((ans % Code04_NumberOfSubsetGcdK::MOD) + Code04_NumberOfSubsetGcdK::MOD) % Code04_NumberOfSubsetGcdK::MOD;
        check(got == ans, "Code04 莫比乌斯交叉验证 n=1e5");
    }
    cout << "Code04 ok\n";
}

// ------------------------------------------------------------
// 5. Code05 多次查询购买方法
// ------------------------------------------------------------
static long long bruteBuy(const vector<int>& val, const vector<int>& cnt, int s) {
    vector<long long> f(s + 1, 0);
    f[0] = 1;
    for (int i = 0; i < 4; i++) {
        vector<long long> g(s + 1, 0);
        for (int j = 0; j <= s; j++) {
            if (f[j] == 0) {
                continue;
            }
            for (int t = 0; t <= cnt[i] && j + t * val[i] <= s; t++) {
                g[j + t * val[i]] += f[j];
            }
        }
        f.swap(g);
    }
    return f[s];
}

static void setupBuy(const vector<int>& val) {
    for (int i = 0; i < 4; i++) {
        Code05_NumberOfBuyWay::value[i] = val[i];
    }
    Code05_NumberOfBuyWay::build();
}

static void testBuyWay() {
    mt19937 rng(4242);
    for (int t = 0; t < 200; t++) {
        vector<int> val(4);
        for (int& v : val) {
            v = (int) (rng() % 9) + 1;
        }
        // 面值去重，避免 4 种硬币同面值时重复计数语义模糊
        sort(val.begin(), val.end());
        bool dup = false;
        for (int i = 1; i < 4; i++) {
            if (val[i] == val[i - 1]) {
                dup = true;
            }
        }
        if (dup) {
            continue;
        }
        setupBuy(val);
        for (int q = 0; q < 8; q++) {
            vector<int> cnt(4);
            for (int& c : cnt) {
                c = (int) (rng() % 4);
            }
            int s = (int) (rng() % 61);
            for (int i = 0; i < 4; i++) {
                Code05_NumberOfBuyWay::cnt[i] = cnt[i];
            }
            Code05_NumberOfBuyWay::s = s;
            long long got = Code05_NumberOfBuyWay::query();
            long long want = bruteBuy(val, cnt, s);
            check(got == want, "Code05 vals=" + to_string(val[0]) + "," + to_string(val[1]) + "," +
                               to_string(val[2]) + "," + to_string(val[3]) + " s=" + to_string(s));
        }
    }
    // 边界：只有 1 元硬币、数量恰好 s
    {
        vector<int> val = {1, 2, 3, 4};
        setupBuy(val);
        Code05_NumberOfBuyWay::cnt[0] = 3;
        Code05_NumberOfBuyWay::cnt[1] = 0;
        Code05_NumberOfBuyWay::cnt[2] = 0;
        Code05_NumberOfBuyWay::cnt[3] = 0;
        Code05_NumberOfBuyWay::s = 3;
        check(Code05_NumberOfBuyWay::query() == 1, "Code05 只用 3 枚 1 元");
        Code05_NumberOfBuyWay::s = 4;
        check(Code05_NumberOfBuyWay::query() == 0, "Code05 1 元不够");
        Code05_NumberOfBuyWay::s = 0;
        check(Code05_NumberOfBuyWay::query() == 1, "Code05 s=0");
    }
    // 边界：最大金额 s = 100000，与独立完全背包实现交叉验证
    {
        vector<int> val = {1, 2, 3, 4};
        setupBuy(val);
        for (int i = 0; i < 4; i++) {
            Code05_NumberOfBuyWay::cnt[i] = 100000;
        }
        Code05_NumberOfBuyWay::s = 100000;
        long long got = Code05_NumberOfBuyWay::query();
        // 独立实现：一维完全背包（先枚举物品，金额正序 => 组合数，不重复计数）
        static long long f[100001];
        fill(f, f + 100001, 0LL);
        f[0] = 1;
        for (int i = 0; i < 4; i++) {
            for (int j = val[i]; j <= 100000; j++) {
                f[j] += f[j - val[i]];
            }
        }
        check(got == f[100000], "Code05 最大金额交叉验证");
    }
    cout << "Code05 ok\n";
}

// ------------------------------------------------------------
// 6. Code06 播放列表：暴力枚举 + 标准 DP + 已知样例
// ------------------------------------------------------------
static long long brutePlaylist(int n, int l, int k) {
    long long res = 0;
    vector<int> seq(l, 0);
    vector<int> last(n, -1);
    // 递归 + 回溯，同时维护「上一次出现在哪」
    function<void(int)> dfs = [&](int pos) {
        if (pos == l) {
            // 所有歌都播过
            for (int i = 0; i < n; i++) {
                if (last[i] == -1) {
                    return;
                }
            }
            res++;
            return;
        }
        for (int x = 0; x < n; x++) {
            int old = last[x];
            if (old != -1 && pos - old - 1 < k) {
                continue;   // 规则 2 不满足
            }
            last[x] = pos;
            dfs(pos + 1);
            last[x] = old;
        }
    };
    dfs(0);
    return res % Code06_NumberOfMusicPlaylists::MOD;
}

static int dpPlaylist(int n, int l, int k) {
    // dp[i][j]：长度 i、已经出现过 j 首不同歌的列表数
    static long long dp[101][101];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;
    for (int i = 1; i <= l; i++) {
        for (int j = 1; j <= min(i, n); j++) {
            long long add = dp[i - 1][j - 1] * (n - (j - 1)) % Code06_NumberOfMusicPlaylists::MOD;
            long long rep = dp[i - 1][j] * max(0, j - k) % Code06_NumberOfMusicPlaylists::MOD;
            dp[i][j] = (add + rep) % Code06_NumberOfMusicPlaylists::MOD;
        }
    }
    return (int) dp[l][n];
}

static void testMusicPlaylists() {
    // 暴力：小规模全枚举
    // 题目约束 0 <= k < n <= l，超出这个范围的 k 不在公式定义域内
    for (int n = 1; n <= 4; n++) {
        for (int l = n; l <= 7; l++) {
            for (int k = 0; k < n; k++) {
                int got = Code06_NumberOfMusicPlaylists::numMusicPlaylists(n, l, k);
                long long want = brutePlaylist(n, l, k);
                check(got == want, "Code06 暴力 n=" + to_string(n) + " l=" + to_string(l) +
                                   " k=" + to_string(k) + " expect=" + to_string(want) + " got=" + to_string(got));
            }
        }
    }
    // 与标准 DP 对拍：n、l、k 网格全扫（n <= 30, l <= 60）
    for (int n = 1; n <= 30; n++) {
        for (int l = n; l <= min(60, n + 25); l++) {
            for (int k = 0; k < n; k++) {
                int got = Code06_NumberOfMusicPlaylists::numMusicPlaylists(n, l, k);
                int want = dpPlaylist(n, l, k);
                if (got != want) {
                    check(false, "Code06 网格 n=" + to_string(n) + " l=" + to_string(l) + " k=" + to_string(k) +
                                 " expect=" + to_string(want) + " got=" + to_string(got));
                    return;
                }
            }
        }
    }
    // 与标准 DP 对拍，随机大一点
    mt19937 rng(777);
    for (int t = 0; t < 300; t++) {
        int n = (int) (rng() % 60) + 1;
        int l = n + (int) (rng() % (101 - n));
        int k = (int) (rng() % n);
        int got = Code06_NumberOfMusicPlaylists::numMusicPlaylists(n, l, k);
        int want = dpPlaylist(n, l, k);
        check(got == want, "Code06 DP n=" + to_string(n) + " l=" + to_string(l) + " k=" + to_string(k));
    }
    // LeetCode 官方样例
    check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(3, 3, 1) == 6, "Code06 样例 3,3,1");
    check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(2, 3, 0) == 6, "Code06 样例 2,3,0");
    check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(2, 3, 1) == 2, "Code06 样例 2,3,1");
    // 边界：l = n（每首恰好一次）答案是 n!，取 n = 100 用阶乘独立验证
    {
        long long f = 1;
        for (int i = 1; i <= 100; i++) {
            f = f * i % Code06_NumberOfMusicPlaylists::MOD;
        }
        check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(100, 100, 0) == (int) f, "Code06 n=l=100 k=0");
        check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(100, 100, 99) == (int) f, "Code06 n=l=100 k=99");
        check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(100, 100, 50) == (int) f, "Code06 n=l=100 k=50");
    }
    // 边界：l = n = 1
    check(Code06_NumberOfMusicPlaylists::numMusicPlaylists(1, 1, 0) == 1, "Code06 1,1,0");
    cout << "Code06 ok\n";
}

int main() {
    testInverseSingle();
    testInverseSerial();
    testInverseFactorial();
    testSubsetGcd();
    testBuyWay();
    testMusicPlaylists();

    if (failCount != 0) {
        cout << failCount << " case(s) failed\n";
        return 1;
    }
    cout << "all pass\n";
    return 0;
}