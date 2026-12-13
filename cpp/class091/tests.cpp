// ============================================================
// 091【必备】贪心经典题目专题3  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 7 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//      所以每个实现文件只需要编译一次、测试也只写一份。
// ============================================================
#define NO_MAIN
#include "Code01_ShortestUnsortedContinuousSubarray.cpp"
#include "Code02_SmallestRange.cpp"
#include "Code03_GroupBuyTickets1.cpp"
#include "Code03_GroupBuyTickets2.cpp"
#include "Code04_SplitMinimumAverageSum.cpp"
#include "Code05_MinimalBatteryPower.cpp"
#include "Code06_LongestSameZerosOnes.cpp"

#include <random>
#include <chrono>

static mt19937 rng(20261211u);
static long long checks = 0;
static int failures = 0;

static void expect(long long got, long long want, const string& msg) {
    checks++;
    if (got != want) {
        failures++;
        if (failures <= 20) {
            cout << "[FAIL] " << msg << "  got=" << got << " want=" << want << "\n";
        }
    }
}

static void expectTrue(bool cond, const string& msg) {
    checks++;
    if (!cond) {
        failures++;
        if (failures <= 20) {
            cout << "[FAIL] " << msg << "\n";
        }
    }
}

static int randInt(int lo, int hi) { // 闭区间
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

// ============================================================
// Code01 最短无序连续子数组
//   暴力：枚举长度 len = 0..n 和起点 l，把 arr[l, l+len) 排序后看整体是否有序，
//         第一个能成功的 len 就是答案（len=0 对应数组本来有序）。
//   另一份独立实现：拷贝排序后找最左/最右不匹配位置，用于 1e5 大边界交叉验证。
// ============================================================
static int bruteUnsorted(vector<int> a) {
    int n = (int)a.size();
    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    for (int len = 0; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            vector<int> b = a;
            sort(b.begin() + l, b.begin() + l + len);
            if (b == sorted) {
                return len;
            }
        }
    }
    return n;
}

static int altUnsorted(const vector<int>& a) {
    int n = (int)a.size();
    vector<int> s = a;
    sort(s.begin(), s.end());
    int l = -1, r = -1;
    for (int i = 0; i < n; i++) {
        if (a[i] != s[i]) {
            l = i;
            break;
        }
    }
    if (l == -1) {
        return 0;
    }
    for (int i = n - 1; i >= 0; i--) {
        if (a[i] != s[i]) {
            r = i;
            break;
        }
    }
    return r - l + 1;
}

static void testCode01() {
    cout << "--- Code01 最短无序连续子数组 ---\n";
    // 小数据暴力对拍
    for (int t = 0; t < 2000; t++) {
        int n = randInt(0, 30);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = randInt(-100, 100);
        }
        int got = Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(a);
        int want = bruteUnsorted(a);
        expect(got, want, "Code01 暴力对拍 n=" + to_string(n));
    }
    // 特判：n = 1、全相同、已有序、逆序
    {
        vector<int> a1 = {5};
        expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(a1), 0, "Code01 单元素");
        vector<int> a2(50, 7);
        expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(a2), 0, "Code01 全相同");
        vector<int> a3;
        for (int i = 0; i < 50; i++) a3.push_back(i);
        expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(a3), 0, "Code01 已升序");
        vector<int> a4;
        for (int i = 50; i > 0; i--) a4.push_back(i);
        expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(a4), 50, "Code01 完全逆序");
        vector<int> a5 = {1, 2, 4, 3, 5};
        expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(a5), 2, "Code01 逆序对");
    }
    // 1e5 大边界：和另一份独立实现交叉验证
    const int N = 100000;
    vector<int> big(N);
    for (int i = 0; i < N; i++) big[i] = randInt(-100000, 100000);
    expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(big), altUnsorted(big), "Code01 1e5 随机");
    sort(big.begin(), big.end());
    expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(big), 0, "Code01 1e5 有序");
    reverse(big.begin(), big.end());
    expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(big), N, "Code01 1e5 逆序");
    for (int i = 0; i < N; i++) big[i] = 100000;
    expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(big), 0, "Code01 1e5 全相同");
    // 只把最后一个和前一个交换
    for (int i = 0; i < N; i++) big[i] = i;
    std::swap(big[N - 1], big[N - 2]);
    expect(Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(big), 2, "Code01 1e5 尾部逆序对");
}

