// ============================================================
// 第 082 集【必备】动态规划中用观察优化枚举的技巧-上  ·  tests.cpp
// 对拍 + 边界检查：
//   Code01_Stock1        O(n) 单次最值      vs  枚举所有买入/卖出对
//   Code02_Stock2        上坡求和           vs  持股/空仓状态机（独立实现）
//   Code03_Stock3        4 个版本           vs  「已做交易数 + 是否持股」逐日决策暴力
//   Code04_Stock4        3 个版本           vs  逐日决策暴力；k=2 时与 Stock3 交叉验证
//   Code05_Stack5        两个变量滚动       vs  不带记忆化的决策枚举；fee=0 时 == Stock2
//   Code06_Stack6        prepare/done       vs  三态（可买/持股/冷冻）决策枚举
//   Code07_DiSequence    递归 / dp / 前缀和 vs  全排列暴力计数
// 另含各题最大数据边界（n = 1e5、s 长度 1000）检查。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN

#include "Code01_Stock1.cpp"
#include "Code02_Stock2.cpp"
#include "Code03_Stock3.cpp"
#include "Code04_Stock4.cpp"
#include "Code05_Stack5.cpp"
#include "Code06_Stack6.cpp"
#include "Code07_DiSequence.cpp"

static int fails = 0;
static long long checks = 0;

static void check(bool ok, const string& msg) {
    checks++;
    if (!ok) {
        fails++;
        cout << "[FAIL] " << msg << "\n";
    }
}

// ============================================================
// 一、Code01_Stock1：枚举所有 i < j 的 (prices[j] - prices[i])
// ============================================================
static int bruteStock1(const vector<int>& p) {
    int best = 0;
    for (int i = 0; i < (int)p.size(); i++) {
        for (int j = i + 1; j < (int)p.size(); j++) {
            best = max(best, p[j] - p[i]);
        }
    }
    return best;
}

static void testStock1() {
    // 官方示例
    {
        vector<int> a = {7, 1, 5, 3, 6, 4};
        check(Code01_Stock1::maxProfit(a) == 5, "Stock1 [7,1,5,3,6,4] 应为 5");
        vector<int> b = {7, 6, 4, 3, 1};
        check(Code01_Stock1::maxProfit(b) == 0, "Stock1 [7,6,4,3,1] 应为 0");
        vector<int> c = {1};
        check(Code01_Stock1::maxProfit(c) == 0, "Stock1 单元素应为 0");
    }

    mt19937 rng(8201);
    for (int iter = 0; iter < 300; iter++) {
        int n = 2 + (int)(rng() % 40);
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 50);
        }
        int got = Code01_Stock1::maxProfit(p);
        int exp = bruteStock1(p);
        if (got != exp) {
            check(false, "Stock1 对拍失败 n=" + to_string(n) + " got=" + to_string(got) + " exp=" + to_string(exp));
        } else {
            checks++;
        }
    }

    // 边界：n = 1e5 单调上升，答案 = prices[n-1] - prices[0]
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = i; // 0..99999
        }
        check(Code01_Stock1::maxProfit(p) == n - 1, "Stock1 n=1e5 上升序列应为 99999");
        // 单调下降 -> 0
        reverse(p.begin(), p.end());
        check(Code01_Stock1::maxProfit(p) == 0, "Stock1 n=1e5 下降序列应为 0");
    }
}

// ============================================================
// 二、Code02_Stock2：持股/空仓双状态逐日递推（与原题「上坡求和」不同写法）
// ============================================================
static int bruteStock2(const vector<int>& p) {
    long long cash = 0, hold = LLONG_MIN / 4;
    for (int x : p) {
        long long newHold = max(hold, cash - x);
        long long newCash = max(cash, hold + x);
        hold = newHold;
        cash = newCash;
    }
    return (int)cash;
}

