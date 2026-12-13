// ============================================================
// 第 048 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：6 个 cpp 的暴力对拍 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_PrefixSumMatrix.cpp"
#include "Code02_LargestOneBorderedSquare.cpp"
#include "Code03_DiffMatrixLuogu.cpp"
#include "Code03_DiffMatrixNowcoder.cpp"
#include "Code04_StampingTheGrid.cpp"
#include "Code05_StrongestForceField.cpp"

#include <random>

static mt19937 rng(48);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// ---------------- Code01 : 二维前缀和 ----------------
static void test01() {
    // 小数据对拍
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 6), m = rnd(1, 6);
        vector<vector<int>> a(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) a[i][j] = rnd(-20, 20);
        Code01_PrefixSumMatrix::NumMatrix nm(a);
        for (int q = 0; q < 30; q++) {
            int r1 = rnd(0, n - 1), r2 = rnd(r1, n - 1);
            int c1 = rnd(0, m - 1), c2 = rnd(c1, m - 1);
            long long want = 0;
            for (int i = r1; i <= r2; i++)
                for (int j = c1; j <= c2; j++) want += a[i][j];
            int got = nm.sumRegion(r1, c1, r2, c2);
            if (got != want) {
                cout << "Code01 FAIL n=" << n << " m=" << m << " got=" << got
                     << " want=" << want << "\n";
                exit(1);
            }
        }
    }
    // 边界：200*200 全 1，整块和 = 40000，单点 = 1
    {
        int n = 200, m = 200;
        vector<vector<int>> a(n, vector<int>(m, 1));
        Code01_PrefixSumMatrix::NumMatrix nm(a);
        if (nm.sumRegion(0, 0, n - 1, m - 1) != 40000) { cout << "Code01 FAIL full\n"; exit(1); }
        if (nm.sumRegion(199, 199, 199, 199) != 1) { cout << "Code01 FAIL corner\n"; exit(1); }
        if (nm.sumRegion(5, 7, 5, 7) != 1) { cout << "Code01 FAIL single\n"; exit(1); }
    }
    cout << "Code01 ok\n";
}

// ---------------- Code02 : 边框为 1 的最大正方形 ----------------
static int brute02(const vector<vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int best = 0;
    for (int a = 0; a < n; a++)
        for (int b = 0; b < m; b++)
            for (int k = 1; a + k - 1 < n && b + k - 1 < m; k++) {
                int c = a + k - 1, d = b + k - 1;
                bool ok = true;
                for (int j = b; j <= d && ok; j++) if (!g[a][j] || !g[c][j]) ok = false;
                for (int i = a; i <= c && ok; i++) if (!g[i][b] || !g[i][d]) ok = false;
                if (ok) best = max(best, k * k);
            }
    return best;
}

static void test02() {
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 6), m = rnd(1, 6);
        vector<vector<int>> g(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1);
        int want = brute02(g);
        vector<vector<int>> cp = g;
        int got = Code02_LargestOneBorderedSquare::largest1BorderedSquare(cp);
        if (got != want) {
            cout << "Code02 FAIL n=" << n << " m=" << m << " got=" << got
                 << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界：30*30 全 1 -> 900；全 0 -> 0；只有一条对角 1 -> 1
    {
        vector<vector<int>> g(30, vector<int>(30, 1));
        if (Code02_LargestOneBorderedSquare::largest1BorderedSquare(g) != 900) {
            cout << "Code02 FAIL all1\n"; exit(1);
        }
        vector<vector<int>> z(30, vector<int>(30, 0));
        if (Code02_LargestOneBorderedSquare::largest1BorderedSquare(z) != 0) {
            cout << "Code02 FAIL all0\n"; exit(1);
        }
        vector<vector<int>> d(30, vector<int>(30, 0));
        for (int i = 0; i < 30; i++) d[i][i] = 1;
        if (Code02_LargestOneBorderedSquare::largest1BorderedSquare(d) != 1) {
            cout << "Code02 FAIL diag\n"; exit(1);
        }
        // 空心方框：200*200 只有最外圈 1 -> 40000
        vector<vector<int>> ring(200, vector<int>(200, 0));
        for (int i = 0; i < 200; i++)
            for (int j = 0; j < 200; j++)
                if (i == 0 || j == 0 || i == 199 || j == 199) ring[i][j] = 1;
        if (Code02_LargestOneBorderedSquare::largest1BorderedSquare(ring) != 40000) {
            cout << "Code02 FAIL ring\n"; exit(1);
        }
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03 洛谷 : 二维差分（加 1） ----------------
static void test03Luogu() {
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 8), q = rnd(0, 8);
        vector<vector<int>> ops(q, vector<int>(4));
        vector<vector<int>> want(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < q; i++) {
            int a = rnd(1, n), c = rnd(1, n);
            if (a > c) swap(a, c);
            int b = rnd(1, n), d = rnd(1, n);
            if (b > d) swap(b, d);
            ops[i] = {a, b, c, d};
            for (int x = a; x <= c; x++)
                for (int y = b; y <= d; y++) want[x][y]++;
        }
        Code03_DiffMatrixLuogu::n = n;
        Code03_DiffMatrixLuogu::clear();
        for (auto& o : ops) Code03_DiffMatrixLuogu::add(o[0], o[1], o[2], o[3], 1);
        Code03_DiffMatrixLuogu::build();
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (Code03_DiffMatrixLuogu::diff[i][j] != want[i][j]) {
                    cout << "Code03Luogu FAIL n=" << n << " at " << i << "," << j
                         << " got=" << Code03_DiffMatrixLuogu::diff[i][j]
                         << " want=" << want[i][j] << "\n";
                    exit(1);
                }
        Code03_DiffMatrixLuogu::clear();
    }
    // 边界：n = 1000，q = 100000 次整块 +1 -> 每格都是 100000
    {
        int n = 1000, q = 100000;
        Code03_DiffMatrixLuogu::n = n;
        Code03_DiffMatrixLuogu::clear();
        for (int i = 0; i < q; i++) Code03_DiffMatrixLuogu::add(1, 1, n, n, 1);
        Code03_DiffMatrixLuogu::build();
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (Code03_DiffMatrixLuogu::diff[i][j] != q) {
                    cout << "Code03Luogu FAIL big at " << i << "," << j << "\n"; exit(1);
                }
        Code03_DiffMatrixLuogu::clear();
    }
    cout << "Code03Luogu ok\n";
}

