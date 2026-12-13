// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  tests.cpp
// 对拍思路：
//   1) 每道题都写一份「与轮廓线无关」的暴力实现做标准答案：
//      - 种草：枚举 2^(n*m) 个摆放集合，逐个检查不相邻；
//      - 贴瓷砖：从左上第一个空格开始，尝试竖放/横放，数铺满的方法；
//      - 染色：只枚举中间 1~n-2 行（首末行给定），逐格染色检查相邻不同；
//      - 国王：枚举 2^(n*n) 个集合，检查 8 邻域内没有第二个国王。
//   2) 同一题的多个版本互为对照（递归版 vs 空间压缩版），小数据两者都要等于暴力；
//   3) 最大数据边界：n=m=12 的种草、11*11 的贴瓷砖、k=2 且 n=1e7/m=1e5 的染色、
//      n=9 的国王，检查不越界、不崩、版本间答案一致，并核对几个已知定值
//      （1*12 独立集 = 377、6*6 瓷砖 = 6728、8*8 瓷砖 = 12988816、
//        n=9 只放 1 个国王 = 81）。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
//       （递归深度不大，本集不需要加大栈）
// 运行：.\tests.exe   必须打印 all pass
// ============================================================
#define NO_MAIN

#include "Code01_CornFields1.cpp"
#include "Code01_CornFields2.cpp"
#include "Code01_CornFields3.cpp"
#include "Code02_PavingTile1.cpp"
#include "Code02_PavingTile2.cpp"
#include "Code03_AdjacentDifferent1.cpp"
#include "Code03_AdjacentDifferent2.cpp"
#include "Code04_KingsFighting1.cpp"
#include "Code04_KingsFighting2.cpp"

static mt19937_64 rng(20241211ULL);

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

static void checkEq(long long got, long long want, const string& msg) {
    if (got != want) {
        ++failCount;
        cout << "[FAIL] " << msg << "  got=" << got << " want=" << want << '\n';
    }
}

// ------------------------------------------------------------
// 一、种草的方法数：暴力枚举 2^(n*m)
// ------------------------------------------------------------
static long long bruteCornFields(const vector<vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int total = n * m;
    long long ans = 0;
    for (int mask = 0; mask < (1 << total); mask++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            for (int j = 0; j < m && ok; j++) {
                if (!((mask >> (i * m + j)) & 1)) {
                    continue;
                }
                if (g[i][j] == 0) { // 不能种的地方种了
                    ok = false;
                    break;
                }
                if (i + 1 < n && ((mask >> ((i + 1) * m + j)) & 1)) ok = false;
                if (j + 1 < m && ((mask >> (i * m + j + 1)) & 1)) ok = false;
            }
        }
        if (ok) {
            ans++;
        }
    }
    return ans % 100000000;
}

static int runCorn(int which, const vector<vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int maxs = 1 << m;
    if (which == 1) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) Code01_CornFields1::grid[i][j] = g[i][j];
        Code01_CornFields1::n = n;
        Code01_CornFields1::m = m;
        Code01_CornFields1::maxs = maxs;
        return Code01_CornFields1::compute();
    }
    if (which == 2) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) Code01_CornFields2::grid[i][j] = g[i][j];
        Code01_CornFields2::n = n;
        Code01_CornFields2::m = m;
        Code01_CornFields2::maxs = maxs;
        return Code01_CornFields2::compute();
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) Code01_CornFields3::grid[i][j] = g[i][j];
    Code01_CornFields3::n = n;
    Code01_CornFields3::m = m;
    Code01_CornFields3::maxs = maxs;
    return Code01_CornFields3::compute();
}

