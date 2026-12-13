// ============================================================
// 094【必备】贪心经典题目专题6  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 6 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       所以每个实现文件只需要编译一次、测试也只写一份。
// 检查内容：
//   1. 消灭怪物：枚举所有击杀顺序的暴力 vs 排序贪心；n = 10^5 与「小根堆逐分钟模拟」交叉验证。
//   2. 最大回文数字：枚举所有子集 + 全排列的回文暴力 vs 贪心；含全 0、单数字、长串等边界。
//   3. 最大平均通过率：枚举 m 个天才的所有分配方案 vs 大根堆贪心；n = m = 10^4 边界。
//   4. 雇佣 K 名工人：枚举所有 k 人组合 vs 排序 + 大根堆；n = 10^4 边界。
//   5. 砍树：枚举子集 + 全排列（含顺序）的暴力 vs 排序 + 01 背包；n = m = 250 边界。
//   6. 烹调方案：枚举子集 + 全排列的暴力 vs 排序 + 01 背包；n = 50, m = 10^5 边界。
// ============================================================
#define NO_MAIN
#include "Code01_EliminateMaximumMonsters.cpp"
#include "Code02_LargestPalindromicNumber.cpp"
#include "Code03_MaximumAveragePassRatio.cpp"
#include "Code04_MinimumCostToHireWorkers.cpp"
#include "Code05_CuttingTree.cpp"
#include "Code06_CookingPlan.cpp"

#include <random>
#include <chrono>

static mt19937_64 rng(20251211);

static int rnd(int l, int r) {
    return (int)(rng() % (unsigned long long)(r - l + 1)) + l;
}

static long long checks = 0;

static void expect(bool cond, const string& what) {
    if (!cond) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
    checks++;
}

// ============================================================
// 1. 消灭怪物的最大数量
// 暴力：枚举击杀顺序的全排列。第 i 分钟（0 开始）杀 perm[i]，
// 杀之前必须保证「所有没死的怪物」到达时间都 > i，否则这一分钟就已经输了。
// 统计能连续撑过的分钟数，取所有顺序里的最大值。
// ============================================================
static int bruteMonsters(vector<int> dist, vector<int> speed) {
    int n = (int)dist.size();
    vector<int> t(n);
    for (int i = 0; i < n; i++) {
        t[i] = (dist[i] + speed[i] - 1) / speed[i];
    }
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    int best = 0;
    do {
        vector<char> dead(n, 0);
        int killed = 0;
        for (int i = 0; i < n; i++) {
            // 第 i 分钟开始时，还没死的怪物必须都还没到
            bool ok = true;
            for (int j = 0; j < n; j++) {
                if (!dead[j] && t[j] <= i) {
                    ok = false;
                    break;
                }
            }
            if (!ok) {
                break;
            }
            dead[perm[i]] = 1;
            killed++;
        }
        best = max(best, killed);
    } while (next_permutation(perm.begin(), perm.end()));
    return best;
}

// 独立实现：小根堆里放所有到达时间，逐分钟弹出最早的，
// 若最早的 <= 当前分钟，说明它已经进城，直接返回已杀数。
static int heapMonsters(vector<int> dist, vector<int> speed) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (size_t i = 0; i < dist.size(); i++) {
        pq.push((dist[i] + speed[i] - 1) / speed[i]);
    }
    int minute = 0;
    while (!pq.empty()) {
        if (pq.top() <= minute) {
            return minute;
        }
        pq.pop();
        minute++;
    }
    return minute;
}