static void testStock2() {
    {
        vector<int> a = {7, 1, 5, 3, 6, 4};
        check(Code02_Stock2::maxProfit(a) == 7, "Stock2 [7,1,5,3,6,4] 应为 7");
        vector<int> b = {1, 2, 3, 4, 5};
        check(Code02_Stock2::maxProfit(b) == 4, "Stock2 [1,2,3,4,5] 应为 4");
        vector<int> c = {7, 6, 4, 3, 1};
        check(Code02_Stock2::maxProfit(c) == 0, "Stock2 [7,6,4,3,1] 应为 0");
        vector<int> d = {1};
        check(Code02_Stock2::maxProfit(d) == 0, "Stock2 单元素应为 0");
    }

    mt19937 rng(8202);
    for (int iter = 0; iter < 300; iter++) {
        int n = 2 + (int)(rng() % 40);
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 50);
        }
        int got = Code02_Stock2::maxProfit(p);
        int exp = bruteStock2(p);
        if (got != exp) {
            check(false, "Stock2 对拍失败 n=" + to_string(n) + " got=" + to_string(got) + " exp=" + to_string(exp));
        } else {
            checks++;
        }
    }

    // 边界 n = 1e5：锯齿序列 0,10000,0,10000,... -> 每段上坡 10000，共 50000 段
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (i % 2 == 0) ? 0 : 10000;
        }
        check(Code02_Stock2::maxProfit(p) == 500000000, "Stock2 n=1e5 锯齿序列应为 5e8（不溢出 int）");
        check(bruteStock2(p) == 500000000, "Stock2 n=1e5 状态机应同为 5e8");
    }
}

// ============================================================
// 三、Code03_Stock3：「已做交易数 + 是否持股」逐日决策暴力
//   rec(i, t, hold)：第 i 天起，已经完成 t 笔交易，当前是否持股
// ============================================================
static int n3;
static vector<int> p3;
static long long memo3[64][4][2];
static bool vis3[64][4][2];

static long long rec3(int i, int t, int hold) {
    if (i == n3) {
        return 0;
    }
    if (vis3[i][t][hold]) {
        return memo3[i][t][hold];
    }
    long long ans = rec3(i + 1, t, hold); // 今天什么都不做
    if (hold) {
        ans = max(ans, (long long)p3[i] + rec3(i + 1, t + 1, 0)); // 卖出，交易数 +1
    } else if (t < 2) {
        ans = max(ans, (long long)-p3[i] + rec3(i + 1, t, 1)); // 买入
    }
    vis3[i][t][hold] = true;
    memo3[i][t][hold] = ans;
    return ans;
}

static int bruteStock3(const vector<int>& p) {
    n3 = (int)p.size();
    p3 = p;
    memset(vis3, 0, sizeof(vis3));
    return (int)rec3(0, 0, 0);
}

static void testStock3() {
    {
        vector<int> a = {3, 3, 5, 0, 0, 3, 1, 4};
        check(Code03_Stock3::maxProfit1(a) == 6, "Stock3 官方示例1 应为 6");
        check(Code03_Stock3::maxProfit2(a) == 6, "Stock3 版本2 官方示例1 应为 6");
        check(Code03_Stock3::maxProfit3(a) == 6, "Stock3 版本3 官方示例1 应为 6");
        check(Code03_Stock3::maxProfit4(a) == 6, "Stock3 版本4 官方示例1 应为 6");
        vector<int> b = {1, 2, 3, 4, 5};
        check(Code03_Stock3::maxProfit4(b) == 4, "Stock3 [1,2,3,4,5] 应为 4");
        vector<int> c = {7, 6, 4, 3, 1};
        check(Code03_Stock3::maxProfit4(c) == 0, "Stock3 全下降应为 0");
        vector<int> d = {1};
        check(Code03_Stock3::maxProfit1(d) == 0, "Stock3 单元素（版本1）应为 0");
        check(Code03_Stock3::maxProfit2(d) == 0, "Stock3 单元素（版本2）应为 0");
        check(Code03_Stock3::maxProfit3(d) == 0, "Stock3 单元素（版本3）应为 0");
        check(Code03_Stock3::maxProfit4(d) == 0, "Stock3 单元素（版本4）应为 0");
    }

    mt19937 rng(8203);
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 12);
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 30);
        }
        int v1 = Code03_Stock3::maxProfit1(p);
        int v2 = Code03_Stock3::maxProfit2(p);
        int v3 = Code03_Stock3::maxProfit3(p);
        int v4 = Code03_Stock3::maxProfit4(p);
        int exp = bruteStock3(p);
        if (v1 != exp || v2 != exp || v3 != exp || v4 != exp) {
            check(false, "Stock3 对拍失败 n=" + to_string(n) + " v1=" + to_string(v1) + " v2=" + to_string(v2) +
                             " v3=" + to_string(v3) + " v4=" + to_string(v4) + " brute=" + to_string(exp));
        } else {
            checks += 4;
        }
    }

    // 边界 n = 1e5：版本1 是 O(n^2)（原作者标注会超时），只测 2/3/4 三个版本
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 10001);
        }
        int v2 = Code03_Stock3::maxProfit2(p);
        int v3 = Code03_Stock3::maxProfit3(p);
        int v4 = Code03_Stock3::maxProfit4(p);
        check(v2 == v3 && v3 == v4, "Stock3 n=1e5 版本2/3/4 不一致 " + to_string(v2) + " " + to_string(v3) + " " +
                                        to_string(v4));
        // 与逐日决策暴力交叉验证：拿前 40 天单独算
        vector<int> cut(p.begin(), p.begin() + 40);
        check(Code03_Stock3::maxProfit4(cut) == bruteStock3(cut), "Stock3 n=40 交叉验证失败");
    }
}

