// ============================================================
// 第 130 集 tests：暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe   必须打印 all pass
// 说明：Code02 的 dp 是 4001*4001 的静态数组（约 64MB），大边界用例也在这里跑。
// ============================================================
#define NO_MAIN
#include "Code01_JumpRight.cpp"
#include "Code02_CollectDown.cpp"
#include "Code03_ChooseLimitMaximumSum.cpp"
#include "Code04_PaintingMaximumScore.cpp"
#include "Code05_MinimumTotalDistanceTraveled.cpp"
#include "Code06_SumOfTotalStrength.cpp"
#include "Code07_MaximumOrderSum.cpp"
#include "Code08_DeliveringBoxes.cpp"

#include <random>

static std::mt19937 rng(20261211u);

static int rnd(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

static int failures = 0;

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "[FAIL] " << what << "\n";
        failures++;
    }
}

// ------------------------------------------------------------
// Code01 暴力：f(i) 表示从 i 出发（arr[i] 已经拿过）还能拿到的最大分
// ------------------------------------------------------------
static int f1(int i, int n, int a, int b, const vector<int>& arr, vector<int>& memo) {
    if (memo[i] != INT_MIN) return memo[i];
    int best = INT_MIN;
    for (int d = a; d <= b; d++) {
        if (i + d > n) best = max(best, 0);
        else best = max(best, arr[i + d] + f1(i + d, n, a, b, arr, memo));
    }
    memo[i] = best;
    return best;
}

static int bruteJump(const vector<int>& arr, int n, int a, int b) {
    vector<int> memo(n + 1, INT_MIN);
    return arr[0] + f1(0, n, a, b, arr, memo);
}

static void testCode01() {
    using T = Code01_JumpRight;
    // 小数据暴力对拍
    for (int it = 0; it < 400; it++) {
        int n = rnd(1, 12);
        int a = rnd(1, n);
        int b = rnd(a, n);
        vector<int> arr(n + 1);
        for (int i = 0; i <= n; i++) arr[i] = rnd(-10, 10);
        T::n = n; T::a = a; T::b = b;
        for (int i = 0; i <= n; i++) T::arr[i] = arr[i];
        int got = T::compute();
        int exp = bruteJump(arr, n, a, b);
        if (got != exp) {
            cout << "  用例 n=" << n << " a=" << a << " b=" << b
                 << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code01 小数据对拍");
            return;
        }
    }
    // 大边界：n = 200000, a = b = 1 ⇒ 终点只能是 n，答案 = 全部元素和
    {
        const int N = 200000;
        long long s = 0;
        T::n = N; T::a = 1; T::b = 1;
        for (int i = 0; i <= N; i++) {
            int v = rnd(-1000, 1000);
            T::arr[i] = v;
            s += v;
        }
        int got = T::compute();
        check((long long)got == s, "Code01 大边界 n=200000 a=b=1");
    }
    // 大边界：a=1, b=n（一步能跳到底）
    {
        const int N = 200000;
        T::n = N; T::a = 1; T::b = N;
        for (int i = 0; i <= N; i++) T::arr[i] = rnd(-1000, 1000);
        int got = T::compute();
        // 一步跳到 n 拿 arr[n]，或者停在任意 i >= 1 的某个位置；
        // 上界检查：答案一定 >= arr[0]，且 <= arr[0] + 正数之和
        long long pos = 0;
        for (int i = 1; i <= N; i++) pos += max(0, T::arr[i]);
        check(got >= T::arr[0] && (long long)got <= T::arr[0] + pos, "Code01 大边界 a=1 b=n");
    }
    cout << "Code01 ok\n";
}

// ------------------------------------------------------------
// Code02 暴力：逐格枚举 [j-t, j+t]
// ------------------------------------------------------------
static int bruteCollect(int n, int m, int t, vector<vector<int>>& val) {
    vector<vector<int>> g(n + 1, vector<int>(m + 1, 0));
    for (int j = 1; j <= m; j++) g[1][j] = val[1][j];
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int best = INT_MIN;
            for (int k = max(1, j - t); k <= min(m, j + t); k++) {
                best = max(best, g[i - 1][k]);
            }
            g[i][j] = best + val[i][j];
        }
    }
    int ans = INT_MIN;
    for (int j = 1; j <= m; j++) ans = max(ans, g[n][j]);
    return ans;
}