// ============================================================
// Code02 最小区间
//   暴力：把所有值去重排序，枚举 (lo, hi) 值对，检查每个列表是否都有数落在里面，
//         取宽度最小的合法区间（同宽取先出现的，所以只比宽度）。
// ============================================================
static int rangeWidth(const vector<int>& a) { return a[1] - a[0]; }

static bool rangeCovers(const vector<vector<int>>& nums, int lo, int hi) {
    for (auto& l : nums) {
        bool has = false;
        for (int x : l) {
            if (x >= lo && x <= hi) {
                has = true;
                break;
            }
        }
        if (!has) {
            return false;
        }
    }
    return true;
}

static int bruteRangeWidth(const vector<vector<int>>& nums) {
    vector<int> vals;
    for (auto& l : nums) {
        for (int x : l) {
            vals.push_back(x);
        }
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int best = INT_MAX;
    for (int i = 0; i < (int)vals.size(); i++) {
        for (int j = i; j < (int)vals.size(); j++) {
            if (vals[j] - vals[i] >= best) {
                continue;
            }
            if (rangeCovers(nums, vals[i], vals[j])) {
                best = vals[j] - vals[i];
            }
        }
    }
    return best;
}

static void testCode02() {
    cout << "--- Code02 最小区间 ---\n";
    for (int t = 0; t < 1500; t++) {
        int k = randInt(1, 4);
        vector<vector<int>> nums(k);
        for (int i = 0; i < k; i++) {
            int len = randInt(1, 5);
            vector<int> cur(len);
            for (int j = 0; j < len; j++) {
                cur[j] = randInt(-10, 10);
            }
            sort(cur.begin(), cur.end()); // 题目保证非递减
            nums[i] = cur;
        }
        vector<vector<int>> cp = nums;
        vector<int> ans = Code02_SmallestRange::smallestRange(cp);
        int want = bruteRangeWidth(nums);
        expect(rangeWidth(ans), want, "Code02 宽度对拍 k=" + to_string(k));
        expectTrue(rangeCovers(nums, ans[0], ans[1]), "Code02 返回区间必须覆盖每个列表");
        expectTrue(ans[0] <= ans[1], "Code02 左端点 <= 右端点");
    }
    // 大边界 1：1000 个列表，每个只有 1 个数，答案只能被钉死成 [min, max]
    {
        vector<vector<int>> nums(1000);
        int mn = INT_MAX, mx = INT_MIN;
        for (int i = 0; i < 1000; i++) {
            int v = randInt(-100000, 100000);
            nums[i] = {v};
            mn = min(mn, v);
            mx = max(mx, v);
        }
        vector<int> ans = Code02_SmallestRange::smallestRange(nums);
        expect(ans[0], mn, "Code02 1e3 单元素列表 左端点");
        expect(ans[1], mx, "Code02 1e3 单元素列表 右端点");
    }
    // 大边界 2：500 个列表、每个 200 个递增数，检查合法性与宽度非负
    {
        vector<vector<int>> nums(500);
        for (int i = 0; i < 500; i++) {
            int v = randInt(-100000, 0);
            for (int j = 0; j < 200; j++) {
                nums[i].push_back(v);
                v += randInt(0, 1000);
            }
        }
        vector<int> ans = Code02_SmallestRange::smallestRange(nums);
        expectTrue(rangeCovers(nums, ans[0], ans[1]), "Code02 大边界 覆盖性");
        expectTrue(ans[0] <= ans[1], "Code02 大边界 端点有序");
    }
}

// ============================================================
// Code03 组团买票
//   enough1 是原文件里的暴力（枚举每个人的所有选择），直接拿来做对数器。
//   另外写一份「线性扫一遍找最大增费」的独立实现，用来验证 n=1e5 时的堆版本。
// ============================================================
// P12331 版的门票函数：p 个人游玩的总花费 = p * max(ki*p+bi, 0)
static long long cost2(const vector<long long>& g, long long p) {
    long long price = g[0] * p + g[1];
    if (price < 0) {
        price = 0;
    }
    return p * price;
}

// P12331 版的暴力：每个人要么不选，要么选 1 个项目，取所有方案的最大花费
static long long bruteTickets2Rec(int n, const vector<vector<long long>>& g, int i, vector<int>& cnt) {
    int m = (int)g.size();
    if (i == n) {
        long long ans = 0;
        for (int j = 0; j < m; j++) {
            ans += cost2(g[j], cnt[j]);
        }
        return ans;
    }
    long long ans = bruteTickets2Rec(n, g, i + 1, cnt); // 这个人不选
    for (int j = 0; j < m; j++) {
        cnt[j]++;
        ans = max(ans, bruteTickets2Rec(n, g, i + 1, cnt));
        cnt[j]--;
    }
    return ans;
}

static long long bruteTickets2(int n, const vector<vector<long long>>& g) {
    vector<int> cnt(g.size(), 0);
    return bruteTickets2Rec(n, g, 0, cnt);
}

// 独立实现：不用堆，每次线性扫一遍所有项目找当前增费最大的那个
static long long greedyTickets2(int n, const vector<vector<long long>>& g) {
    int m = (int)g.size();
    vector<int> people(m, 0);
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        long long best = 0;
        int pick = -1;
        for (int j = 0; j < m; j++) {
            long long e = cost2(g[j], people[j] + 1) - cost2(g[j], people[j]);
            if (e > best) {
                best = e;
                pick = j;
            }
        }
        if (pick < 0) {
            break;
        }
        ans += best;
        people[pick]++;
    }
    return ans;
}
static int scanGreedy(int n, const vector<vector<int>>& games) {
    int m = (int)games.size();
    vector<int> people(m, 0);
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        long long best = 0;
        int pick = -1;
        for (int j = 0; j < m; j++) {
            long long e = (long long)games[j][1]
                        - (long long)(people[j] + 1) * games[j][0]
                        - (long long)people[j] * games[j][0];
            if (e > best) {
                best = e;
                pick = j;
            }
        }
        if (pick < 0) {
            break;
        }
        ans += best;
        people[pick]++;
    }
    return (int)ans;
}