static void testMonsters() {
    // 小数据穷举对拍
    for (int iter = 0; iter < 2000; iter++) {
        int n = rnd(1, 6);
        vector<int> dist(n), speed(n);
        for (int i = 0; i < n; i++) {
            dist[i] = rnd(0, 12);
            speed[i] = rnd(1, 4);
        }
        int a = Code01_EliminateMaximumMonsters::eliminateMaximum(dist, speed);
        int b = bruteMonsters(dist, speed);
        expect(a == b, "Code01 对拍 dist/speed 小数据，贪心 " + to_string(a) + " vs 暴力 " + to_string(b));
    }
    // 经典样例
    {
        vector<int> d{1, 3, 4}, s{1, 1, 1};
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(d, s) == 3, "Code01 样例1 = 3");
    }
    {
        vector<int> d{1, 1, 2, 3}, s{1, 1, 1, 1};
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(d, s) == 1, "Code01 样例2 = 1");
    }
    {
        vector<int> d{3, 2, 4}, s{5, 3, 2};
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(d, s) == 1, "Code01 样例3 = 1");
    }
    // 边界：全部同一分钟到达 => 只能杀 1 个
    {
        vector<int> d{1, 1, 1, 1}, s{1, 1, 1, 1};
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(d, s) == 1, "Code01 同一分钟到达");
        // 同一分钟到达但时刻靠后：第 5 分钟才到，前 4 分钟能全杀
        vector<int> d2{5, 5, 5, 5}, s2{1, 1, 1, 1};
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(d2, s2) == 4, "Code01 同一分钟到达但够时间");
    }
    // 边界：距离 0 的怪物，第一分钟就进城 => 0
    {
        vector<int> d{0, 100}, s{1, 1};
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(d, s) == 0, "Code01 距离 0");
    }
    // 最大数据：n = 10^5，与独立的小根堆实现交叉验证
    {
        int n = 100000;
        vector<int> dist(n), speed(n);
        for (int i = 0; i < n; i++) {
            dist[i] = rnd(0, 100000);
            speed[i] = rnd(1, 100000);
        }
        int a = Code01_EliminateMaximumMonsters::eliminateMaximum(dist, speed);
        int b = heapMonsters(dist, speed);
        expect(a == b, "Code01 n=10^5 交叉验证");
        expect(a >= 0 && a <= n, "Code01 n=10^5 结果范围");
    }
    // 最大数据：所有怪物都很远，能全杀
    {
        int n = 100000;
        vector<int> dist(n, 100000), speed(n, 1);
        expect(Code01_EliminateMaximumMonsters::eliminateMaximum(dist, speed) == n,
               "Code01 n=10^5 全灭");
    }
}

// ============================================================
// 2. 最大回文数字
// 暴力：枚举 num 的所有非空下标子集，对子集的字符做全排列，
// 丢掉有前导零的，判断回文，按「长度优先、同长字典序」取最大。
// ============================================================
static string brutePalin(string num) {
    int n = (int)num.size();
    string best = "";
    for (int mask = 1; mask < (1 << n); mask++) {
        string s;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                s += num[i];
            }
        }
        sort(s.begin(), s.end());
        do {
            if (s.size() > 1 && s[0] == '0') {
                continue;
            }
            string r(s.rbegin(), s.rend());
            if (s == r) {
                if (s.size() > best.size() || (s.size() == best.size() && s > best)) {
                    best = s;
                }
            }
        } while (next_permutation(s.begin(), s.end()));
    }
    return best.empty() ? "0" : best;
}

static void testPalin() {
    // 小数据穷举对拍：长度 1~5，数字 0~3
    for (int iter = 0; iter < 1500; iter++) {
        int n = rnd(1, 5);
        string s;
        for (int i = 0; i < n; i++) {
            s += (char)('0' + rnd(0, 3));
        }
        string a = Code02_LargestPalindromicNumber::largestPalindromic(s);
        string b = brutePalin(s);
        expect(a == b, "Code02 对拍 " + s + "，贪心 " + a + " vs 暴力 " + b);
    }
    // 长度 1~4、数字 0~9（含更靠后的大数字）
    for (int iter = 0; iter < 2000; iter++) {
        int n = rnd(1, 4);
        string s;
        for (int i = 0; i < n; i++) {
            s += (char)('0' + rnd(0, 9));
        }
        string a = Code02_LargestPalindromicNumber::largestPalindromic(s);
        string b = brutePalin(s);
        expect(a == b, "Code02 对拍(全数字) " + s);
    }
    // 经典样例
    expect(Code02_LargestPalindromicNumber::largestPalindromic("444947137") == "7449447",
           "Code02 样例1");
    expect(Code02_LargestPalindromicNumber::largestPalindromic("00009") == "9", "Code02 样例2");
    // 边界
    expect(Code02_LargestPalindromicNumber::largestPalindromic("0") == "0", "Code02 单个 0");
    expect(Code02_LargestPalindromicNumber::largestPalindromic("00000") == "0", "Code02 全 0");
    expect(Code02_LargestPalindromicNumber::largestPalindromic("10") == "1", "Code02 不能前导零");
    expect(Code02_LargestPalindromicNumber::largestPalindromic("0001") == "1", "Code02 前导零 2");
    expect(Code02_LargestPalindromicNumber::largestPalindromic("99") == "99", "Code02 一对 9");
    // 长串边界：10^5 个 '9'
    {
        string s(100000, '9');
        string a = Code02_LargestPalindromicNumber::largestPalindromic(s);
        expect((int)a.size() == 100000, "Code02 长串长度");
        expect(a == s, "Code02 长串内容");
    }
    // 长串边界：10^5 个 '0'
    {
        string s(100000, '0');
        expect(Code02_LargestPalindromicNumber::largestPalindromic(s) == "0", "Code02 长串全 0");
    }
    // 长串边界：随机 10^5 位，自检输出合法（回文 + 数字计数不超过输入 + 无前导零）
    {
        string s;
        int cnt[10] = {0};
        for (int i = 0; i < 100000; i++) {
            int d = rnd(0, 9);
            s += (char)('0' + d);
            cnt[d]++;
        }
        string a = Code02_LargestPalindromicNumber::largestPalindromic(s);
        string r(a.rbegin(), a.rend());
        expect(a == r, "Code02 长串随机：输出是回文");
        expect(a.size() == 1 || a[0] != '0', "Code02 长串随机：无前导零");
        int used[10] = {0};
        for (char ch : a) {
            used[ch - '0']++;
        }
        bool ok = true;
        for (int d = 0; d < 10; d++) {
            ok &= used[d] <= cnt[d];
        }
        expect(ok, "Code02 长串随机：用的数字不超过输入");
    }
}