static void testCode02() {
    using T = Code02_CollectDown;
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 8);
        int m = rnd(1, 8);
        int t = rnd(1, m);
        // 随机挑 k 个互不相同的位置放能量点
        vector<pair<int, int>> cells;
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) cells.push_back({i, j});
        shuffle(cells.begin(), cells.end(), rng);
        int k = rnd(0, min((int)cells.size(), 8));
        vector<vector<int>> val(n + 1, vector<int>(m + 1, 0));
        T::n = n; T::m = m; T::k = k; T::t = t;
        T::build();
        for (int q = 0; q < k; q++) {
            int i = cells[q].first, j = cells[q].second;
            int v = rnd(1, 100);
            val[i][j] = v;
            T::dp[i][j] = v;
        }
        int got = T::compute();
        int exp = bruteCollect(n, m, t, val);
        if (got != exp) {
            cout << "  用例 n=" << n << " m=" << m << " t=" << t << " k=" << k
                 << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code02 小数据对拍");
            return;
        }
    }
    // 最大边界 n = m = 4000, t = 4000, 只有一个能量点
    {
        const int N = 4000, M = 4000;
        T::n = N; T::m = M; T::k = 1; T::t = M;
        T::build();
        T::dp[1][1] = 100;
        int got = T::compute();
        // 从 (1,1) 一路往下，t 覆盖整行，能量点只有一个 ⇒ 答案 100
        check(got == 100, "Code02 大边界 4000x4000");
    }
    cout << "Code02 ok\n";
}

// ------------------------------------------------------------
// Code03 暴力：f3(i, run)
// ------------------------------------------------------------
static long long f3(int i, int run, int n, int k, const vector<int>& arr,
                    vector<vector<long long>>& memo) {
    if (i > n) return 0;
    if (memo[i][run] != -1) return memo[i][run];
    long long res = f3(i + 1, 0, n, k, arr, memo); // 不选 i
    if (run < k) res = max(res, (long long)arr[i] + f3(i + 1, run + 1, n, k, arr, memo));
    memo[i][run] = res;
    return res;
}

static long long bruteLimit(const vector<int>& arr, int n, int k) {
    vector<vector<long long>> memo(n + 2, vector<long long>(k + 1, -1));
    return f3(1, 0, n, k, arr, memo);
}

static void testCode03() {
    using T = Code03_ChooseLimitMaximumSum;
    for (int it = 0; it < 400; it++) {
        int n = rnd(1, 12);
        int k = rnd(1, n);
        vector<int> arr(n + 1, 0);
        for (int i = 1; i <= n; i++) arr[i] = rnd(0, 15);
        T::n = n; T::k = k;
        for (int i = 1; i <= n; i++) T::arr[i] = arr[i];
        long long got = T::compute();
        long long exp = bruteLimit(arr, n, k);
        if (got != exp) {
            cout << "  用例 n=" << n << " k=" << k << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code03 小数据对拍");
            return;
        }
    }
    // 大边界：n = 100000, k = n ⇒ 全选，答案 = 总和
    {
        const int N = 100000;
        long long s = 0;
        T::n = N; T::k = N;
        for (int i = 1; i <= N; i++) {
            T::arr[i] = rnd(0, 1000000000);
            s += T::arr[i];
        }
        check(T::compute() == s, "Code03 大边界 n=100000 k=n");
    }
    cout << "Code03 ok\n";
}

// ------------------------------------------------------------
// Code04 暴力：每个工人选一段（含 si、长度 <= li）或不选，段之间不能重叠
// ------------------------------------------------------------
static int f4(int w, int mask, int n, const vector<array<int, 3>>& ws) {
    if (w == (int)ws.size()) return 0;
    int best = f4(w + 1, mask, n, ws); // 这个工人不刷
    int li = ws[w][0], pi = ws[w][1], si = ws[w][2];
    for (int a0 = max(1, si - li + 1); a0 <= si; a0++) {
        for (int b0 = si; b0 <= min(n, a0 + li - 1); b0++) {
            int bits = 0;
            bool free = true;
            for (int x = a0; x <= b0; x++) {
                if (mask & (1 << x)) { free = false; break; }
                bits |= (1 << x);
            }
            if (!free) continue;
            best = max(best, pi * (b0 - a0 + 1) + f4(w + 1, mask | bits, n, ws));
        }
    }
    return best;
}