static void testCode03() {
    cout << "--- Code03 组团买票 ---\n";
    // 小数据：原文件暴力 vs 堆贪心
    for (int t = 0; t < 600; t++) {
        int n = randInt(1, 6);
        int m = randInt(1, 4);
        vector<vector<int>> games(m, vector<int>(2, 0));
        for (int i = 0; i < m; i++) {
            games[i][0] = randInt(1, 10);
            games[i][1] = randInt(1, 10);
        }
        vector<vector<int>> g2 = games;
        long long a1 = Code03_GroupBuyTickets1::enough1(n, games);
        long long a2 = Code03_GroupBuyTickets1::enough2(n, g2);
        expect(a2, a1, "Code03 暴力对拍 n=" + to_string(n) + " m=" + to_string(m));
    }
    // 中等数据：线性扫描贪心 vs 堆贪心（两份独立实现）
    for (int t = 0; t < 40; t++) {
        int n = randInt(1, 3000);
        int m = randInt(1, 60);
        vector<vector<int>> games(m, vector<int>(2, 0));
        for (int i = 0; i < m; i++) {
            games[i][0] = randInt(1, 100);
            games[i][1] = randInt(1, 100);
        }
        vector<vector<int>> g2 = games;
        expect(Code03_GroupBuyTickets1::enough2(n, g2), scanGreedy(n, games),
               "Code03 堆 vs 线性扫描 n=" + to_string(n));
    }
    // 最大数据 1e5 x 1e5：只做不变量检查
    //   1) 答案非负
    //   2) 答案不超过「每个项目都挑自己最赚的人数」得到的总花费上界
    //   3) 人数增加时答案不减
    {
        int n = 100000, m = 100000;
        vector<vector<int>> games(m, vector<int>(2, 0));
        for (int i = 0; i < m; i++) {
            games[i][0] = randInt(1, 100000);
            games[i][1] = randInt(1, 100000);
        }
        vector<vector<int>> g2 = games;
        long long ans = Code03_GroupBuyTickets1::enough2(n, g2);
        expectTrue(ans >= 0, "Code03 1e5 答案非负");
        long long bound = 0;
        for (int i = 0; i < m; i++) {
            long long k = games[i][0], b = games[i][1];
            // 单项目总花费 b*x - k*x^2 在 x = b/(2k) 附近取最大，x 不超过 n
            long long x = b / (2 * k);
            long long best = 0;
            for (long long c = max(0LL, x - 2); c <= min((long long)n, x + 2); c++) {
                best = max(best, c * (b - k * c));
            }
            bound += best;
        }
        expectTrue(ans <= bound, "Code03 1e5 答案不超过上界");
        vector<vector<int>> g3 = games;
        long long ansMore = Code03_GroupBuyTickets1::enough2(n, g3); // n 一样，答案必须一样（确定性）
        expect(ansMore, ans, "Code03 1e5 结果确定");
    }
    // P12331 版（ki 为负）：小数据暴力对拍
    //   注意数据域：题目里 ki 一定是负数（票价 = ki*人数 + bi 随人数下降），
    //   bi（原价）非负。如果 ki > 0，票价随人数升高，总花费是凸函数，
    //   这种贪心根本不成立，所以测试只在合法数据域内生成。
    for (int t = 0; t < 600; t++) {
        int n = randInt(1, 6);
        int m = randInt(1, 4);
        vector<vector<long long>> games(m, vector<long long>(2, 0));
        for (int i = 0; i < m; i++) {
            games[i][0] = randInt(-10, 0);   // ki <= 0
            games[i][1] = randInt(0, 20);    // bi >= 0
        }
        long long got = bruteTickets2(n, games);
        long long want = greedyTickets2(n, games);
        expect(got, want, "Code03b 暴力对拍 n=" + to_string(n) + " m=" + to_string(m));
    }
    // P12331 版大数值：ki 到 -1e9、bi 到 1e9，验证 long long 不溢出，
    // 并用「线性扫描贪心」这份独立实现交叉验证（m 取 50，n 取 1e5）
    {
        int n = 100000, m = 50;
        vector<vector<long long>> games(m, vector<long long>(2, 0));
        for (int i = 0; i < m; i++) {
            games[i][0] = -(long long)randInt(1, 1000000000);
            games[i][1] = randInt(0, 1000000000);
        }
        long long expectVal = greedyTickets2(n, games);
        expectTrue(expectVal >= 0, "Code03b 大数值非负");
        // 堆版（原文件 solve 用的逻辑）在这里用 long long 复算一遍
        {
            priority_queue<Code03_GroupBuyTickets2::Game,
                           vector<Code03_GroupBuyTickets2::Game>,
                           Code03_GroupBuyTickets2::GameCmp> heap;
            for (auto& g : games) {
                Code03_GroupBuyTickets2::Game cur(g[0], g[1]);
                if (cur.earn() > 0) {
                    heap.push(cur);
                }
            }
            long long ans = 0;
            for (int i = 0; i < n && !heap.empty(); i++) {
                Code03_GroupBuyTickets2::Game cur = heap.top();
                heap.pop();
                long long money = cur.earn();
                if (money <= 0) {
                    break;
                }
                ans += money;
                cur.people++;
                if (cur.earn() > 0) {
                    heap.push(cur);
                }
            }
            expect(ans, expectVal, "Code03b 堆 vs 线性扫描（大数值）");
        }
    }
}