// ============================================================
// 四、Code04_Stock4：同样用逐日决策暴力，只是交易笔数上限变成 k
// ============================================================
static int n4, k4;
static vector<int> p4;
static long long memo4[64][8][2];
static bool vis4[64][8][2];

static long long rec4(int i, int t, int hold) {
    if (i == n4) {
        return 0;
    }
    if (vis4[i][t][hold]) {
        return memo4[i][t][hold];
    }
    long long ans = rec4(i + 1, t, hold);
    if (hold) {
        ans = max(ans, (long long)p4[i] + rec4(i + 1, t + 1, 0));
    } else if (t < k4) {
        ans = max(ans, (long long)-p4[i] + rec4(i + 1, t, 1));
    }
    vis4[i][t][hold] = true;
    memo4[i][t][hold] = ans;
    return ans;
}

static int bruteStock4(int k, const vector<int>& p) {
    n4 = (int)p.size();
    k4 = k;
    p4 = p;
    memset(vis4, 0, sizeof(vis4));
    return (int)rec4(0, 0, 0);
}

// 只允许 2 笔交易的暴力解，用来和 Stock3 交叉验证
static int exp2Trades(const vector<int>& p) {
    return bruteStock4(2, p);
}

static void testStock4() {
    {
        vector<int> a = {2, 4, 1};
        check(Code04_Stock4::maxProfit2(2, a) == 2, "Stock4 官方示例1 应为 2");
        vector<int> b = {3, 2, 6, 5, 0, 3};
        check(Code04_Stock4::maxProfit2(2, b) == 7, "Stock4 官方示例2 应为 7");
    }

    mt19937 rng(8204);
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 12);
        int k = (int)(rng() % 4); // 0..3
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 30);
        }
        int v1 = Code04_Stock4::maxProfit1(k, p);
        int v2 = Code04_Stock4::maxProfit2(k, p);
        int v3 = Code04_Stock4::maxProfit3(k, p);
        int exp = bruteStock4(k, p);
        if (v1 != exp || v2 != exp || v3 != exp) {
            check(false, "Stock4 对拍失败 n=" + to_string(n) + " k=" + to_string(k) + " v1=" + to_string(v1) +
                             " v2=" + to_string(v2) + " v3=" + to_string(v3) + " brute=" + to_string(exp));
        } else {
            checks += 3;
        }
        // k=2 时与 Stock3 的独立实现互相验证（Stock4 限 2 笔 == Stock3）
        vector<int> q = p;
        int s4two = Code04_Stock4::maxProfit2(2, p);
        if (s4two != Code03_Stock3::maxProfit4(q) || s4two != exp2Trades(p)) {
            check(false, "Stock4 k=2 与 Stock3 不一致 n=" + to_string(n) + " stock4=" + to_string(s4two) +
                             " stock3=" + to_string(Code03_Stock3::maxProfit4(q)) + " brute=" + to_string(exp2Trades(p)));
        } else {
            checks++;
        }
    }

    // 剪枝分支：k >= n/2 时应等于无限次交易（股票问题2）
    for (int iter = 0; iter < 100; iter++) {
        int n = 2 + (int)(rng() % 10);
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 20);
        }
        int k = n / 2 + (int)(rng() % 5);
        int v2 = Code04_Stock4::maxProfit2(k, p);
        vector<int> q = p;
        int exp = Code02_Stock2::maxProfit(q);
        if (v2 != exp) {
            check(false, "Stock4 剪枝分支失败 n=" + to_string(n) + " k=" + to_string(k));
        } else {
            checks++;
        }
    }

    // 边界 n = 1e5（k 较小，版本1 的 O(k n^2) 会超时，只测 2/3）
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 10001);
        }
        for (int k : {0, 1, 3, 17}) {
            int v2 = Code04_Stock4::maxProfit2(k, p);
            int v3 = Code04_Stock4::maxProfit3(k, p);
            check(v2 == v3, "Stock4 n=1e5 k=" + to_string(k) + " 版本2/3 不一致 " + to_string(v2) + " " + to_string(v3));
        }
        // k 很大 -> 走剪枝，等于 Stock2
        int v2 = Code04_Stock4::maxProfit2(n, p);
        vector<int> q = p;
        check(v2 == Code02_Stock2::maxProfit(q), "Stock4 n=1e5 k=n 应等于 Stock2（剪枝分支）");
    }
}

