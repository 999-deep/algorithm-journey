// ============================================================
// 第 052 集【必备】单调栈-上  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests.exe   -> 必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_LeftRightLess.cpp"
#include "Code02_DailyTemperatures.cpp"
#include "Code03_SumOfSubarrayMinimums.cpp"
#include "Code04_LargestRectangleInHistogram.cpp"
#include "Code05_MaximalRectangle.cpp"
#include "Code06_MonotonicStackLuogu.cpp"

#include <random>

static mt19937 rng(20261211);

static int rnd(int l, int r) {
    return (int)(rng() % (unsigned)(r - l + 1)) + l;
}

// ---------------- Code01 暴力 ----------------
// 对每个 i，往左找第一个严格小于 arr[i] 的位置，往右同理
static void bruteLeftRightLess(const vector<int> &a, vector<array<int, 2>> &ans) {
    int n = (int)a.size();
    ans.assign(n, {-1, -1});
    for (int i = 0; i < n; i++) {
        for (int j = i - 1; j >= 0; j--) {
            if (a[j] < a[i]) { ans[i][0] = j; break; }
        }
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[i]) { ans[i][1] = j; break; }
        }
    }
}

static void testCode01() {
    using T = Code01_LeftRightLess;
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 60);
        vector<int> a(n);
        // 值域开小，保证大量重复值，专门压相等情况的修正逻辑
        for (int i = 0; i < n; i++) a[i] = rnd(-2, 4);
        T::n = n;
        for (int i = 0; i < n; i++) T::arr[i] = a[i];
        T::compute();
        vector<array<int, 2>> ans;
        bruteLeftRightLess(a, ans);
        for (int i = 0; i < n; i++) {
            if (T::ans[i][0] != ans[i][0] || T::ans[i][1] != ans[i][1]) {
                printf("Code01 FAIL n=%d i=%d got (%d,%d) want (%d,%d)\n",
                       n, i, T::ans[i][0], T::ans[i][1], ans[i][0], ans[i][1]);
                exit(1);
            }
        }
    }
    // 边界 1：n = 1
    T::n = 1;
    T::arr[0] = 7;
    T::compute();
    if (T::ans[0][0] != -1 || T::ans[0][1] != -1) { printf("Code01 FAIL n=1\n"); exit(1); }
    // 边界 2：n = MAXN，全部相同 -> 严格小于不存在，答案全 (-1,-1)
    int big = T::MAXN;
    T::n = big;
    for (int i = 0; i < big; i++) T::arr[i] = 5;
    T::compute();
    for (int i = 0; i < big; i++) {
        if (T::ans[i][0] != -1 || T::ans[i][1] != -1) { printf("Code01 FAIL big-equal i=%d\n", i); exit(1); }
    }
    // 边界 3：最大规模严格递增 -> 左邻居 i-1，右侧 -1
    for (int i = 0; i < big; i++) T::arr[i] = i;
    T::compute();
    for (int i = 0; i < big; i++) {
        int wantL = i == 0 ? -1 : i - 1;
        if (T::ans[i][0] != wantL || T::ans[i][1] != -1) { printf("Code01 FAIL big-inc i=%d\n", i); exit(1); }
    }
    printf("Code01 ok\n");
}

// ---------------- Code02 暴力 ----------------
static vector<int> bruteDailyTemperatures(const vector<int> &t) {
    int n = (int)t.size();
    vector<int> ans(n, 0);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (t[j] > t[i]) { ans[i] = j - i; break; }
        }
    }
    return ans;
}