static void testCornFields() {
    cout << "[1/4] 种草的方法数 ...\n";
    // 1.1 小数据暴力对拍
    for (int t = 0; t < 80; t++) {
        int n = rndInt(1, 4), m = rndInt(1, 4);
        if (n * m > 12) {
            continue;
        }
        vector<vector<int>> g(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rndInt(0, 1);
        long long want = bruteCornFields(g);
        checkEq(runCorn(1, g), want, "CornFields1 暴力对拍 n=" + to_string(n) + " m=" + to_string(m));
        checkEq(runCorn(2, g), want, "CornFields2 暴力对拍 n=" + to_string(n) + " m=" + to_string(m));
        checkEq(runCorn(3, g), want, "CornFields3 暴力对拍 n=" + to_string(n) + " m=" + to_string(m));
    }
    // 1.2 全 1 的矩形：跨版本互相对照
    for (int t = 0; t < 20; t++) {
        int n = rndInt(1, 4), m = rndInt(1, 4);
        vector<vector<int>> g(n, vector<int>(m, 1));
        long long want = bruteCornFields(g);
        checkEq(runCorn(1, g), want, "CornFields1 全1 n=" + to_string(n) + " m=" + to_string(m));
        checkEq(runCorn(2, g), want, "CornFields2 全1 n=" + to_string(n) + " m=" + to_string(m));
        checkEq(runCorn(3, g), want, "CornFields3 全1 n=" + to_string(n) + " m=" + to_string(m));
    }
    // 1.3 一维退化：1*m 的独立集是斐波那契数，1*12 -> Fib(14)=377
    {
        vector<vector<int>> g1(1, vector<int>(12, 1));
        checkEq(runCorn(1, g1), 377, "CornFields1 1*12 全1 应为 377");
        checkEq(runCorn(2, g1), 377, "CornFields2 1*12 全1 应为 377");
        checkEq(runCorn(3, g1), 377, "CornFields3 1*12 全1 应为 377");
        vector<vector<int>> g2(12, vector<int>(1, 1));
        checkEq(runCorn(1, g2), 377, "CornFields1 12*1 全1 应为 377");
        checkEq(runCorn(2, g2), 377, "CornFields2 12*1 全1 应为 377");
        checkEq(runCorn(3, g2), 377, "CornFields3 12*1 全1 应为 377");
        // 全 0 网格只能一棵都不种
        vector<vector<int>> g3(3, vector<int>(3, 0));
        checkEq(runCorn(2, g3), 1, "CornFields2 全0 应为 1");
        checkEq(runCorn(3, g3), 1, "CornFields3 全0 应为 1");
    }
    // 1.4 大数据：10*10 三个版本一致；12*12 两个快速版本一致
    {
        vector<vector<int>> g(10, vector<int>(10, 1));
        long long a = runCorn(1, g), b = runCorn(2, g), c = runCorn(3, g);
        checkEq(a, b, "CornFields 10*10 全1: 版本1 vs 版本2");
        checkEq(b, c, "CornFields 10*10 全1: 版本2 vs 版本3");
        vector<vector<int>> g2(12, vector<int>(12, 1));
        long long d = runCorn(2, g2), e = runCorn(3, g2);
        checkEq(d, e, "CornFields 12*12 全1: 版本2 vs 版本3");
    }
    // 1.5 随机大网格（12*12）跨版本对照，顺带压边界
    for (int t = 0; t < 5; t++) {
        int n = rndInt(10, 12), m = rndInt(10, 12);
        vector<vector<int>> g(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rndInt(0, 1);
        checkEq(runCorn(2, g), runCorn(3, g),
                "CornFields 随机大网格 n=" + to_string(n) + " m=" + to_string(m));
    }
}

// ------------------------------------------------------------
// 二、贴瓷砖的方法数：从第一个空格开始枚举摆放
// ------------------------------------------------------------
static long long brutePavingTile(int n, int m) {
    vector<char> used(n * m, 0);
    function<long long(int)> dfs = [&](int pos) {
        while (pos < n * m && used[pos]) {
            pos++;
        }
        if (pos == n * m) {
            return 1LL;
        }
        int r = pos / m, c = pos % m;
        long long res = 0;
        used[pos] = 1;
        if (r + 1 < n && !used[pos + m]) { // 竖放
            used[pos + m] = 1;
            res += dfs(pos + 1);
            used[pos + m] = 0;
        }
        if (c + 1 < m && !used[pos + 1]) { // 横放
            used[pos + 1] = 1;
            res += dfs(pos + 1);
            used[pos + 1] = 0;
        }
        used[pos] = 0;
        return res;
    };
    return dfs(0);
}

static long long runPaving(int which, int n, int m) {
    int maxs = 1 << m;
    if (which == 1) {
        Code02_PavingTile1::n = n;
        Code02_PavingTile1::m = m;
        Code02_PavingTile1::maxs = maxs;
        return Code02_PavingTile1::compute();
    }
    Code02_PavingTile2::n = n;
    Code02_PavingTile2::m = m;
    Code02_PavingTile2::maxs = maxs;
    return Code02_PavingTile2::compute();
}

static void testPavingTile() {
    cout << "[2/4] 贴瓷砖的方法数 ...\n";
    // 2.1 小数据暴力对拍（n*m <= 20）
    for (int n = 1; n <= 5; n++) {
        for (int m = 1; m <= 5; m++) {
            if (n * m > 20) {
                continue;
            }
            long long want = brutePavingTile(n, m);
            checkEq(runPaving(1, n, m), want, "PavingTile1 暴力对拍 " + to_string(n) + "*" + to_string(m));
            checkEq(runPaving(2, n, m), want, "PavingTile2 暴力对拍 " + to_string(n) + "*" + to_string(m));
        }
    }
    // 2.2 已知定值：6*6 = 6728，8*8 = 12988816
    checkEq(runPaving(1, 6, 6), 6728, "PavingTile1 6*6 应为 6728");
    checkEq(runPaving(2, 6, 6), 6728, "PavingTile2 6*6 应为 6728");
    checkEq(runPaving(1, 8, 8), 12988816LL, "PavingTile1 8*8 应为 12988816");
    checkEq(runPaving(2, 8, 8), 12988816LL, "PavingTile2 8*8 应为 12988816");
    // 2.3 边界：奇数面积铺不满；11*10 与 10*11 对称
    {
        long long a = runPaving(1, 11, 11), b = runPaving(2, 11, 11);
        checkEq(a, 0, "PavingTile1 11*11 奇数面积应为 0");
        checkEq(b, 0, "PavingTile2 11*11 奇数面积应为 0");
        long long c = runPaving(1, 11, 10), d = runPaving(2, 11, 10);
        long long e = runPaving(1, 10, 11), f = runPaving(2, 10, 11);
        checkEq(c, d, "PavingTile 11*10: 版本1 vs 版本2");
        checkEq(e, f, "PavingTile 10*11: 版本1 vs 版本2");
        checkEq(c, e, "PavingTile 11*10 vs 10*11 应对称相等");
        checkTrue(c > 0, "PavingTile 11*10 应有解");
    }
    // 2.4 2*11 是斐波那契：2*n 的铺法 = Fib(n+1)，2*11 = Fib(12) = 144
    checkEq(runPaving(1, 2, 11), 144, "PavingTile1 2*11 应为 144");
    checkEq(runPaving(2, 2, 11), 144, "PavingTile2 2*11 应为 144");
}

// ------------------------------------------------------------
// 三、相邻不同色的染色：只枚举中间行
// ------------------------------------------------------------
static long long bruteAdjacent(int n, int m, int k, const vector<int>& start, const vector<int>& end) {
    if (n <= 2) {
        for (int j = 0; j < m; j++) {
            if (start[j] == end[j]) {
                return 0;
            }
        }
        return 1;
    }
    vector<vector<int>> col(n, vector<int>(m, 0));
    for (int j = 0; j < m; j++) {
        col[0][j] = start[j];
        col[n - 1][j] = end[j];
    }
    long long cnt = 0;
    function<void(int, int)> dfs = [&](int r, int c) {
        if (r == n - 1) {
            for (int j = 0; j < m; j++) {
                if (col[n - 2][j] == end[j]) {
                    return;
                }
            }
            cnt++;
            return;
        }
        if (c == m) {
            for (int j = 0; j < m; j++) {
                if (col[r][j] == col[r - 1][j]) {
                    return;
                }
            }
            dfs(r + 1, 0);
            return;
        }
        for (int x = 0; x < k; x++) {
            if (c > 0 && col[r][c - 1] == x) {
                continue;
            }
            if (col[r - 1][c] == x) {
                continue;
            }
            col[r][c] = x;
            dfs(r, c + 1);
        }
    };
    dfs(1, 0);
    return cnt % 376544743;
}

// 随机生成一行合法的颜色（相邻不同）
static vector<int> randRow(int m, int k) {
    vector<int> row(m, 0);
    for (int j = 0; j < m; j++) {
        int x = rndInt(0, k - 1);
        while (j > 0 && x == row[j - 1]) {
            x = rndInt(0, k - 1);
        }
        row[j] = x;
    }
    return row;
}

static long long runAdjacent(int which, int n, int m, int k, const vector<int>& start, const vector<int>& end) {
    // k == 2 时 m 可能是 1e5，1 << (m << 1) 是移位溢出，只在 k >= 3 时算 maxs
    int maxs = k == 2 ? 0 : (1 << (m << 1));
    if (which == 1) {
        for (int j = 0; j < m; j++) {
            Code03_AdjacentDifferent1::start[j] = start[j];
            Code03_AdjacentDifferent1::end[j] = end[j];
        }
        Code03_AdjacentDifferent1::n = n;
        Code03_AdjacentDifferent1::m = m;
        Code03_AdjacentDifferent1::k = k;
        Code03_AdjacentDifferent1::maxs = maxs;
        if (k == 2) {
            return Code03_AdjacentDifferent1::special();
        }
        return Code03_AdjacentDifferent1::compute();
    }
    for (int j = 0; j < m; j++) {
        Code03_AdjacentDifferent2::start[j] = start[j];
        Code03_AdjacentDifferent2::end[j] = end[j];
    }
    Code03_AdjacentDifferent2::n = n;
    Code03_AdjacentDifferent2::m = m;
    Code03_AdjacentDifferent2::k = k;
    Code03_AdjacentDifferent2::maxs = maxs;
    if (k == 2) {
        return Code03_AdjacentDifferent2::special();
    }
    return Code03_AdjacentDifferent2::compute();
}

static void testAdjacentDifferent() {
    cout << "[3/4] 相邻不同色的染色 ...\n";
    // 3.1 小数据暴力对拍：中间格子数 (n-2)*m <= 8
    for (int k = 2; k <= 4; k++) {
        for (int n = 2; n <= 7; n++) {
            for (int m = 1; m <= 3; m++) {
                if ((n - 2) * m > 8) {
                    continue;
                }
                for (int t = 0; t < 6; t++) {
                    vector<int> start = randRow(m, k);
                    vector<int> end = randRow(m, k);
                    long long want = bruteAdjacent(n, m, k, start, end);
                    checkEq(runAdjacent(1, n, m, k, start, end), want,
                            "Adjacent1 暴力对拍 k=" + to_string(k) + " n=" + to_string(n) +
                                " m=" + to_string(m));
                    checkEq(runAdjacent(2, n, m, k, start, end), want,
                            "Adjacent2 暴力对拍 k=" + to_string(k) + " n=" + to_string(n) +
                                " m=" + to_string(m));
                }
            }
        }
    }
    // 3.2 n == 2 的退化情形（原 java 空间压缩版在这里有 bug，本版已修）
    for (int k = 3; k <= 4; k++) {
        for (int m = 1; m <= 4; m++) {
            vector<int> start = randRow(m, k);
            vector<int> end = randRow(m, k);
            long long want = bruteAdjacent(2, m, k, start, end);
            checkEq(runAdjacent(1, 2, m, k, start, end), want,
                    "Adjacent1 n=2 k=" + to_string(k) + " m=" + to_string(m));
            checkEq(runAdjacent(2, 2, m, k, start, end), want,
                    "Adjacent2 n=2 k=" + to_string(k) + " m=" + to_string(m));
        }
    }
    // 3.3 上下翻转不变量：answer(start,end) == answer(end,start)
    for (int t = 0; t < 6; t++) {
        int n = rndInt(4, 8), m = rndInt(2, 4), k = rndInt(3, 4);
        vector<int> start = randRow(m, k);
        vector<int> end = randRow(m, k);
        long long a = runAdjacent(1, n, m, k, start, end);
        long long b = runAdjacent(1, n, m, k, end, start);
        checkEq(a, b, "Adjacent1 首末行互换应相等 n=" + to_string(n) + " m=" + to_string(m));
        long long c = runAdjacent(2, n, m, k, start, end);
        long long d = runAdjacent(2, n, m, k, end, start);
        checkEq(c, d, "Adjacent2 首末行互换应相等 n=" + to_string(n) + " m=" + to_string(m));
        checkEq(a, c, "Adjacent 两版本一致 n=" + to_string(n) + " m=" + to_string(m));
    }
    // 3.4 k == 2 的判定：n 偶数首末行每列都不同才 1，n 奇数每列都相同才 1
    {
        int m = 5;
        vector<int> a = {0, 1, 0, 1, 0};
        vector<int> b = {1, 0, 1, 0, 1};
        checkEq(runAdjacent(1, 4, m, 2, a, b), 1, "Adjacent1 k=2 n=4 互补应为 1");
        checkEq(runAdjacent(2, 4, m, 2, a, b), 1, "Adjacent2 k=2 n=4 互补应为 1");
        checkEq(runAdjacent(1, 5, m, 2, a, a), 1, "Adjacent1 k=2 n=5 相同应为 1");
        checkEq(runAdjacent(2, 5, m, 2, a, a), 1, "Adjacent2 k=2 n=5 相同应为 1");
        checkEq(runAdjacent(1, 4, m, 2, a, a), 0, "Adjacent1 k=2 n=4 相同应为 0");
        checkEq(runAdjacent(2, 4, m, 2, a, a), 0, "Adjacent2 k=2 n=4 相同应为 0");
        checkEq(runAdjacent(1, 5, m, 2, a, b), 0, "Adjacent1 k=2 n=5 互补应为 0");
        checkEq(runAdjacent(2, 5, m, 2, a, b), 0, "Adjacent2 k=2 n=5 互补应为 0");
    }
    // 3.5 大边界：k=2 时 n 到 1e7、m 到 1e5（只走 special，不碰 dp）
    {
        int m = 100000;
        vector<int> a(m), b(m);
        for (int j = 0; j < m; j++) {
            a[j] = j & 1;
            b[j] = 1 - (j & 1);
        }
        checkEq(runAdjacent(1, 9999999, m, 2, a, b), 0, "Adjacent1 k=2 n=1e7-1(奇) 互补 应为 0");
        checkEq(runAdjacent(2, 9999999, m, 2, a, b), 0, "Adjacent2 k=2 n=1e7-1(奇) 互补 应为 0");
        checkEq(runAdjacent(1, 9999999, m, 2, a, a), 1, "Adjacent1 k=2 n=1e7-1(奇) 相同 应为 1");
        checkEq(runAdjacent(2, 9999999, m, 2, a, a), 1, "Adjacent2 k=2 n=1e7-1(奇) 相同 应为 1");
        checkEq(runAdjacent(1, 10000000, m, 2, a, b), 1, "Adjacent1 k=2 n=1e7(偶) 互补 应为 1");
        checkEq(runAdjacent(2, 10000000, m, 2, a, b), 1, "Adjacent2 k=2 n=1e7(偶) 互补 应为 1");
        checkEq(runAdjacent(1, 10000000, m, 2, a, a), 0, "Adjacent1 k=2 n=1e7(偶) 相同 应为 0");
        checkEq(runAdjacent(2, 10000000, m, 2, a, a), 0, "Adjacent2 k=2 n=1e7(偶) 相同 应为 0");
    }
    // 3.6 m=8 的宽边界：两版本对照（v1 跑到 n=40，v2 跑到 n=100）
    {
        int m = 8, k = 4;
        vector<int> start = randRow(m, k);
        vector<int> end = randRow(m, k);
        long long a = runAdjacent(1, 40, m, k, start, end);
        long long b = runAdjacent(2, 40, m, k, start, end);
        checkEq(a, b, "Adjacent 40*8 k=4 两版本一致");
        long long c = runAdjacent(2, 100, m, k, start, end);
        checkTrue(c >= 0 && c < 376544743, "Adjacent2 100*8 k=4 结果应在模内");
    }
}

// ------------------------------------------------------------
// 四、摆放国王：枚举 2^(n*n)
// ------------------------------------------------------------
static vector<long long> bruteKingsAll(int n) {
    int total = n * n;
    vector<long long> ans(total + 1, 0);
    for (int mask = 0; mask < (1 << total); mask++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            for (int j = 0; j < n && ok; j++) {
                if (!((mask >> (i * n + j)) & 1)) {
                    continue;
                }
                for (int di = -1; di <= 1 && ok; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (di == 0 && dj == 0) {
                            continue;
                        }
                        int ni = i + di, nj = j + dj;
                        if (ni < 0 || ni >= n || nj < 0 || nj >= n) {
                            continue;
                        }
                        if ((mask >> (ni * n + nj)) & 1) {
                            ok = false;
                            break;
                        }
                    }
                }
            }
        }
        if (ok) {
            ans[__builtin_popcount((unsigned)mask)]++;
        }
    }
    return ans;
}