static void testCode04() {
    using T = Code04_PaintingMaximumScore;
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 7);
        int m = rnd(1, 4);
        vector<array<int, 3>> ws(m);
        T::n = n; T::m = m;
        for (int i = 0; i < m; i++) {
            ws[i][0] = rnd(1, n);                                   // li
            ws[i][1] = rnd(1, 10);                                  // pi
            ws[i][2] = rnd(1, n);                                   // si
            T::workers[i + 1][0] = ws[i][0];
            T::workers[i + 1][1] = ws[i][1];
            T::workers[i + 1][2] = ws[i][2];
        }
        int got = T::compute();
        int exp = f4(0, 0, n, ws);
        if (got != exp) {
            cout << "  用例 n=" << n << " m=" << m << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code04 小数据对拍");
            return;
        }
    }
    // 大边界：n = 16000, m = 100
    {
        const int N = 16000, M = 100;
        T::n = N; T::m = M;
        long long bound = 0;
        for (int i = 1; i <= M; i++) {
            T::workers[i][0] = rnd(1, N);
            T::workers[i][1] = rnd(1, 10000);
            T::workers[i][2] = rnd(1, N);
            bound += (long long)T::workers[i][0] * T::workers[i][1];
        }
        bound = min(bound, (long long)N * 10000);
        int got = T::compute();
        check(got >= 0 && (long long)got <= bound, "Code04 大边界 n=16000 m=100");
    }
    cout << "Code04 ok\n";
}

// ------------------------------------------------------------
// Code05 暴力：O(n * m * cap) 的直接 dp，不用单调队列
// ------------------------------------------------------------
static long long bruteDistance(vector<int> robot, vector<vector<int>> factory) {
    const long long INF = (long long)4e18;
    sort(factory.begin(), factory.end(),
         [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
    sort(robot.begin(), robot.end());
    int n = (int)factory.size(), m = (int)robot.size();
    vector<vector<long long>> g(n + 1, vector<long long>(m + 1, INF));
    for (int i = 0; i <= n; i++) g[i][0] = 0;
    for (int i = 1; i <= n; i++) {
        int cap = factory[i - 1][1];
        long long pos = factory[i - 1][0];
        // pre[j] = 前 j 个机器人到工厂 i 的距离和
        vector<long long> pre(m + 1, 0);
        for (int j = 1; j <= m; j++) pre[j] = pre[j - 1] + llabs(pos - robot[j - 1]);
        for (int j = 1; j <= m; j++) {
            g[i][j] = g[i - 1][j];
            for (int k = max(0, j - cap); k <= j - 1; k++) {
                if (g[i - 1][k] == INF) continue;
                g[i][j] = min(g[i][j], g[i - 1][k] + pre[j] - pre[k]);
            }
        }
    }
    return g[n][m];
}

static void testCode05() {
    using T = Code05_MinimumTotalDistanceTraveled;
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 5);
        int m = rnd(1, 6);
        // 互不相同的位置
        vector<int> pool;
        for (int x = -20; x <= 20; x++) pool.push_back(x);
        shuffle(pool.begin(), pool.end(), rng);
        vector<vector<int>> factory(n, vector<int>(2));
        vector<int> robot(m);
        int totalCap = 0;
        for (int i = 0; i < n; i++) {
            factory[i][0] = pool[i];
            factory[i][1] = rnd(0, m);
            totalCap += factory[i][1];
        }
        for (int j = 0; j < m; j++) robot[j] = pool[20 + j];
        if (totalCap < m) {
            // 保证可行：把容量补到够用
            factory[0][1] += m - totalCap;
        }
        vector<vector<int>> facCopy = factory;
        vector<int> robCopy = robot;
        long long got = T::minimumTotalDistance(robCopy, facCopy);
        long long exp = bruteDistance(robot, factory);
        if (got != exp) {
            cout << "  用例 n=" << n << " m=" << m << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code05 小数据对拍");
            return;
        }
    }
    // 最大边界：n = m = 100，位置 ±1e9
    {
        int n = 100, m = 100;
        vector<vector<int>> factory(n, vector<int>(2));
        vector<int> robot(m);
        for (int i = 0; i < n; i++) {
            factory[i][0] = -1000000000 + i * 20000000;
            factory[i][1] = 1;
        }
        for (int j = 0; j < m; j++) robot[j] = 1000000000 - j * 19000000;
        vector<vector<int>> facCopy = factory;
        vector<int> robCopy = robot;
        long long got = T::minimumTotalDistance(robCopy, facCopy);
        long long exp = bruteDistance(robot, factory);
        check(got == exp, "Code05 大边界 n=m=100");
    }
    cout << "Code05 ok\n";
}