static void testCode02() {
    using T = Code02_DailyTemperatures;
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 80);
        vector<int> t(n);
        for (int i = 0; i < n; i++) t[i] = rnd(1, 8);   // 小值域 -> 大量相等
        vector<int> got = T::dailyTemperatures(t);
        vector<int> want = bruteDailyTemperatures(t);
        if (got != want) {
            printf("Code02 FAIL n=%d\n", n);
            for (int x : t) printf("%d ", x);
            printf("\n");
            exit(1);
        }
    }
    // 边界：n = MAXN-1，严格递减 -> 全 0
    int n = T::MAXN - 1;
    vector<int> t(n);
    for (int i = 0; i < n; i++) t[i] = n - i;
    vector<int> got = T::dailyTemperatures(t);
    for (int i = 0; i < n; i++) {
        if (got[i] != 0) { printf("Code02 FAIL big-dec i=%d\n", i); exit(1); }
    }
    // 边界：严格递增 -> 全 1，最后 0
    for (int i = 0; i < n; i++) t[i] = i + 1;
    got = T::dailyTemperatures(t);
    for (int i = 0; i < n; i++) {
        int want = (i == n - 1) ? 0 : 1;
        if (got[i] != want) { printf("Code02 FAIL big-inc i=%d\n", i); exit(1); }
    }
    printf("Code02 ok\n");
}

// ---------------- Code03 暴力 ----------------
static int bruteSumSubarrayMins(const vector<int> &a) {
    const long long MOD = 1000000007LL;
    int n = (int)a.size();
    long long ans = 0;
    for (int l = 0; l < n; l++) {
        int mn = INT_MAX;
        for (int r = l; r < n; r++) {
            mn = min(mn, a[r]);
            ans = (ans + mn) % MOD;
        }
    }
    return (int)ans;
}

static void testCode03() {
    using T = Code03_SumOfSubarrayMinimums;
    for (int iter = 0; iter < 2000; iter++) {
        int n = rnd(1, 60);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 10);  // 大量相等，专门测相等修正
        int got = T::sumSubarrayMins(a);
        int want = bruteSumSubarrayMins(a);
        if (got != want) {
            printf("Code03 FAIL n=%d got=%d want=%d\n", n, got, want);
            for (int x : a) printf("%d ", x);
            printf("\n");
            exit(1);
        }
    }
    // 边界：n = MAXN-1，全部同一个值 v -> 子数组个数 * v
    int n = T::MAXN - 1;
    vector<int> a(n, 10000);
    long long cnt = (long long)n * (n + 1) / 2 % 1000000007LL;
    int want = (int)(cnt * 10000 % 1000000007LL);
    int got = T::sumSubarrayMins(a);
    if (got != want) { printf("Code03 FAIL big-equal got=%d want=%d\n", got, want); exit(1); }
    printf("Code03 ok\n");
}

// ---------------- Code04 暴力 ----------------
static int bruteLargestRectangleArea(const vector<int> &h) {
    int n = (int)h.size();
    long long ans = 0;
    for (int l = 0; l < n; l++) {
        int mn = INT_MAX;
        for (int r = l; r < n; r++) {
            mn = min(mn, h[r]);
            ans = max(ans, (long long)mn * (r - l + 1));
        }
    }
    return (int)ans;
}

static void testCode04() {
    using T = Code04_LargestRectangleInHistogram;
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 60);
        vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = rnd(0, 10);   // 含 0 与大量相等
        int got = T::largestRectangleArea(h);
        int want = bruteLargestRectangleArea(h);
        if (got != want) {
            printf("Code04 FAIL n=%d got=%d want=%d\n", n, got, want);
            for (int x : h) printf("%d ", x);
            printf("\n");
            exit(1);
        }
    }
    // 边界：n = MAXN-1，全 10000 -> 1e4 * (1e5-1)
    int n = T::MAXN - 1;
    vector<int> h(n, 10000);
    int got = T::largestRectangleArea(h);
    long long want = (long long)10000 * n;
    if (got != (int)want) { printf("Code04 FAIL big got=%d want=%lld\n", got, want); exit(1); }
    printf("Code04 ok\n");
}

// ---------------- Code05 暴力 ----------------
// 枚举所有矩形，检查是否全 1
static int bruteMaximalRectangle(const vector<vector<char>> &g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int ans = 0;
    for (int r1 = 0; r1 < n; r1++)
        for (int r2 = r1; r2 < n; r2++)
            for (int c1 = 0; c1 < m; c1++)
                for (int c2 = c1; c2 < m; c2++) {
                    bool ok = true;
                    for (int i = r1; i <= r2 && ok; i++)
                        for (int j = c1; j <= c2 && ok; j++)
                            if (g[i][j] == '0') ok = false;
                    if (ok) ans = max(ans, (r2 - r1 + 1) * (c2 - c1 + 1));
                }
    return ans;
}