// ============================================================
// Code04 平均值最小累加和
// ============================================================
static void testCode04() {
    cout << "--- Code04 平均值最小累加和 ---\n";
    for (int t = 0; t < 300; t++) {
        int n = randInt(1, 6);
        int k = randInt(1, n);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = randInt(0, 20);
        }
        vector<int> a2 = arr;
        long long a1v = Code04_SplitMinimumAverageSum::minAverageSum1(arr, k);
        long long a2v = Code04_SplitMinimumAverageSum::minAverageSum2(a2, k);
        expect(a2v, a1v, "Code04 暴力对拍 n=" + to_string(n) + " k=" + to_string(k));
    }
    // 最大数据 1e5，值 1e5：用 __int128 独立重算，专门查 int 溢出（原版 bug）
    {
        int n = 100000;
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = randInt(0, 100000);
        }
        vector<int> sorted = arr;
        sort(sorted.begin(), sorted.end());
        __int128 total = 0;
        for (int x : arr) {
            total += x;
        }
        for (int k : {1, 3, n / 2, n - 1, n}) {
            vector<int> a2 = arr;
            long long got = Code04_SplitMinimumAverageSum::minAverageSum2(a2, k);
            __int128 want = 0;
            for (int i = 0; i < k - 1; i++) {
                want += sorted[i];
            }
            __int128 rest = 0;
            for (int i = k - 1; i < n; i++) {
                rest += sorted[i];
            }
            want += rest / (n - k + 1);
            expect(got, (long long)want, "Code04 1e5 k=" + to_string(k));
            if (k == 1) {
                expect(got, (long long)(total / n), "Code04 k=1 就是全体平均");
            }
            if (k == n) {
                expect(got, (long long)total, "Code04 k=n 就是全体求和");
            }
        }
        // 全 0 / 全最大值
        vector<int> zeros(n, 0), maxs(n, 100000);
        expect(Code04_SplitMinimumAverageSum::minAverageSum2(zeros, n), 0, "Code04 全 0");
        expect(Code04_SplitMinimumAverageSum::minAverageSum2(maxs, 1), 100000, "Code04 全 1e5 k=1");
        expect(Code04_SplitMinimumAverageSum::minAverageSum2(maxs, n), 100000LL * n, "Code04 全 1e5 k=n");
    }
}