// ------------------------------------------------------------
// Code06 暴力：枚举所有子数组
// ------------------------------------------------------------
static int bruteStrength(const vector<int>& arr) {
    const long long MOD = 1000000007LL;
    int n = (int)arr.size();
    long long ans = 0;
    for (int l = 0; l < n; l++) {
        long long s = 0;
        int mn = INT_MAX;
        for (int r = l; r < n; r++) {
            s = (s + arr[r]) % MOD;
            mn = min(mn, arr[r]);
            ans = (ans + s * mn) % MOD;
        }
    }
    return (int)ans;
}

static void testCode06() {
    using T = Code06_SumOfTotalStrength;
    for (int it = 0; it < 400; it++) {
        int n = rnd(1, 25);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(1, 10);
        int got = T::totalStrength(arr);
        int exp = bruteStrength(arr);
        if (got != exp) {
            cout << "  用例 n=" << n << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code06 小数据对拍");
            return;
        }
    }
    // 大边界：n = 100000，全部相等 ⇒ 答案 = c^2 * Σ L*(n-L+1) = c^2 * n(n+1)(n+2)/6
    {
        const int N = 100000;
        const long long MOD = 1000000007LL;
        long long c = 999999937LL % MOD;
        vector<int> arr(N, (int)c);
        long long S = (long long)N * (N + 1) % MOD * (N + 2) % MOD;
        // 除以 6：先确保能整除，再取模
        long long num = (long long)N * (N + 1) * (N + 2) / 6; // 约 1.67e14，long long 装得下
        (void)S;
        long long exp = (c * c % MOD) * (num % MOD) % MOD;
        int got = T::totalStrength(arr);
        check((long long)got == exp, "Code06 大边界 n=100000 全等数组");
    }
    cout << "Code06 ok\n";
}

// ------------------------------------------------------------
// Code07 对拍：maxSum1（暴力 O(n*v)） vs maxSum2（O(n) 单调栈）
// ------------------------------------------------------------
static void testCode07() {
    using T = Code07_MaximumOrderSum;
    for (int it = 0; it < 600; it++) {
        int n = rnd(1, 10);
        int v = rnd(1, 12);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(0, v - 1);
        long long a1 = T::maxSum1(arr);
        long long a2 = T::maxSum2(arr);
        if (a1 != a2) {
            cout << "  用例 n=" << n << " v=" << v << " got=" << a2 << " exp=" << a1 << "\n";
            check(false, "Code07 小数据对拍");
            return;
        }
    }
    // 中等数据也对拍一轮，覆盖更多栈结构
    for (int it = 0; it < 30; it++) {
        int n = rnd(50, 200);
        int v = rnd(1, 200);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(0, v - 1);
        long long a1 = T::maxSum1(arr);
        long long a2 = T::maxSum2(arr);
        if (a1 != a2) {
            check(false, "Code07 中等数据对拍");
            return;
        }
    }
    // 边界：单调递增 / 单调递减 / 单元素
    // 整段数组的「变序和」：从右往左贪心，每个位置取 min(arr[i], 右边那个值 - 1)
    auto wholeOrderSum = [](const vector<int>& arr) -> long long {
        long long p = (long long)4e18;
        long long s = 0;
        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            long long cur = min((long long)arr[i], p - 1);
            if (cur < 0) cur = 0;
            s += cur;
            p = cur;
        }
        return s;
    };
    {
        vector<int> up = {1, 2, 3, 4, 5};
        check(T::maxSum1(up) == T::maxSum2(up), "Code07 递增");
        vector<int> down = {5, 4, 3, 2, 1};
        check(T::maxSum1(down) == T::maxSum2(down), "Code07 递减");
        vector<int> one = {7};
        check(T::maxSum1(one) == 7 && T::maxSum2(one) == 7, "Code07 单元素");
        // 题目里的三个例子：注释给的是「整段数组」的变序和
        vector<int> e1 = {1, 100, 7};
        vector<int> e2 = {5, 4, 9};
        vector<int> e3 = {1, 4, 2};
        check(wholeOrderSum(e1) == 14, "Code07 整段变序和 [1,100,7] = 14");
        check(wholeOrderSum(e2) == 16, "Code07 整段变序和 [5,4,9] = 16");
        check(wholeOrderSum(e3) == 3, "Code07 整段变序和 [1,4,2] = 3");
        // 题目要的是所有子数组里的最大值，所以答案一定不小于整段的变序和
        check(T::maxSum2(e1) == T::maxSum1(e1) && T::maxSum2(e1) >= 14, "Code07 例1 子数组最大");
        check(T::maxSum2(e2) == T::maxSum1(e2) && T::maxSum2(e2) >= 16, "Code07 例2 子数组最大");
        check(T::maxSum2(e3) == T::maxSum1(e3) && T::maxSum2(e3) >= 3, "Code07 例3 子数组最大");
        // [1,100] 这一段本身就是严格升序，累加和 101，是最优
        check(T::maxSum2(e1) == 101, "Code07 例1 答案 = 101（子数组 [1,100]）");
    }
    cout << "Code07 ok\n";
}

