// ============================================================
// 第 108 集 测试：暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe   期望输出最后一行 all pass
// ============================================================
#define NO_MAIN
#include "Code01_IndexTreeSingleAddIntervalQuery.cpp"
#include "Code02_IndexTreeIntervalAddSingleQuery.cpp"
#include "Code03_IndexTreeIntervalAddIntervalQuery.cpp"
#include "Code04_TwoDimensionSingleAddIntervalQuery.cpp"
#include "Code05_TwoDimensionIntervalAddIntervalQuery1.cpp"
#include "Code05_TwoDimensionIntervalAddIntervalQuery2.cpp"

static mt19937 rng(20241211u);

static int rnd(int l, int r) {
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

static long long checks = 0;

#define CHECK(cond, msg)                                              \
    do {                                                              \
        if (!(cond)) {                                                \
            cerr << "FAIL: " << msg << " at line " << __LINE__ << '\n'; \
            exit(1);                                                  \
        }                                                             \
        ++checks;                                                     \
    } while (0)

// ---------------- Code01：单点加 + 范围查询 ----------------
static void test01() {
    using T = Code01_IndexTreeSingleAddIntervalQuery;
    for (int it = 0; it < 300; ++it) {
        memset(T::tree, 0, sizeof(T::tree));
        int n = rnd(1, 60);
        T::n = n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int v = rnd(-100, 100);
            a[i] = v;
            T::add(i, v);
        }
        for (int q = 0; q < 100; ++q) {
            if (rnd(0, 1) == 0) {
                int i = rnd(1, n), v = rnd(-100, 100);
                a[i] += v;
                T::add(i, v);
            } else {
                int l = rnd(1, n), r = rnd(1, n);
                if (l > r) swap(l, r);
                long long want = 0;
                for (int k = l; k <= r; ++k) want += a[k];
                CHECK(T::range(l, r) == (int)want, "Code01 range");
            }
        }
    }
    // 最大边界：n = 500000，每个位置 +1，整体和 = n
    memset(T::tree, 0, sizeof(T::tree));
    const int N = 500000;
    T::n = N;
    for (int i = 1; i <= N; ++i) T::add(i, 1);
    CHECK(T::range(1, N) == N, "Code01 max n sum");
    CHECK(T::range(1, 1) == 1, "Code01 max n left");
    CHECK(T::range(N, N) == 1, "Code01 max n right");
    CHECK(T::sum(N) == N, "Code01 max n prefix");
}

// ---------------- Code02：范围加 + 单点查询（维护差分） ----------------
static void test02() {
    using T = Code02_IndexTreeIntervalAddSingleQuery;
    for (int it = 0; it < 300; ++it) {
        memset(T::tree, 0, sizeof(T::tree));
        int n = rnd(1, 60);
        T::n = n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int v = rnd(-100, 100);
            a[i] = v;
            T::add(i, v);
            T::add(i + 1, -v);
        }
        for (int q = 0; q < 100; ++q) {
            if (rnd(0, 1) == 0) {
                int l = rnd(1, n), r = rnd(1, n);
                if (l > r) swap(l, r);
                int v = rnd(-100, 100);
                for (int k = l; k <= r; ++k) a[k] += v;
                T::add(l, v);
                T::add(r + 1, -v);
            } else {
                int idx = rnd(1, n);
                CHECK(T::sum(idx) == a[idx], "Code02 point query");
            }
        }
    }
    // 最大边界：n = 500000，全部 +1，查询末位 = 1
    memset(T::tree, 0, sizeof(T::tree));
    const int N = 500000;
    T::n = N;
    T::add(1, 1);
    T::add(N + 1, -1);
    CHECK(T::sum(1) == 1, "Code02 max n left");
    CHECK(T::sum(N) == 1, "Code02 max n right");
    CHECK(T::sum(N / 2) == 1, "Code02 max n mid");
}

// ---------------- Code03：范围加 + 范围查询（差分双数组） ----------------
static void test03() {
    using T = Code03_IndexTreeIntervalAddIntervalQuery;
    for (int it = 0; it < 200; ++it) {
        memset(T::info1, 0, sizeof(T::info1));
        memset(T::info2, 0, sizeof(T::info2));
        int n = rnd(1, 80);
        T::n = n;
        vector<long long> a(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            long long v = rnd(-1000, 1000);
            a[i] = v;
            T::add(i, i, v);
        }
        for (int q = 0; q < 120; ++q) {
            if (rnd(0, 1) == 0) {
                int l = rnd(1, n), r = rnd(1, n);
                if (l > r) swap(l, r);
                long long v = rnd(-1000, 1000);
                for (int k = l; k <= r; ++k) a[k] += v;
                T::add(l, r, v);
            } else {
                int l = rnd(1, n), r = rnd(1, n);
                if (l > r) swap(l, r);
                long long want = 0;
                for (int k = l; k <= r; ++k) want += a[k];
                CHECK(T::range(l, r) == want, "Code03 range");
            }
        }
    }
    // 最大边界：n = 100000，每个 1e9，全区间和 = 1e14（验证 long long 没溢出）
    memset(T::info1, 0, sizeof(T::info1));
    memset(T::info2, 0, sizeof(T::info2));
    const int N = 100000;
    T::n = N;
    for (int i = 1; i <= N; ++i) T::add(i, i, 1000000000LL);
    CHECK(T::range(1, N) == 100000000000000LL, "Code03 max n sum");
    T::add(1, N, 1000000000LL);
    CHECK(T::range(1, N) == 200000000000000LL, "Code03 max n after add");
    CHECK(T::range(N, N) == 2000000000LL, "Code03 max n tail");
}