// ============================================================
// 五、Code05_Stack5：不带记忆化的决策枚举（买 / 卖 / 等）
// ============================================================
static int n5;
static vector<int> p5;

static long long rec5(int i, int hold, int fee) {
    if (i == n5) {
        return 0;
    }
    if (hold) {
        // 要么继续持有，要么今天卖掉（付一次手续费）
        return max(rec5(i + 1, 1, fee), (long long)p5[i] - fee + rec5(i + 1, 0, fee));
    }
    return max(rec5(i + 1, 0, fee), (long long)-p5[i] + rec5(i + 1, 1, fee));
}

static int bruteStock5(const vector<int>& p, int fee) {
    n5 = (int)p.size();
    p5 = p;
    return (int)rec5(0, 0, fee);
}

static void testStock5() {
    {
        vector<int> a = {1, 3, 2, 8, 4, 9};
        check(Code05_Stack5::maxProfit(a, 2) == 8, "Stock5 官方示例 应为 8");
        vector<int> b = {1, 3, 7, 5, 10, 3};
        check(Code05_Stack5::maxProfit(b, 3) == 6, "Stock5 示例2 应为 6");
        vector<int> c = {1};
        check(Code05_Stack5::maxProfit(c, 5) == 0, "Stock5 单元素应为 0");
    }

    mt19937 rng(8205);
    for (int iter = 0; iter < 200; iter++) {
        int n = 1 + (int)(rng() % 11); // 递归无记忆化，n 控制小一点
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 25);
        }
        int fee = (int)(rng() % 6);
        int got = Code05_Stack5::maxProfit(p, fee);
        int exp = bruteStock5(p, fee);
        if (got != exp) {
            check(false, "Stock5 对拍失败 n=" + to_string(n) + " fee=" + to_string(fee) + " got=" + to_string(got) +
                             " exp=" + to_string(exp));
        } else {
            checks++;
        }
    }

    // fee = 0 时，含手续费问题退化成股票问题 2
    for (int iter = 0; iter < 100; iter++) {
        int n = 1 + (int)(rng() % 30);
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 30);
        }
        vector<int> q = p;
        int got = Code05_Stack5::maxProfit(p, 0);
        int exp = Code02_Stock2::maxProfit(q);
        if (got != exp) {
            check(false, "Stock5 fee=0 应与 Stock2 一致 n=" + to_string(n));
        } else {
            checks++;
        }
    }

    // 边界 n = 1e5
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 10001);
        }
        int got = Code05_Stack5::maxProfit(p, 3);
        check(got >= 0, "Stock5 n=1e5 结果应为非负");
        vector<int> q = p;
        int fee0 = Code05_Stack5::maxProfit(p, 0);
        check(fee0 == Code02_Stock2::maxProfit(q), "Stock5 n=1e5 fee=0 应等于 Stock2");
    }
}

// ============================================================
// 六、Code06_Stack6：三态（0 可买 / 1 持股 / 2 冷冻）决策枚举
// ============================================================
static int n6;
static vector<int> p6;
static long long memo6[24][3];
static bool vis6[24][3];