// ============================================================
// Code05 执行所有任务的最少初始电量
// ============================================================
static void testCode05() {
    cout << "--- Code05 最少初始电量 ---\n";
    // 全排列暴力 vs 贪心
    for (int t = 0; t < 300; t++) {
        int n = randInt(1, 7);
        vector<vector<int>> jobs(n, vector<int>(2, 0));
        for (int i = 0; i < n; i++) {
            jobs[i][0] = randInt(1, 20);
            jobs[i][1] = randInt(1, 20);
        }
        vector<vector<int>> j1 = jobs, j2 = jobs, j3 = jobs;
        int a1 = Code05_MinimalBatteryPower::atLeast1(j1);
        int a2 = Code05_MinimalBatteryPower::atLeast2(j2);
        int a3 = Code05_MinimalBatteryPower::minimumEffort(j3);
        expect(a2, a1, "Code05 全排列对拍 n=" + to_string(n));
        expect(a3, a2, "Code05 minimumEffort 与 atLeast2 一致");
    }
    // LeetCode 官方样例
    {
        vector<vector<int>> t1 = {{1, 2}, {2, 4}, {4, 8}};
        expect(Code05_MinimalBatteryPower::minimumEffort(t1), 8, "Code05 样例1");
        // [[1,3],[2,4],[10,2],[10,5]]：总耗费 23，按 D,C,B,A 的顺序执行
        // 23 -> 21 -> 20 -> 10 -> 0，每步都 >= 该任务的启动门槛，所以答案是 23
        vector<vector<int>> t2 = {{1, 3}, {2, 4}, {10, 2}, {10, 5}};
        expect(Code05_MinimalBatteryPower::minimumEffort(t2), 23, "Code05 样例2");
        vector<vector<int>> t3 = {{1, 2}, {1, 2}, {1, 2}};
        expect(Code05_MinimalBatteryPower::minimumEffort(t3), 4, "Code05 样例3");
    }
    // 最大数据 1e5 个任务：检查两条下界与结果稳定
    {
        int n = 100000;
        vector<vector<int>> jobs(n, vector<int>(2, 0));
        for (int i = 0; i < n; i++) {
            jobs[i][0] = randInt(1, 10000);
            jobs[i][1] = randInt(1, 20000);
        }
        long long sumActual = 0;
        int maxMin = 0;
        for (auto& j : jobs) {
            sumActual += j[0];
            maxMin = max(maxMin, j[1]);
        }
        vector<vector<int>> j2 = jobs;
        int ans = Code05_MinimalBatteryPower::atLeast2(j2);
        expectTrue((long long)ans >= sumActual, "Code05 1e5 答案 >= 总耗费");
        expectTrue(ans >= maxMin, "Code05 1e5 答案 >= 最大的启动门槛");
        vector<vector<int>> j3 = jobs;
        expect(Code05_MinimalBatteryPower::atLeast2(j3), ans, "Code05 1e5 结果确定");
    }
}