// ============================================================
// 3. 最大平均通过率
// 暴力：把 m 个天才的所有分配方案（隔板法）枚举一遍，取最大平均值。
// ============================================================
static double bruteRatio(vector<vector<int>> classes, int m) {
    int n = (int)classes.size();
    vector<int> add(n, 0);
    double best = -1;
    function<void(int, int)> rec = [&](int i, int left) {
        if (i == n - 1) {
            add[i] = left;
            double sum = 0;
            for (int k = 0; k < n; k++) {
                sum += (double)(classes[k][0] + add[k]) / (classes[k][1] + add[k]);
            }
            best = max(best, sum / n);
            add[i] = 0;
            return;
        }
        for (int x = 0; x <= left; x++) {
            add[i] = x;
            rec(i + 1, left - x);
        }
        add[i] = 0;
    };
    rec(0, m);
    return best;
}

static void testRatio() {
    for (int iter = 0; iter < 800; iter++) {
        int n = rnd(1, 4);
        int m = rnd(1, 4);
        vector<vector<int>> cls(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cls[i][1] = rnd(1, 12);
            cls[i][0] = rnd(0, cls[i][1]);
        }
        double a = Code03_MaximumAveragePassRatio::maxAverageRatio(cls, m);
        double b = bruteRatio(cls, m);
        expect(fabs(a - b) < 1e-9,
               "Code03 对拍 n=" + to_string(n) + " m=" + to_string(m) +
                   "，贪心 " + to_string(a) + " vs 暴力 " + to_string(b));
    }
    // 样例
    {
        vector<vector<int>> cls{{1, 2}, {3, 5}, {2, 2}};
        double a = Code03_MaximumAveragePassRatio::maxAverageRatio(cls, 2);
        expect(fabs(a - 0.78333) < 1e-4, "Code03 样例1 ≈ 0.78333");
    }
    {
        vector<vector<int>> cls{{2, 4}, {3, 9}, {4, 5}, {2, 10}};
        double a = Code03_MaximumAveragePassRatio::maxAverageRatio(cls, 4);
        expect(fabs(a - 0.53485) < 1e-4, "Code03 样例2 ≈ 0.53485");
    }
    // 边界：n = 1，天才全塞进唯一的班，通过率 = (1+10000)/(3+10000)
    {
        vector<vector<int>> cls{{1, 3}};
        double a = Code03_MaximumAveragePassRatio::maxAverageRatio(cls, 10000);
        expect(fabs(a - 10001.0 / 10003.0) < 1e-12, "Code03 单班全部加人");
    }
    // 边界：通过率全是 1，再多人也不变
    {
        vector<vector<int>> cls{{5, 5}, {7, 7}};
        double a = Code03_MaximumAveragePassRatio::maxAverageRatio(cls, 10000);
        expect(fabs(a - 1.0) < 1e-12, "Code03 全满通过率");
    }
    // 最大数据：n = m = 10^4
    {
        int n = 10000;
        vector<vector<int>> cls(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cls[i][1] = rnd(1, 10000);
            cls[i][0] = rnd(0, cls[i][1]);
        }
        auto t0 = chrono::steady_clock::now();
        double a = Code03_MaximumAveragePassRatio::maxAverageRatio(cls, 10000);
        auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
        expect(a >= 0.0 && a <= 1.0, "Code03 n=m=10^4 结果范围");
        expect(ms < 5000, "Code03 n=m=10^4 未超时");
    }
}