// ---------------- Code03 牛客 : 二维差分（带初值、带权） ----------------
static void test03Nowcoder() {
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 6), m = rnd(1, 6), q = rnd(0, 6);
        vector<vector<long long>> want(n + 1, vector<long long>(m + 1, 0));
        vector<vector<long long>> init(n + 1, vector<long long>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) init[i][j] = rnd(-20, 20);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) want[i][j] = init[i][j];
        vector<vector<long long>> ops(q, vector<long long>(5));
        for (int i = 0; i < q; i++) {
            int a = rnd(1, n), c = rnd(1, n);
            if (a > c) swap(a, c);
            int b = rnd(1, m), d = rnd(1, m);
            if (b > d) swap(b, d);
            long long k = rnd(-20, 20);
            ops[i] = {a, b, c, d, k};
            for (int x = a; x <= c; x++)
                for (int y = b; y <= d; y++) want[x][y] += k;
        }
        Code03_DiffMatrixNowcoder::n = n;
        Code03_DiffMatrixNowcoder::m = m;
        Code03_DiffMatrixNowcoder::clear();
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                Code03_DiffMatrixNowcoder::add(i, j, i, j, init[i][j]);
        for (auto& o : ops)
            Code03_DiffMatrixNowcoder::add((int)o[0], (int)o[1], (int)o[2], (int)o[3], o[4]);
        Code03_DiffMatrixNowcoder::build();
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                if (Code03_DiffMatrixNowcoder::diff[i][j] != want[i][j]) {
                    cout << "Code03Nowcoder FAIL at " << i << "," << j
                         << " got=" << Code03_DiffMatrixNowcoder::diff[i][j]
                         << " want=" << want[i][j] << "\n";
                    exit(1);
                }
        Code03_DiffMatrixNowcoder::clear();
    }
    // 边界：1000*1000，1000 次整块 +1e9 -> 每格 1e12（long long 不溢出）
    {
        int n = 1000, m = 1000, q = 1000;
        Code03_DiffMatrixNowcoder::n = n;
        Code03_DiffMatrixNowcoder::m = m;
        Code03_DiffMatrixNowcoder::clear();
        for (int i = 0; i < q; i++)
            Code03_DiffMatrixNowcoder::add(1, 1, n, m, 1000000000LL);
        Code03_DiffMatrixNowcoder::build();
        long long expect = 1000000000LL * q;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                if (Code03_DiffMatrixNowcoder::diff[i][j] != expect) {
                    cout << "Code03Nowcoder FAIL big at " << i << "," << j << "\n"; exit(1);
                }
        Code03_DiffMatrixNowcoder::clear();
    }
    cout << "Code03Nowcoder ok\n";
}

