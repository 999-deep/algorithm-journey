// class127 全集对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
#define NO_MAIN
#include "Code01_CherryPickup.cpp"
#include "Code02_FrogToSchool.cpp"
#include "Code03_MultiplyPositiveNegative1.cpp"
#include "Code03_MultiplyPositiveNegative2.cpp"
#include "Code04_LongestAddNotZero.cpp"
#include "Code05_WaysOfArrangePlates.cpp"
#include "Code06_FrogCrossRiver.cpp"

static int g_checks = 0;

static void check(bool ok, const string& what) {
    g_checks++;
    if (!ok) {
        printf("FAIL: %s\n", what.c_str());
        exit(1);
    }
}

// ------------------------------------------------------------
// 1. 摘樱桃：枚举所有单程路径（用 bitmask 表示经过的格子），
//    任取两条路径求并集，数并集里的樱桃 —— 真正的暴力解
// ------------------------------------------------------------
static void collectPath(const vector<vector<int>>& g, int n, int r, int c,
                        unsigned int mask, vector<unsigned int>& out) {
    if (g[r][c] == -1) return;
    mask |= 1u << (r * n + c);
    if (r == n - 1 && c == n - 1) {
        out.push_back(mask);
        return;
    }
    if (r + 1 < n) collectPath(g, n, r + 1, c, mask, out);
    if (c + 1 < n) collectPath(g, n, r, c + 1, mask, out);
}

static int cherryBrute(const vector<vector<int>>& g) {
    int n = g.size();
    vector<unsigned int> masks;
    collectPath(g, n, 0, 0, 0u, masks);
    int best = 0;
    for (unsigned int a : masks) {
        for (unsigned int b : masks) {
            unsigned int u = a | b;
            int cnt = 0;
            for (int i = 0; i < n * n; i++) {
                if ((u >> i) & 1) {
                    if (g[i / n][i % n] == 1) cnt++;
                }
            }
            best = max(best, cnt);
        }
    }
    return best;
}

static void testCherryPickup(mt19937& rng) {
    // LeetCode 官方两个样例
    {
        vector<vector<int>> g1 = { {0, 1, -1}, {1, 0, -1}, {1, 1, 1} };
        check(Code01_CherryPickup::cherryPickup(g1) == 5, "cherry: 样例1 = 5");
        vector<vector<int>> g2 = { {1, 1, -1}, {1, -1, 1}, {-1, 1, 1} };
        check(Code01_CherryPickup::cherryPickup(g2) == 0, "cherry: 样例2 = 0");
    }
    for (int iter = 0; iter < 400; iter++) {
        int n = rng() % 4 + 1; // 1..4
        vector<vector<int>> g(n, vector<int>(n));
        int vals[3] = { -1, 0, 1 };
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                g[i][j] = vals[rng() % 3];
            }
        }
        int got = Code01_CherryPickup::cherryPickup(g);
        int exp = cherryBrute(g);
        check(got == exp, "cherry: 随机对拍 n=" + to_string(n) + " got=" + to_string(got) +
                              " exp=" + to_string(exp));
    }
    // 全 0 矩阵、全 1 矩阵（n 取 LeetCode 上限 50 附近，检查不会爆栈/越界）
    {
        int n = 50;
        vector<vector<int>> g0(n, vector<int>(n, 0));
        check(Code01_CherryPickup::cherryPickup(g0) == 0, "cherry: 50x50 全 0");
        vector<vector<int>> g1(n, vector<int>(n, 1));
        // 两条路各走 2n-1 个格子，除了起点终点重复，最多拿 2*(2n-1)-2 = 4n-4 颗
        check(Code01_CherryPickup::cherryPickup(g1) == 4 * n - 4, "cherry: 50x50 全 1");
    }
}