static long long runKings(int which, int n, int kings) {
    int maxs = 1 << n;
    if (which == 1) {
        Code04_KingsFighting1::n = n;
        Code04_KingsFighting1::kings = kings;
        Code04_KingsFighting1::maxs = maxs;
        return Code04_KingsFighting1::compute();
    }
    Code04_KingsFighting2::n = n;
    Code04_KingsFighting2::kings = kings;
    Code04_KingsFighting2::maxs = maxs;
    return Code04_KingsFighting2::compute();
}

static void testKings() {
    cout << "[4/4] 摆放国王的方法数 ...\n";
    // 4.1 小数据：n = 1..4，所有 k
    for (int n = 1; n <= 4; n++) {
        vector<long long> want = bruteKingsAll(n);
        for (int k = 0; k <= n * n; k++) {
            checkEq(runKings(1, n, k), want[k],
                    "Kings1 暴力对拍 n=" + to_string(n) + " k=" + to_string(k));
            checkEq(runKings(2, n, k), want[k],
                    "Kings2 暴力对拍 n=" + to_string(n) + " k=" + to_string(k));
        }
    }
    // 4.2 n=9 边界：只放 1 个国王 = 81 种
    checkEq(runKings(1, 9, 1), 81, "Kings1 9*9 k=1 应为 81");
    checkEq(runKings(2, 9, 1), 81, "Kings2 9*9 k=1 应为 81");
    checkEq(runKings(1, 9, 0), 1, "Kings1 9*9 k=0 应为 1");
    checkEq(runKings(2, 9, 0), 1, "Kings2 9*9 k=0 应为 1");
    // 4.3 n=9 两版本对照 + 放不下时的 0
    for (int k : {5, 17, 25}) {
        checkEq(runKings(1, 9, k), runKings(2, 9, k),
                "Kings 9*9 两版本一致 k=" + to_string(k));
    }
    checkEq(runKings(1, 9, 30), 0, "Kings1 9*9 k=30 应为 0");
    checkEq(runKings(2, 9, 30), 0, "Kings2 9*9 k=30 应为 0");
    checkEq(runKings(1, 9, 81), 0, "Kings1 9*9 k=81 应为 0");
    checkEq(runKings(2, 9, 81), 0, "Kings2 9*9 k=81 应为 0");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    testCornFields();
    testPavingTile();
    testAdjacentDifferent();
    testKings();
    if (failCount == 0) {
        cout << "all pass\n";
    } else {
        cout << "FAILED: " << failCount << " 处不一致\n";
    }
    return failCount == 0 ? 0 : 1;
}