// ---------------- Code04：二维单点改 + 子矩阵和 ----------------
static void test04() {
    using T = Code04_TwoDimensionSingleAddIntervalQuery;
    for (int it = 0; it < 200; ++it) {
        int n = rnd(1, 12), m = rnd(1, 12);
        vector<vector<int>> mat(n, vector<int>(m));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) mat[i][j] = rnd(-50, 50);
        T::NumMatrix nm(mat);
        for (int q = 0; q < 100; ++q) {
            if (rnd(0, 1) == 0) {
                int x = rnd(0, n - 1), y = rnd(0, m - 1), v = rnd(-50, 50);
                mat[x][y] = v;
                nm.update(x, y, v);
            } else {
                int a = rnd(0, n - 1), c = rnd(0, n - 1);
                int b = rnd(0, m - 1), d = rnd(0, m - 1);
                if (a > c) swap(a, c);
                if (b > d) swap(b, d);
                long long want = 0;
                for (int i = a; i <= c; ++i)
                    for (int j = b; j <= d; ++j) want += mat[i][j];
                CHECK(nm.sumRegion(a, b, c, d) == (int)want, "Code04 sumRegion");
            }
        }
    }
}

// ---------------- Code05：二维范围加 + 二维范围和（两版交叉验证） ----------------
template <typename T>
static void clear05(int n, int m) {
    for (int i = 0; i <= n; ++i) {
        memset(T::info1[i], 0, sizeof(int) * (m + 1));
        memset(T::info2[i], 0, sizeof(int) * (m + 1));
        memset(T::info3[i], 0, sizeof(int) * (m + 1));
        memset(T::info4[i], 0, sizeof(int) * (m + 1));
    }
}

static void test05() {
    using T1 = Code05_TwoDimensionIntervalAddIntervalQuery1;
    using T2 = Code05_TwoDimensionIntervalAddIntervalQuery2;
    for (int it = 0; it < 150; ++it) {
        int n = rnd(1, 10), m = rnd(1, 10);
        T1::n = T2::n = n;
        T1::m = T2::m = m;
        clear05<T1>(n, m);
        clear05<T2>(n, m);
        vector<vector<int>> mat(n + 1, vector<int>(m + 1, 0));
        for (int q = 0; q < 80; ++q) {
            if (rnd(0, 1) == 0) {
                int a = rnd(1, n), c = rnd(1, n);
                int b = rnd(1, m), d = rnd(1, m);
                if (a > c) swap(a, c);
                if (b > d) swap(b, d);
                int v = rnd(-20, 20);
                for (int i = a; i <= c; ++i)
                    for (int j = b; j <= d; ++j) mat[i][j] += v;
                T1::add(a, b, c, d, v);
                T2::add(a, b, c, d, v);
            } else {
                int a = rnd(1, n), c = rnd(1, n);
                int b = rnd(1, m), d = rnd(1, m);
                if (a > c) swap(a, c);
                if (b > d) swap(b, d);
                long long want = 0;
                for (int i = a; i <= c; ++i)
                    for (int j = b; j <= d; ++j) want += mat[i][j];
                int r1 = T1::range(a, b, c, d);
                int r2 = T2::range(a, b, c, d);
                CHECK(r1 == (int)want, "Code05_1 range");
                CHECK(r2 == (int)want, "Code05_2 range");
                CHECK(r1 == r2, "Code05 两版不一致");
            }
        }
    }
    // 最大边界：n = m = 2048，整块 +1，全图和 = 2048*2048
    const int N = 2048;
    T1::n = T2::n = N;
    T1::m = T2::m = N;
    clear05<T1>(N, N);
    clear05<T2>(N, N);
    T1::add(1, 1, N, N, 1);
    T2::add(1, 1, N, N, 1);
    const int want = N * N;
    CHECK(T1::range(1, 1, N, N) == want, "Code05_1 max n");
    CHECK(T2::range(1, 1, N, N) == want, "Code05_2 max n");
    CHECK(T1::range(N, N, N, N) == 1, "Code05_1 max corner");
    CHECK(T2::range(N, N, N, N) == 1, "Code05_2 max corner");
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    cout << "checks = " << checks << '\n';
    cout << "all pass\n";
    return 0;
}