// ---------------- Code04 : 用邮票贴满网格图 ----------------
static bool brute04(const vector<vector<int>>& grid, int h, int w) {
    int n = (int)grid.size(), m = (int)grid[0].size();
    vector<vector<int>> cov(n, vector<int>(m, 0));
    for (int a = 0; a + h - 1 < n; a++) {
        for (int b = 0; b + w - 1 < m; b++) {
            bool clean = true;
            for (int i = a; i < a + h && clean; i++)
                for (int j = b; j < b + w && clean; j++)
                    if (grid[i][j]) clean = false;
            if (clean)
                for (int i = a; i < a + h; i++)
                    for (int j = b; j < b + w; j++) cov[i][j] = 1;
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (!grid[i][j] && !cov[i][j]) return false;
    return true;
}

static void test04() {
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 5), m = rnd(1, 5);
        vector<vector<int>> g(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1);
        int h = rnd(1, 5), w = rnd(1, 5);
        bool want = brute04(g, h, w);
        vector<vector<int>> cp = g;
        bool got = Code04_StampingTheGrid::possibleToStamp(cp, h, w);
        if (got != want) {
            cout << "Code04 FAIL n=" << n << " m=" << m << " h=" << h << " w=" << w
                 << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界
    {
        int n = 100, m = 100;
        vector<vector<int>> g(n, vector<int>(m, 0));
        // 1*1 邮票铺满全 0 网格 -> true
        if (!Code04_StampingTheGrid::possibleToStamp(g, 1, 1)) { cout << "Code04 FAIL 1x1\n"; exit(1); }
        // 50*50 邮票一次贴满 -> true
        if (!Code04_StampingTheGrid::possibleToStamp(g, 50, 50)) { cout << "Code04 FAIL 50x50\n"; exit(1); }
        // 整块全 0，但邮票比网格大 -> 覆盖不了任何格子 -> false
        if (Code04_StampingTheGrid::possibleToStamp(g, 101, 101)) { cout << "Code04 FAIL toobig\n"; exit(1); }
        // 中间放一个 1，99*99 就贴不了，且角落留缝 -> false
        vector<vector<int>> g2(n, vector<int>(m, 0));
        g2[50][50] = 1;
        if (Code04_StampingTheGrid::possibleToStamp(g2, 100, 100)) { cout << "Code04 FAIL hole\n"; exit(1); }
        // 全是 1 -> 没有洞要覆盖 -> true
        vector<vector<int>> g3(n, vector<int>(m, 1));
        if (!Code04_StampingTheGrid::possibleToStamp(g3, 50, 50)) { cout << "Code04 FAIL all1\n"; exit(1); }
    }
    cout << "Code04 ok\n";
}

// ---------------- Code05 : 最强祝福力场 ----------------
static int brute05(const vector<vector<int>>& f) {
    int n = (int)f.size();
    vector<long long> cand;
    for (int i = 0; i < n; i++) {
        long long x = f[i][0], y = f[i][1], r = f[i][2];
        cand.push_back((x << 1) - r);
        cand.push_back((x << 1) + r);
        cand.push_back((y << 1) - r);
        cand.push_back((y << 1) + r);
    }
    int best = 0;
    for (long long X : cand) {
        for (long long Y : cand) {
            int cnt = 0;
            for (int i = 0; i < n; i++) {
                long long x = f[i][0], y = f[i][1], r = f[i][2];
                if (llabs(X - (x << 1)) <= r && llabs(Y - (y << 1)) <= r) cnt++;
            }
            best = max(best, cnt);
        }
    }
    return best;
}

static void test05() {
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 6);
        vector<vector<int>> f(n, vector<int>(3));
        for (int i = 0; i < n; i++) {
            f[i][0] = rnd(-10, 10);
            f[i][1] = rnd(-10, 10);
            f[i][2] = rnd(1, 12);
        }
        int want = brute05(f);
        vector<vector<int>> cp = f;
        int got = Code05_StrongestForceField::fieldOfGreatestBlessing(cp);
        if (got != want) {
            cout << "Code05 FAIL n=" << n << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界：坐标取到 1e9，边长 1e9，不溢出；6 个力场完全重叠 -> 6
    {
        vector<vector<int>> f = {
            {1000000000, 1000000000, 1000000000},
            {-1000000000, -1000000000, 1000000000},
            {0, 0, 1000000000},
            {0, 0, 1000000000},
            {0, 0, 1000000000},
            {0, 0, 1000000000}};
        int got = Code05_StrongestForceField::fieldOfGreatestBlessing(f);
        int want = brute05(f);
        if (got != want || got != 5) {
            cout << "Code05 FAIL big got=" << got << " want=" << want << "\n"; exit(1);
        }
        // 200 个力场，全部重叠 -> 200
        vector<vector<int>> g(200, vector<int>(3, 5));
        for (auto& v : g) v[2] = 7;
        if (Code05_StrongestForceField::fieldOfGreatestBlessing(g) != 200) {
            cout << "Code05 FAIL 200\n"; exit(1);
        }
    }
    cout << "Code05 ok\n";
}

int main() {
    test01();
    test02();
    test03Luogu();
    test03Nowcoder();
    test04();
    test05();
    cout << "all pass\n";
    return 0;
}