static long long rec6(int i, int state) {
    if (i == n6) {
        return 0;
    }
    if (vis6[i][state]) {
        return memo6[i][state];
    }
    long long ans;
    if (state == 1) {
        // 持股：继续持有，或卖出 -> 明天进入冷冻期
        ans = max(rec6(i + 1, 1), (long long)p6[i] + rec6(i + 1, 2));
    } else if (state == 2) {
        // 冷冻期：只能什么都不做
        ans = rec6(i + 1, 0);
    } else {
        // 可买：买入，或继续空仓
        ans = max(rec6(i + 1, 0), (long long)-p6[i] + rec6(i + 1, 1));
    }
    vis6[i][state] = true;
    memo6[i][state] = ans;
    return ans;
}

static int bruteStock6(const vector<int>& p) {
    n6 = (int)p.size();
    p6 = p;
    memset(vis6, 0, sizeof(vis6));
    return (int)rec6(0, 0);
}

static void testStock6() {
    {
        vector<int> a = {1, 2, 3, 0, 2};
        check(Code06_Stack6::maxProfit1(a) == 3, "Stock6 官方示例1 应为 3（版本1）");
        check(Code06_Stack6::maxProfit2(a) == 3, "Stock6 官方示例1 应为 3（版本2）");
        vector<int> b = {1};
        check(Code06_Stack6::maxProfit1(b) == 0, "Stock6 单元素（版本1）应为 0");
        check(Code06_Stack6::maxProfit2(b) == 0, "Stock6 单元素（版本2）应为 0");
        vector<int> c = {1, 2};
        check(Code06_Stack6::maxProfit1(c) == 1, "Stock6 [1,2] 应为 1");
        check(Code06_Stack6::maxProfit2(c) == 1, "Stock6 [1,2] 版本2 应为 1");
    }

    mt19937 rng(8206);
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 14);
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 25);
        }
        int v1 = Code06_Stack6::maxProfit1(p);
        int v2 = Code06_Stack6::maxProfit2(p);
        int exp = bruteStock6(p);
        if (v1 != exp || v2 != exp) {
            check(false, "Stock6 对拍失败 n=" + to_string(n) + " v1=" + to_string(v1) + " v2=" + to_string(v2) +
                             " brute=" + to_string(exp));
        } else {
            checks += 2;
        }
    }

    // 边界 n = 1e5
    {
        int n = 100000;
        vector<int> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = (int)(rng() % 10001);
        }
        int v1 = Code06_Stack6::maxProfit1(p);
        int v2 = Code06_Stack6::maxProfit2(p);
        check(v1 == v2, "Stock6 n=1e5 两版不一致 " + to_string(v1) + " " + to_string(v2));
        // 锯齿 0,10000 交替：每笔只能吃 10000 且中间隔一天，答案 = 50000 * 10000 / 2 上下，
        // 这里只检查不越界、非负、且不超过无冷冻期的 Stock2
        vector<int> q = p;
        check(v2 >= 0 && v2 <= Code02_Stock2::maxProfit(q), "Stock6 n=1e5 应满足 0 <= 答案 <= Stock2");
    }
}

// ============================================================
// 七、Code07_DiSequence：全排列暴力计数
// ============================================================
static int bruteDi(const string& s) {
    int m = (int)s.size() + 1;
    vector<int> perm(m);
    iota(perm.begin(), perm.end(), 0);
    int cnt = 0;
    do {
        bool ok = true;
        for (int i = 0; i + 1 < m; i++) {
            if (s[i] == 'D' && !(perm[i] > perm[i + 1])) {
                ok = false;
                break;
            }
            if (s[i] == 'I' && !(perm[i] < perm[i + 1])) {
                ok = false;
                break;
            }
        }
        if (ok) {
            cnt++;
        }
    } while (next_permutation(perm.begin(), perm.end()));
    return cnt;
}