static void testCode05() {
    using T = Code05_MaximalRectangle;
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 7), m = rnd(1, 7);
        vector<vector<char>> g(n, vector<char>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1) ? '1' : '0';
        int got = T::maximalRectangle(g);
        int want = bruteMaximalRectangle(g);
        if (got != want) {
            printf("Code05 FAIL n=%d m=%d got=%d want=%d\n", n, m, got, want);
            for (auto &row : g) { for (char c : row) printf("%c", c); printf("\n"); }
            exit(1);
        }
    }
    // 边界：200x200 全 1 -> 40000
    int n = T::MAXN - 1, m = T::MAXN - 1;
    vector<vector<char>> g(n, vector<char>(m, '1'));
    int got = T::maximalRectangle(g);
    if (got != n * m) { printf("Code05 FAIL big-all-one got=%d want=%d\n", got, n * m); exit(1); }
    // 边界：只有最后一行全 1 -> m
    g.assign(n, vector<char>(m, '0'));
    for (int j = 0; j < m; j++) g[n - 1][j] = '1';
    got = T::maximalRectangle(g);
    if (got != m) { printf("Code05 FAIL big-last-row got=%d want=%d\n", got, m); exit(1); }
    printf("Code05 ok\n");
}

// ---------------- Code06 对拍 ----------------
// 注意：Code06 的算法写在 main 里，NO_MAIN 之后无法直接调用，
// 因此这里按原 main 的 12 行循环原样复制一份（逻辑完全一致），再用暴力对拍。
static vector<int> luoguSolve(const vector<int> &origin) {
    int n = (int)origin.size() - 1;   // origin 是 1 基
    vector<int> arr(origin);
    vector<int> stk(n + 1);
    int r = 0;
    for (int i = 1; i <= n; i++) {
        while (r > 0 && arr[stk[r - 1]] < arr[i]) {
            arr[stk[--r]] = i;
        }
        stk[r++] = i;
    }
    while (r > 0) arr[stk[--r]] = 0;
    return arr;
}

static vector<int> bruteLuogu(const vector<int> &origin) {
    int n = (int)origin.size() - 1;
    vector<int> ans(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (origin[j] > origin[i]) { ans[i] = j; break; }
        }
    }
    return ans;
}

static void testCode06() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 60);
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; i++) a[i] = rnd(-2, 4);   // 小值域，含重复与负数
        if (luoguSolve(a) != bruteLuogu(a)) {
            printf("Code06 FAIL n=%d\n", n);
            for (int i = 1; i <= n; i++) printf("%d ", a[i]);
            printf("\n");
            exit(1);
        }
    }
    // 边界：n = 1e6 严格递减 -> 右边没有更大，全 0
    int n = 1000000;
    vector<int> a(n + 1, 0);
    for (int i = 1; i <= n; i++) a[i] = n - i + 1;
    vector<int> got = luoguSolve(a);
    for (int i = 1; i <= n; i++) {
        if (got[i] != 0) { printf("Code06 FAIL big-dec i=%d\n", i); exit(1); }
    }
    // 边界：严格递增 -> 答案 i+1（最后一个 0）
    for (int i = 1; i <= n; i++) a[i] = i;
    got = luoguSolve(a);
    for (int i = 1; i <= n; i++) {
        int want = (i == n) ? 0 : i + 1;
        if (got[i] != want) { printf("Code06 FAIL big-inc i=%d\n", i); exit(1); }
    }
    // 边界：全部相等 -> 全 0（严格大于才弹出）
    for (int i = 1; i <= n; i++) a[i] = 3;
    got = luoguSolve(a);
    for (int i = 1; i <= n; i++) {
        if (got[i] != 0) { printf("Code06 FAIL big-equal i=%d\n", i); exit(1); }
    }
    printf("Code06 ok\n");
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    printf("all pass\n");
    return 0;
}