// ============================================================
// 4. 雇佣 K 名工人的最低成本
// 暴力：枚举所有 k 人组合，成本 = 组内最大 ratio * 组内质量之和，取最小。
// ============================================================
static double bruteHire(const vector<int>& quality, const vector<int>& wage, int k) {
    int n = (int)quality.size();
    double best = 1e18;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount((unsigned)mask) != k) {
            continue;
        }
        double mx = 0;
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                mx = max(mx, (double)wage[i] / quality[i]);
                sum += quality[i];
            }
        }
        best = min(best, mx * (double)sum);
    }
    return best;
}

static void testHire() {
    for (int iter = 0; iter < 1500; iter++) {
        int n = rnd(1, 8);
        int k = rnd(1, n);
        vector<int> quality(n), wage(n);
        for (int i = 0; i < n; i++) {
            quality[i] = rnd(1, 10);
            wage[i] = rnd(1, 70);
        }
        double a = Code04_MinimumCostToHireWorkers::mincostToHireWorkers(quality, wage, k);
        double b = bruteHire(quality, wage, k);
        expect(fabs(a - b) < 1e-6,
               "Code04 对拍 n=" + to_string(n) + " k=" + to_string(k) +
                   "，贪心 " + to_string(a) + " vs 暴力 " + to_string(b));
    }
    // 样例
    {
        vector<int> q{10, 20, 5}, w{70, 50, 30};
        double a = Code04_MinimumCostToHireWorkers::mincostToHireWorkers(q, w, 2);
        expect(fabs(a - 105.0) < 1e-6, "Code04 样例1 = 105");
    }
    {
        vector<int> q{3, 1, 10, 10, 1}, w{4, 8, 2, 2, 7};
        double a = Code04_MinimumCostToHireWorkers::mincostToHireWorkers(q, w, 3);
        expect(fabs(a - 30.66667) < 1e-4, "Code04 样例2 ≈ 30.66667");
    }
    // 边界：k = 1，就是单人最低工资
    {
        vector<int> q{1, 5, 9}, w{3, 9, 100};
        double a = Code04_MinimumCostToHireWorkers::mincostToHireWorkers(q, w, 1);
        expect(fabs(a - 3.0) < 1e-9, "Code04 k=1");
    }
    // 边界：同比例，取质量和最小的 k 个
    {
        vector<int> q{1, 2, 3, 4}, w{10, 20, 30, 40};
        double a = Code04_MinimumCostToHireWorkers::mincostToHireWorkers(q, w, 2);
        expect(fabs(a - 30.0) < 1e-9, "Code04 同比例");
    }
    // 最大数据：n = 10^4，k = 10^4/2
    {
        int n = 10000;
        vector<int> q(n), w(n);
        for (int i = 0; i < n; i++) {
            q[i] = rnd(1, 10000);
            w[i] = rnd(1, 10000);
        }
        auto t0 = chrono::steady_clock::now();
        double a = Code04_MinimumCostToHireWorkers::mincostToHireWorkers(q, w, n / 2);
        auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
        expect(a > 0.0 && a < 1e18, "Code04 n=10^4 结果范围");
        expect(ms < 5000, "Code04 n=10^4 未超时");
    }
}

// ============================================================
// 5. 砍树
// 暴力：一天一天往下走（第 1..m 天），每天要么不砍、要么砍一棵还没砍的树，
// 砍的收益 = 初始重量 + 增长重量 * (day-1)。
// 注意「每天最多砍 1 棵」允许空着不砍，所以暴力必须能跳过某些天。
// ============================================================
static int bruteCutting(const vector<int>& init, const vector<int>& grow, int m) {
    int n = (int)init.size();
    int best = 0;
    vector<char> used(n, 0);
    function<void(int, int)> rec = [&](int day, int sum) {
        if (day > m) {
            best = max(best, sum);
            return;
        }
        rec(day + 1, sum); // 这一天不砍
        for (int i = 0; i < n; i++) {
            if (!used[i]) {
                used[i] = 1;
                rec(day + 1, sum + init[i] + grow[i] * (day - 1));
                used[i] = 0;
            }
        }
    };
    rec(1, 0);
    return best;
}