// ------------------------------------------------------------
// 2. 上学的最少跳跃能力
// ------------------------------------------------------------
// (a) 真模拟：给定跳跃能力 y，能不能完成 2x 次单程（高度 ≤ 3、n ≤ 6 时状态很小）
static bool frogCanPass(int n, const vector<int>& h, int y, int passes) {
    // h[1..n-1] 是石头高度；编码进 64 位（每个石头 4 位）
    unsigned long long start = 0;
    for (int i = 1; i <= n - 1; i++) start |= (unsigned long long) h[i] << (4 * i);
    set<pair<int, pair<int, unsigned long long>>> seen;
    function<bool(int, int, unsigned long long)> go = [&](int pass, int pos, unsigned long long he) -> bool {
        if (pass == passes) return true;
        auto key = make_pair(pass, make_pair(pos, he));
        if (seen.count(key)) return false;
        seen.insert(key);
        for (int d = 1; d <= y; d++) {
            int np = pos + d;
            if (np > n) break;
            if (np == n) {
                if (go(pass + 1, 0, he)) return true;
            } else {
                int cur = (int) ((he >> (4 * np)) & 15ULL);
                if (cur > 0) {
                    unsigned long long nh = he - (1ULL << (4 * np));
                    if (go(pass, np, nh)) return true;
                }
            }
        }
        return false;
    };
    return go(0, 0, start);
}

static int frogSchoolSimulate(int n, int x, const vector<int>& h) {
    for (int y = 1; y <= n; y++) {
        if (frogCanPass(n, h, y, 2 * x)) return y;
    }
    return n;
}

// (b) 独立实现：O(n^2) 枚举每个起点，找最短的"高度和 >= 2x"的窗口
static int frogSchoolSlow(int n, int x, const vector<int>& a) {
    int ans = 0;
    for (int l = 1; l <= n; l++) {
        long long sum = 0;
        int r = l;
        while (r <= n && sum < 2LL * x) {
            sum += a[r];
            r++;
        }
        ans = max(ans, r - l);
    }
    return ans;
}

static int code02Run(int n, int x, const vector<int>& a) { // a[1..n-1]
    Code02_FrogToSchool::n = n;
    Code02_FrogToSchool::x = x;
    fill(Code02_FrogToSchool::arr, Code02_FrogToSchool::arr + Code02_FrogToSchool::MAXN, 0);
    for (int i = 1; i <= n - 1; i++) Code02_FrogToSchool::arr[i] = a[i];
    Code02_FrogToSchool::arr[n] = 2 * x;
    return Code02_FrogToSchool::compute();
}

static void testFrogToSchool(mt19937& rng) {
    // 真模拟对拍（n 小、x 小、高度小）
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 5 + 2; // 2..6
        int x = rng() % 2 + 1;
        vector<int> h(n + 1, 0);
        for (int i = 1; i <= n - 1; i++) h[i] = rng() % 3 + 1;
        int got = code02Run(n, x, h);
        int exp = frogSchoolSimulate(n, x, h);
        check(got == exp, "frogSchool: 真模拟 n=" + to_string(n) + " x=" + to_string(x) +
                              " got=" + to_string(got) + " exp=" + to_string(exp));
    }
    // O(n^2) 独立实现对拍（n 中等，高度和 x 大一些）
    for (int iter = 0; iter < 500; iter++) {
        int n = rng() % 50 + 2;
        int x = rng() % 1000 + 1;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n - 1; i++) a[i] = rng() % 10000 + 1;
        a[n] = 2 * x;
        int got = code02Run(n, x, a);
        int exp = frogSchoolSlow(n, x, a);
        check(got == exp, "frogSchool: O(n^2) 对拍 n=" + to_string(n) + " got=" + to_string(got) +
                              " exp=" + to_string(exp));
    }
    // 最大数据边界：n = 1e5, x = 1e9, 高度 1e4 → 能力必然接近 n
    {
        int n = 100000, x = 1000000000;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n - 1; i++) a[i] = 10000;
        int got = code02Run(n, x, a);
        // 每块石头 1e4，2x = 2e9，需要 2e5 块石头的容量，而总容量只有 (n-1)*1e4 ≈ 1e9 < 2e9，
        // 只能靠 n 位置"足够高"的岸：窗口一直右扩到 n，答案 ≥ n-1。
        check(got >= n - 1 && got <= n, "frogSchool: 最大边界 got=" + to_string(got));
        // 全部高度 1e4、x 很小 → 答案 1 或 2
        int got2 = code02Run(n, 1, a);
        check(got2 <= 2, "frogSchool: 小 x 边界 got=" + to_string(got2));
    }
}