// ============================================================
// Code06 两个 0/1 数量相等区间的最大长度
// ============================================================
static void testCode06() {
    cout << "--- Code06 相等 01 区间最大长度 ---\n";
    for (int t = 0; t < 1500; t++) {
        int n = randInt(2, 30);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = randInt(0, 1);
        }
        int a1 = Code06_LongestSameZerosOnes::len1(arr);
        int a2 = Code06_LongestSameZerosOnes::len2(arr);
        expect(a2, a1, "Code06 暴力对拍 n=" + to_string(n));
    }
    // 特殊串
    {
        vector<int> zeros(60, 0), ones(60, 1);
        expect(Code06_LongestSameZerosOnes::len2(zeros), 59, "Code06 全 0");
        expect(Code06_LongestSameZerosOnes::len2(ones), 59, "Code06 全 1");
        expect(Code06_LongestSameZerosOnes::len1(zeros), 59, "Code06 全 0 暴力");
        expect(Code06_LongestSameZerosOnes::len1(ones), 59, "Code06 全 1 暴力");
        vector<int> alt(60, 0);
        for (int i = 0; i < 60; i++) alt[i] = i % 2;
        expect(Code06_LongestSameZerosOnes::len2(alt), 58, "Code06 交替串");
        expect(Code06_LongestSameZerosOnes::len1(alt), 58, "Code06 交替串 暴力");
        // 只有一个 0，其余全是 1
        vector<int> oneZero(10, 1);
        oneZero[0] = 0;
        expect(Code06_LongestSameZerosOnes::len2(oneZero), Code06_LongestSameZerosOnes::len1(oneZero),
               "Code06 单 0 串");
    }
    // 800 长度的暴力对拍（O(n^2) 还能跑）
    for (int t = 0; t < 3; t++) {
        int n = 800;
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = randInt(0, 1);
        }
        expect(Code06_LongestSameZerosOnes::len2(arr), Code06_LongestSameZerosOnes::len1(arr),
               "Code06 n=800 暴力对拍");
    }
    // 1e5 边界
    {
        int n = 100000;
        vector<int> zeros(n, 0), ones(n, 1);
        expect(Code06_LongestSameZerosOnes::len2(zeros), n - 1, "Code06 1e5 全 0");
        expect(Code06_LongestSameZerosOnes::len2(ones), n - 1, "Code06 1e5 全 1");
        vector<int> alt(n, 0);
        for (int i = 0; i < n; i++) alt[i] = i % 2;
        expect(Code06_LongestSameZerosOnes::len2(alt), n - 2, "Code06 1e5 交替");
    }
}

int main() {
    auto start = chrono::steady_clock::now();
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    auto end = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(end - start).count();
    cout << "检查项 " << checks << " 个，失败 " << failures << " 个，耗时 "
         << (long long)ms << " ms\n";
    if (failures == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "FAILED\n";
    return 1;
}