// 用同一份数据跑一遍 Code05 的 compute()
static int runCutting(const vector<int>& init, const vector<int>& grow, int m) {
    int n = (int)init.size();
    Code05_CuttingTree::n = n;
    Code05_CuttingTree::m = m;
    for (int i = 1; i <= n; i++) {
        Code05_CuttingTree::tree[i][0] = init[i - 1];
        Code05_CuttingTree::tree[i][1] = grow[i - 1];
    }
    return Code05_CuttingTree::compute();
}

static void testCutting() {
    for (int iter = 0; iter < 1200; iter++) {
        int n = rnd(1, 5);
        int m = rnd(0, 5);
        vector<int> init(n), grow(n);
        for (int i = 0; i < n; i++) {
            init[i] = rnd(0, 20);
            grow[i] = rnd(0, 5);
        }
        int a = runCutting(init, grow, m);
        int b = bruteCutting(init, grow, m);
        expect(a == b,
               "Code05 对拍 n=" + to_string(n) + " m=" + to_string(m) +
                   "，dp " + to_string(a) + " vs 暴力 " + to_string(b));
    }
    // 多次调用不串数据：先大后小，结果必须和单独算一致
    {
        vector<int> init1{5, 6, 7}, grow1{1, 2, 3};
        vector<int> init2{100}, grow2{9};
        int a1 = runCutting(init1, grow1, 3);
        int a2 = runCutting(init2, grow2, 1);
        int b1 = bruteCutting(init1, grow1, 3);
        int b2 = bruteCutting(init2, grow2, 1);
        expect(a1 == b1 && a2 == b2, "Code05 连续多次调用");
    }
    // m = 0：一天都没有，收益 0
    {
        vector<int> init{10, 20}, grow{1, 2};
        expect(runCutting(init, grow, 0) == 0, "Code05 m=0");
    }
    // 空转的价值：只有一棵树、长 1/天、3 天，最佳是等到第 3 天砍，收益 2
    {
        vector<int> init{0}, grow{1};
        expect(runCutting(init, grow, 3) == 2, "Code05 空转等待");
    }
    // m > n：天数多了可以「等到最后几天再砍」，n=2、m=250 时两棵都留到最后两天砍
    {
        vector<int> init{3, 4}, grow{1, 1};
        expect(runCutting(init, grow, 250) == 3 + 248 * 1 + 4 + 249 * 1, "Code05 m>n 可以等到最后");
    }
    // 边界：n = m = 250，用独立实现交叉验证（按增长量升序，取前 m 个里最优）
    {
        int n = 250, m = 250;
        vector<int> init(n), grow(n);
        for (int i = 0; i < n; i++) {
            init[i] = rnd(0, 10000);
            grow[i] = rnd(0, 10000);
        }
        int a = runCutting(init, grow, m);
        // 独立实现：按增长率升序（同率按初始重量升序无所谓）后做一遍 01 背包
        vector<pair<int, int>> v(n);
        for (int i = 0; i < n; i++) {
            v[i] = {grow[i], init[i]};
        }
        sort(v.begin(), v.end());
        vector<long long> f(m + 1, LLONG_MIN / 4);
        f[0] = 0;
        for (int i = 0; i < n; i++) {
            for (int j = m; j >= 1; j--) {
                if (f[j - 1] != LLONG_MIN / 4) {
                    f[j] = max(f[j], f[j - 1] + v[i].second + (long long)v[i].first * (j - 1));
                }
            }
        }
        long long b = 0;
        for (int j = 0; j <= m; j++) {
            b = max(b, f[j]);
        }
        expect(a == b, "Code05 n=m=250 交叉验证");
    }
}