// ------------------------------------------------------------
// 3. 相乘为正/负的子数组数量
// ------------------------------------------------------------
static void testMultiply(mt19937& rng) {
    for (int iter = 0; iter < 500; iter++) {
        int n = rng() % 13;
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            do {
                arr[i] = (int) (rng() % 11) - 5;
            } while (arr[i] == 0);
        }
        vector<long long> a1 = Code03_MultiplyPositiveNegative1::num(arr);
        vector<long long> a2 = Code03_MultiplyPositiveNegative1::right(arr);
        check(a1[0] == a2[0] && a1[1] == a2[1],
              "multiply1: 对拍 n=" + to_string(n) + " got=(" + to_string(a1[0]) + "," +
                  to_string(a1[1]) + ") exp=(" + to_string(a2[0]) + "," + to_string(a2[1]) + ")");
    }
    // Code03_2 与 Code03_1 交叉验证
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 200 + 1;
        vector<int> arr(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            do {
                arr[i] = (int) (rng() % 2001) - 1000;
            } while (arr[i] == 0);
        }
        Code03_MultiplyPositiveNegative2::n = n;
        for (int i = 1; i <= n; i++) Code03_MultiplyPositiveNegative2::arr[i] = arr[i];
        Code03_MultiplyPositiveNegative2::compute();
        vector<int> v(arr.begin() + 1, arr.end());
        vector<long long> r = Code03_MultiplyPositiveNegative1::num(v);
        check(Code03_MultiplyPositiveNegative2::ans1 == r[0] &&
                  Code03_MultiplyPositiveNegative2::ans2 == r[1],
              "multiply2: 与03_1交叉验证 n=" + to_string(n));
    }
    // 边界：n = 2*10^5 全正 → 正子数组个数 = n(n+1)/2，负的 0
    {
        int n = 200000;
        Code03_MultiplyPositiveNegative2::n = n;
        for (int i = 1; i <= n; i++) Code03_MultiplyPositiveNegative2::arr[i] = 1;
        Code03_MultiplyPositiveNegative2::compute();
        long long exp = (long long) n * (n + 1) / 2;
        check(Code03_MultiplyPositiveNegative2::ans1 == exp, "multiply2: 全正边界 ans1");
        check(Code03_MultiplyPositiveNegative2::ans2 == 0, "multiply2: 全正边界 ans2");
        // 全负：偶数长度子数组为正
        for (int i = 1; i <= n; i++) Code03_MultiplyPositiveNegative2::arr[i] = -3;
        Code03_MultiplyPositiveNegative2::compute();
        long long even = (long long) (n / 2) * ((n + 1) / 2); // 偶数长度子数组个数
        long long odd = exp - even;
        check(Code03_MultiplyPositiveNegative2::ans1 == even, "multiply2: 全负边界 ans1");
        check(Code03_MultiplyPositiveNegative2::ans2 == odd, "multiply2: 全负边界 ans2");
    }
}

// ------------------------------------------------------------
// 4. 相邻与结果不为 0 的最长子序列
// ------------------------------------------------------------
static int longestAddNotZeroBrute(const vector<int>& a) {
    int n = a.size();
    int best = n > 0 ? 1 : 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> idx;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) idx.push_back(i);
        }
        bool ok = true;
        for (size_t j = 1; j < idx.size(); j++) {
            if ((a[idx[j - 1]] & a[idx[j]]) == 0) {
                ok = false;
                break;
            }
        }
        if (ok) best = max(best, (int) idx.size());
    }
    return best;
}