// ------------------------------------------------------------
// Code08 暴力：dp[i] 枚举最后一趟的左端
// ------------------------------------------------------------
static int bruteDeliver(const vector<vector<int>>& boxes, int a, int b) {
    int n = (int)boxes.size();
    vector<int> dp(n + 1, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        long long w = 0;
        for (int l = i - 1; l >= 0; l--) {
            w += boxes[l][1];
            if (w > b) break;
            if (i - l > a) break;
            int trip = 2; // 装货 1 趟 + 至少 1 趟送货；同码头相邻的箱子共享送货行程
            for (int q = l + 1; q < i; q++) {
                if (boxes[q][0] != boxes[q - 1][0]) trip++;
            }
            if (dp[l] != INT_MAX) dp[i] = min(dp[i], dp[l] + trip);
        }
    }
    return dp[n];
}

static void testCode08() {
    using T = Code08_DeliveringBoxes;
    for (int it = 0; it < 400; it++) {
        int n = rnd(1, 12);
        int m = rnd(1, 4);
        int a = rnd(1, 5);
        int b = rnd(1, 20);
        vector<vector<int>> boxes(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            boxes[i][0] = rnd(1, m);
            boxes[i][1] = rnd(1, b); // 单个箱子一定要装得下
        }
        int got = T::boxDelivering(boxes, m, a, b);
        int exp = bruteDeliver(boxes, a, b);
        if (got != exp) {
            cout << "  用例 n=" << n << " a=" << a << " b=" << b
                 << " got=" << got << " exp=" << exp << "\n";
            check(false, "Code08 小数据对拍");
            return;
        }
    }
    // 大边界：n = 100000，一趟一个箱子
    {
        const int N = 100000;
        int a = 1, b = 10;
        vector<vector<int>> boxes(N, vector<int>(2));
        for (int i = 0; i < N; i++) {
            boxes[i][0] = rnd(1, 100000);
            boxes[i][1] = 1;
        }
        int got = T::boxDelivering(boxes, 100000, a, b);
        // a = 1 ⇒ 每个箱子单独一趟 2 行程
        check(got == 2 * N, "Code08 大边界 a=1");
    }
    // 大边界：n = 100000，一趟能拉完
    {
        const int N = 100000;
        int a = N, b = 100000; // 总重量 100000 <= b，且个数 100000 <= a
        vector<vector<int>> boxes(N, vector<int>(2));
        for (int i = 0; i < N; i++) {
            boxes[i][0] = 1;
            boxes[i][1] = 1;
        }
        int got = T::boxDelivering(boxes, 1, a, b);
        check(got == 2, "Code08 大边界 一趟拉完");
    }
    cout << "Code08 ok\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    testCode07();
    testCode08();
    if (failures == 0) cout << "all pass\n";
    else cout << failures << " failure(s)\n";
    return failures == 0 ? 0 : 1;
}