static void testDiSequence() {
    // 官方示例 / 基础
    check(Code07_DiSequence::numPermsDISequence2("DID") == 5, "DI \"DID\" 应为 5（版本2）");
    check(Code07_DiSequence::numPermsDISequence3("DID") == 5, "DI \"DID\" 应为 5（版本3）");
    check(Code07_DiSequence::numPermsDISequence1("DID") == 5, "DI \"DID\" 应为 5（版本1）");
    check(Code07_DiSequence::numPermsDISequence2("D") == 1, "DI \"D\" 应为 1");
    check(Code07_DiSequence::numPermsDISequence3("I") == 1, "DI \"I\" 应为 1");
    check(Code07_DiSequence::numPermsDISequence3("") == 1, "DI 空串应为 1");

    // 小数据全枚举：长度 1..6 的所有 D/I 串
    for (int len = 1; len <= 6; len++) {
        int total = 1 << len;
        for (int mask = 0; mask < total; mask++) {
            string s(len, 'I');
            for (int i = 0; i < len; i++) {
                if ((mask >> i) & 1) {
                    s[i] = 'D';
                }
            }
            int e1 = Code07_DiSequence::numPermsDISequence1(s);
            int e2 = Code07_DiSequence::numPermsDISequence2(s);
            int e3 = Code07_DiSequence::numPermsDISequence3(s);
            int exp = bruteDi(s);
            if (e1 != exp || e2 != exp || e3 != exp) {
                check(false, "DI 对拍失败 s=" + s + " v1=" + to_string(e1) + " v2=" + to_string(e2) +
                                 " v3=" + to_string(e3) + " brute=" + to_string(exp));
            } else {
                checks += 3;
            }
        }
    }

    // 长度 7、8：挑几个串与全排列暴力对拍（8! = 40320，成本可控）
    mt19937 rng(8207);
    for (int iter = 0; iter < 12; iter++) {
        int len = 7 + (int)(rng() % 2);
        string s(len, 'I');
        for (int i = 0; i < len; i++) {
            s[i] = (rng() % 2) ? 'D' : 'I';
        }
        int e2 = Code07_DiSequence::numPermsDISequence2(s);
        int e3 = Code07_DiSequence::numPermsDISequence3(s);
        int exp = bruteDi(s);
        if (e2 != exp || e3 != exp) {
            check(false, "DI 长度8对拍失败 s=" + s + " v2=" + to_string(e2) + " v3=" + to_string(e3) +
                             " brute=" + to_string(exp));
        } else {
            checks += 2;
        }
    }

    // 中长度：版本2 与版本3 互相验证（版本2 是 O(n^3)，跑到 120 就够）
    for (int iter = 0; iter < 20; iter++) {
        int len = 20 + (int)(rng() % 101);
        string s(len, 'I');
        for (int i = 0; i < len; i++) {
            s[i] = (rng() % 3 == 0) ? 'D' : 'I';
        }
        int e2 = Code07_DiSequence::numPermsDISequence2(s);
        int e3 = Code07_DiSequence::numPermsDISequence3(s);
        check(e2 == e3, "DI 长度 " + to_string(len) + " 版本2/3 不一致 " + to_string(e2) + " " + to_string(e3));
    }

    // 最大边界 len = 1000（LeetCode 上限）：只看版本3，并检查解析解
    {
        string allD(1000, 'D');
        check(Code07_DiSequence::numPermsDISequence3(allD) == 1, "DI 全 D 长度为1000 应为 1（只能单调递减）");
        string allI(1000, 'I');
        check(Code07_DiSequence::numPermsDISequence3(allI) == 1, "DI 全 I 长度为1000 应为 1（只能单调递增）");
        string alt(1000, 'I');
        for (int i = 0; i < 1000; i++) {
            alt[i] = (i % 2 == 0) ? 'D' : 'I';
        }
        int v = Code07_DiSequence::numPermsDISequence3(alt);
        check(v >= 0 && v < 1000000007, "DI 长度1000 交替串结果应在 [0, mod) 内，实际=" + to_string(v));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testStock1();
    cout << "Stock1 ................. done, checks = " << checks << "\n";
    testStock2();
    cout << "Stock2 ................. done, checks = " << checks << "\n";
    testStock3();
    cout << "Stock3 ................. done, checks = " << checks << "\n";
    testStock4();
    cout << "Stock4 ................. done, checks = " << checks << "\n";
    testStock5();
    cout << "Stock5 ................. done, checks = " << checks << "\n";
    testStock6();
    cout << "Stock6 ................. done, checks = " << checks << "\n";
    testDiSequence();
    cout << "DiSequence ............. done, checks = " << checks << "\n";

    if (fails == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "FAILED: " << fails << " case(s)\n";
    return 1;
}