static int code04Run(const vector<int>& a) {
    Code04_LongestAddNotZero::n = a.size();
    for (int i = 0; i < (int) a.size(); i++) Code04_LongestAddNotZero::arr[i] = a[i];
    return Code04_LongestAddNotZero::compute();
}

static void testLongestAddNotZero(mt19937& rng) {
    for (int iter = 0; iter < 400; iter++) {
        int n = rng() % 12 + 1;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rng() % 16;
        int got = code04Run(a);
        int exp = longestAddNotZeroBrute(a);
        check(got == exp, "addNotZero: 对拍 n=" + to_string(n) + " got=" + to_string(got) +
                              " exp=" + to_string(exp));
    }
    // 原版会算错的全 0 数据（答案应为 1）
    for (int n = 1; n <= 5; n++) {
        vector<int> a(n, 0);
        check(code04Run(a) == 1, "addNotZero: 全 0 n=" + to_string(n) + " 应为 1");
    }
    // 最大边界：n = 1e5 全部 1e9（同一个位，全都能接上）
    {
        int n = 100000;
        vector<int> a(n, 1000000000);
        check(code04Run(a) == n, "addNotZero: 1e5 个 1e9 → n");
    }
}

// ------------------------------------------------------------
// 5. 摆盘子的方法
// ------------------------------------------------------------
static void testArrangePlates(mt19937& rng) {
    for (int n = 1; n <= 8; n++) {
        for (int k = 1; k <= 8; k++) {
            int a1 = Code05_WaysOfArrangePlates::dp1(n, k);
            int a2 = Code05_WaysOfArrangePlates::dp2(n, k);
            int a3 = Code05_WaysOfArrangePlates::dp3(n, k);
            int a4 = Code05_WaysOfArrangePlates::right(n, k);
            check(a1 == a2 && a1 == a3 && a1 == a4,
                  "plates: 四版本一致 n=" + to_string(n) + " k=" + to_string(k));
        }
    }
    // dp3(矩阵快速幂) 与 dp2(普通 dp) 在较大 n 上交叉验证
    for (int iter = 0; iter < 60; iter++) {
        int n = rng() % 3000 + 2;
        int k = rng() % 1000 + 1;
        check(Code05_WaysOfArrangePlates::dp2(n, k) == Code05_WaysOfArrangePlates::dp3(n, k),
              "plates: dp2 vs dp3 n=" + to_string(n) + " k=" + to_string(k));
    }
    // 超大 n（原版性能测试的数据量），只跑 O(log n) 的 dp3
    {
        int n = 505060123, k = 303060123;
        int r = Code05_WaysOfArrangePlates::dp3(n, k);
        check(r >= 0 && r < Code05_WaysOfArrangePlates::MOD, "plates: 超大 n 结果在模范围内");
        check(Code05_WaysOfArrangePlates::dp3(n, k) == r, "plates: dp3 稳定可复现");
    }
    // n = 1 的边界：答案就是 k
    for (int k = 1; k <= 1000; k += 97) {
        check(Code05_WaysOfArrangePlates::dp1(1, k) == k &&
                  Code05_WaysOfArrangePlates::dp2(1, k) == k &&
                  Code05_WaysOfArrangePlates::dp3(1, k) == k,
              "plates: n=1 → k");
    }
}

// ------------------------------------------------------------
// 6. 过河踩过的最少石子数
// ------------------------------------------------------------
// 不压缩的 O(n*t) 直算，作为独立实现
static int frogCrossDirect(int n, int s, int t, const vector<int>& stones) {
    int L = n + t + 2;
    vector<char> st(L, 0);
    for (int p : stones) {
        if (p >= 0 && p < L) st[p] = 1;
    }
    const int INF = 1000000000;
    vector<int> dp(L, INF);
    dp[0] = 0;
    for (int i = 1; i < L; i++) {
        for (int j = max(0, i - t); j <= i - s; j++) {
            if (j < 0) continue;
            dp[i] = min(dp[i], dp[j] + (st[i] ? 1 : 0));
        }
    }
    int ans = INF;
    for (int i = n; i < L; i++) ans = min(ans, dp[i]);
    return ans;
}