// ============================================================
// 6. 烹调方案
// 暴力：枚举食材子集 + 子集全排列（顺序），
// 按洛谷原题：t 是「完成时刻」，完成第 i 样得到 a - t*b，第 i 样耗时 c。
// 总耗时不能超过 m，取最大。
// ============================================================
static long long bruteCooking(const vector<int>& a, const vector<int>& b, const vector<int>& c, int m) {
    int n = (int)a.size();
    long long best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> idx;
        int total = 0;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                idx.push_back(i);
                total += c[i];
            }
        }
        if (total > m) {
            continue;
        }
        sort(idx.begin(), idx.end());
        do {
            long long sum = 0;
            int t = 0;
            for (int id : idx) {
                t += c[id]; // 完成时刻
                sum += (long long)a[id] - (long long)t * b[id];
            }
            best = max(best, sum);
        } while (next_permutation(idx.begin(), idx.end()));
    }
    return best;
}

static long long runCooking(const vector<int>& a, const vector<int>& b, const vector<int>& c, int m) {
    int n = (int)a.size();
    Code06_CookingPlan::n = n;
    Code06_CookingPlan::m = m;
    for (int i = 1; i <= n; i++) {
        Code06_CookingPlan::food[i] = Code06_CookingPlan::Food(a[i - 1], b[i - 1], c[i - 1]);
    }
    return Code06_CookingPlan::compute();
}

static void testCooking() {
    for (int iter = 0; iter < 1000; iter++) {
        int n = rnd(1, 5);
        int m = rnd(1, 10);
        vector<int> a(n), b(n), c(n);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 30);
            b[i] = rnd(1, 10);
            c[i] = rnd(1, 5);
        }
        long long x = runCooking(a, b, c, m);
        long long y = bruteCooking(a, b, c, m);
        expect(x == y,
               "Code06 对拍 n=" + to_string(n) + " m=" + to_string(m) +
                   "，dp " + to_string(x) + " vs 暴力 " + to_string(y));
    }
    // 两次调用不串数据
    {
        vector<int> a1{10, 20}, b1{1, 2}, c1{1, 3};
        vector<int> a2{7}, b2{5}, c2{2};
        long long x1 = runCooking(a1, b1, c1, 6);
        long long x2 = runCooking(a2, b2, c2, 4);
        expect(x1 == bruteCooking(a1, b1, c1, 6) && x2 == bruteCooking(a2, b2, c2, 4),
               "Code06 连续多次调用");
    }
    // 一个食材都放不进 m 秒：返回 0
    {
        vector<int> a{100}, b{1}, c{5};
        expect(runCooking(a, b, c, 3) == 0, "Code06 装不下");
    }
    // 大 b 让先做的东西更值钱：排序必须按 c[x]*b[y] <= c[y]*b[x]
    {
        vector<int> a{10, 10}, b{100, 1}, c{1, 2};
        long long x = runCooking(a, b, c, 3);
        expect(x == bruteCooking(a, b, c, 3), "Code06 排序策略定向用例");
    }
    // 边界：n = 50，m = 10^5，耗时取满（50 * 2000 = 10^5），b 很小保证正值
    {
        int n = 50, m = 100000;
        vector<int> a(n, 100000), b(n, 1), c(n, 2000);
        auto t0 = chrono::steady_clock::now();
        long long x = runCooking(a, b, c, m);
        auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
        long long expectVal = 0;
        for (int i = 0; i < n; i++) {
            expectVal += 100000 - (long long)((i + 1) * 2000) * 1;
        }
        expect(x == expectVal, "Code06 n=50 m=10^5 全部做完的收益");
        expect(ms < 5000, "Code06 n=50 m=10^5 未超时");
    }
    // 边界：n = 50，b 取满 10^5，收益会是大负数，答案应停在 0（可以一样都不做）
    {
        int n = 50, m = 100000;
        vector<int> a(n, 100000), b(n, 100000), c(n, 2000);
        long long x = runCooking(a, b, c, m);
        expect(x == 0, "Code06 b 很大时宁可不做");
    }
    // 边界：n = 50，随机大值，只检查耗时与范围
    {
        int n = 50, m = 100000;
        vector<int> a(n), b(n), c(n);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 100000);
            b[i] = rnd(1, 100000);
            c[i] = rnd(1, 100000);
        }
        auto t0 = chrono::steady_clock::now();
        long long x = runCooking(a, b, c, m);
        auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
        expect(x >= 0, "Code06 随机大值结果非负");
        expect(ms < 5000, "Code06 随机大值未超时");
    }
}

int main() {
    testMonsters();
    testPalin();
    testRatio();
    testHire();
    testCutting();
    testCooking();
    cout << "checks = " << checks << "\n";
    cout << "all pass\n";
    return 0;
}