static int code06Run(int n, int s, int t, vector<int> stones) {
    Code06_FrogCrossRiver::n = n;
    Code06_FrogCrossRiver::s = s;
    Code06_FrogCrossRiver::t = t;
    Code06_FrogCrossRiver::m = (int) stones.size();
    fill(Code06_FrogCrossRiver::arr,
         Code06_FrogCrossRiver::arr + Code06_FrogCrossRiver::MAXN, 0);
    for (int i = 0; i < (int) stones.size(); i++) {
        Code06_FrogCrossRiver::arr[i + 1] = stones[i];
    }
    return Code06_FrogCrossRiver::compute();
}

static vector<int> randomStones(int n, int m, mt19937& rng) {
    set<int> pool;
    while ((int) pool.size() < m) {
        int p = (int) (rng() % (n - 1)) + 1; // 1..n-1
        pool.insert(p);
    }
    return vector<int>(pool.begin(), pool.end());
}

static void testFrogCrossRiver(mt19937& rng) {
    // 小数据对拍（含 s == t 与 s < t）
    for (int iter = 0; iter < 400; iter++) {
        int n = rng() % 40 + 2;
        int s = rng() % 5 + 1;
        int t = s + rng() % 5; // t >= s
        int m = min(n - 1, (int) (rng() % 6 + 1));
        vector<int> stones = randomStones(n, m, rng);
        int got = code06Run(n, s, t, stones);
        int exp = frogCrossDirect(n, s, t, stones);
        check(got == exp, "frogCross: 对拍 n=" + to_string(n) + " s=" + to_string(s) +
                              " t=" + to_string(t) + " m=" + to_string(m) + " got=" +
                              to_string(got) + " exp=" + to_string(exp));
    }
    // s == t 的对拍
    for (int iter = 0; iter < 200; iter++) {
        int n = rng() % 600 + 10;
        int s = rng() % 10 + 1;
        int m = min(n - 1, (int) (rng() % 30 + 1));
        vector<int> stones = randomStones(n, m, rng);
        check(code06Run(n, s, s, stones) == frogCrossDirect(n, s, s, stones),
              "frogCross: s==t 对拍 s=" + to_string(s));
    }
    // 最大边界：n = 1e7, m = 100, 用不压缩的直算 DP 交叉验证
    for (int round = 0; round < 2; round++) {
        int n = 10000000;
        int s = round == 0 ? 1 : 4;
        int t = round == 0 ? 10 : 9;
        int m = 100;
        vector<int> stones = randomStones(n, m, rng);
        int got = code06Run(n, s, t, stones);
        int exp = frogCrossDirect(n, s, t, stones);
        check(got == exp, "frogCross: 1e7 边界 s=" + to_string(s) + " t=" + to_string(t) +
                              " got=" + to_string(got) + " exp=" + to_string(exp));
    }
    // 最大边界 + s == t
    {
        int n = 10000000, s = 7, t = 7, m = 100;
        vector<int> stones = randomStones(n, m, rng);
        check(code06Run(n, s, t, stones) == frogCrossDirect(n, s, t, stones),
              "frogCross: 1e7 边界 s==t");
    }
    // 极端：石子在 1、n-1，s=1,t=10 → 只可能踩到极少数
    {
        int n = 10000000, s = 1, t = 10;
        vector<int> stones = { 1, n - 1 };
        check(code06Run(n, s, t, stones) == 0, "frogCross: 两端各一颗石子可全跳过");
    }
}

int main() {
    mt19937 rng(20261211u);
    testCherryPickup(rng);
    testFrogToSchool(rng);
    testMultiply(rng);
    testLongestAddNotZero(rng);
    testArrangePlates(rng);
    testFrogCrossRiver(rng);
    printf("all pass (%d checks)\n", g_checks);
    return 0;
}