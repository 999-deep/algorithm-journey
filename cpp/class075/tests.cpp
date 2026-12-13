// ============================================================
// 第 075 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：5 个 cpp 的暴力对拍 + 题目最大数据边界检查
//   Code01 : 多重背包（不优化枚举），指数级 DFS 全枚举对拍 + 与 Code02/Code04 互拍
//   Code02 : 二进制分组，同上 + 1e5 个数的最大分组数检查
//   Code03 : 观赏樱花，时间解析 + 完全/多重背包 DFS 暴力对拍
//   Code04 : 单调队列优化，DFS 暴力 + 与 Code01/Code02 互拍 + t=40000 最大规模
//   Code05 : 混合背包/找零，按张展开的 01 背包暴力 + 「剩余张数」独立 O(n*m) 解法交叉验证
// ============================================================
#define NO_MAIN
#include "Code01_BoundedKnapsack.cpp"
#include "Code02_BoundedKnapsackWithBinarySplitting.cpp"
#include "Code03_CherryBlossomViewing.cpp"
#include "Code04_BoundedKnapsackWithMonotonicQueue.cpp"
#include "Code05_MixedKnapsack.cpp"

#include <random>
#include <sstream>
#include <string>

static std::mt19937 rng(75);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

static int fails = 0;
static long long checks = 0;
static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "FAIL: " << what << '\n';
        fails++;
    }
}

// ------------------------------------------------------------
// 指数级 DFS 暴力：多重背包（c[i] 为每种货物的个数上限）
// vi/wi/ci 都是 1 下标；返回值就是最大价值
// ------------------------------------------------------------
static int bi_v[12], bi_w[12], bi_c[12], bi_n, bi_best;
static void dfsBounded(int i, int rest, int cur) {
    if (i > bi_n) {
        if (cur > bi_best) bi_best = cur;
        return;
    }
    for (int k = 0; k <= bi_c[i] && k * bi_w[i] <= rest; k++) {
        dfsBounded(i + 1, rest - k * bi_w[i], cur + k * bi_v[i]);
    }
}
static int bruteBounded(int n, int t, const std::vector<int>& v, const std::vector<int>& w,
                        const std::vector<int>& c) {
    bi_n = n;
    for (int i = 1; i <= n; i++) {
        bi_v[i] = v[i];
        bi_w[i] = w[i];
        bi_c[i] = c[i];
    }
    bi_best = 0;
    dfsBounded(1, t, 0);
    return bi_best;
}

// ------------------------------------------------------------
// 把一组数据灌进 Code01 的静态数组
// ------------------------------------------------------------
static void load01(int n, int t, const std::vector<int>& v, const std::vector<int>& w,
                   const std::vector<int>& c) {
    using C = Code01_BoundedKnapsack;
    C::n = n;
    C::t = t;
    for (int i = 1; i <= n; i++) {
        C::v[i] = v[i];
        C::w[i] = w[i];
        C::c[i] = c[i];
    }
}
static void load04(int n, int t, const std::vector<int>& v, const std::vector<int>& w,
                   const std::vector<int>& c) {
    using C = Code04_BoundedKnapsackWithMonotonicQueue;
    C::n = n;
    C::t = t;
    for (int i = 1; i <= n; i++) {
        C::v[i] = v[i];
        C::w[i] = w[i];
        C::c[i] = c[i];
    }
}
// Code01/Code04 的空间压缩版复用同一份静态 dp，跑之前必须清空（原 Java 也是这个前提）
static void clear01dp() { std::fill(Code01_BoundedKnapsack::dp, Code01_BoundedKnapsack::dp + Code01_BoundedKnapsack::MAXW, 0); }
static void clear04dp() { std::fill(Code04_BoundedKnapsackWithMonotonicQueue::dp, Code04_BoundedKnapsackWithMonotonicQueue::dp + Code04_BoundedKnapsackWithMonotonicQueue::MAXW, 0); }

// 用 Code02 的 run 走完整输入链路（读到 EOF），顺带验证输入输出和二进制分组
static int run02(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    Code02_BoundedKnapsackWithBinarySplitting::run(in, out);
    return std::stoi(out.str());
}
static int run04(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    clear04dp();
    Code04_BoundedKnapsackWithMonotonicQueue::run(in, out);
    return std::stoi(out.str());
}

static std::string boundedInput(int n, int t, const std::vector<int>& v, const std::vector<int>& w,
                                const std::vector<int>& c) {
    std::ostringstream os;
    os << n << ' ' << t << '\n';
    for (int i = 1; i <= n; i++) os << v[i] << ' ' << w[i] << ' ' << c[i] << '\n';
    return os.str();
}

// ============================================================
// Code01 / Code04 ：多重背包（P1776）小数据暴力对拍
// ============================================================
static void testBoundedSmall() {
    using C1 = Code01_BoundedKnapsack;
    using C4 = Code04_BoundedKnapsackWithMonotonicQueue;
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 6);
        int t = rnd(0, 30);
        std::vector<int> v(n + 1), w(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            v[i] = rnd(1, 20);
            w[i] = rnd(1, 10);
            c[i] = rnd(0, 4);
        }
        int want = bruteBounded(n, t, v, w, c);

        load01(n, t, v, w, c);
        int got1 = C1::compute1();
        clear01dp();
        int got2 = C1::compute2();

        load04(n, t, v, w, c);
        int got3 = C4::compute1();
        clear04dp();
        int got4 = C4::compute2();

        int got5 = run02(boundedInput(n, t, v, w, c));
        int got6 = run04(boundedInput(n, t, v, w, c));

        std::ostringstream tag;
        tag << "bounded-small tc=" << tc << " n=" << n << " t=" << t;
        check(got1 == want, tag.str() + " Code01.compute1");
        check(got2 == want, tag.str() + " Code01.compute2");
        check(got3 == want, tag.str() + " Code04.compute1");
        check(got4 == want, tag.str() + " Code04.compute2");
        check(got5 == want, tag.str() + " Code02.run");
        check(got6 == want, tag.str() + " Code04.run");
    }
}

// ============================================================
// Code01 / Code04 ：中等数据，四份实现互拍（不依赖 DFS，n/t 稍大）
// ============================================================
static void testBoundedMedium() {
    using C1 = Code01_BoundedKnapsack;
    using C4 = Code04_BoundedKnapsackWithMonotonicQueue;
    for (int tc = 0; tc < 120; tc++) {
        int n = rnd(1, 20);
        int t = rnd(0, 400);
        std::vector<int> v(n + 1), w(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            v[i] = rnd(1, 1000);
            w[i] = rnd(1, 60);
            c[i] = rnd(0, 12);
        }
        load01(n, t, v, w, c);
        int base = C1::compute1();
        clear01dp();
        int a = C1::compute2();
        int b = run02(boundedInput(n, t, v, w, c));
        load04(n, t, v, w, c);
        int c1 = C4::compute1();
        clear04dp();
        int c2 = C4::compute2();

        std::ostringstream tag;
        tag << "bounded-medium tc=" << tc << " n=" << n << " t=" << t;
        check(a == base, tag.str() + " Code01.compute2");
        check(b == base, tag.str() + " Code02.run");
        check(c1 == base, tag.str() + " Code04.compute1");
        check(c2 == base, tag.str() + " Code04.compute2");
    }
}

// ============================================================
// 题目最大数据边界：n = 100, t = 40000
//   个数最大（1e5）时只能跑 Code02（二进制分组）/ Code04（单调队列）；
//   个数很小（<= 10）时连 Code01 的空间压缩版一起跑
// ============================================================
static void testBoundedMax() {
    using C1 = Code01_BoundedKnapsack;

    // (1) 个数 1e5：Code02 vs Code04，两份完全不同的做法互拍
    {
        int n = 100, t = 40000;
        std::vector<int> v(n + 1), w(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            v[i] = rnd(1, 100000);
            w[i] = rnd(1, 400);
            c[i] = 100000;
        }
        int a = run02(boundedInput(n, t, v, w, c));
        int b = run04(boundedInput(n, t, v, w, c));
        check(a == b, "bounded-max n=100 t=40000 c=1e5 : Code02 vs Code04");
        check(a > 0, "bounded-max 答案非零");
    }

    // (2) 个数很小：Code01 空间压缩 vs Code02 vs Code04，容量打满 40000
    {
        int n = 100, t = 40000;
        std::vector<int> v(n + 1), w(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            v[i] = rnd(1, 1000);
            w[i] = rnd(1, 400);
            c[i] = rnd(1, 10);
        }
        load01(n, t, v, w, c);
        clear01dp();
        int a = C1::compute2();
        int b = run02(boundedInput(n, t, v, w, c));
        int c2 = run04(boundedInput(n, t, v, w, c));
        check(a == b, "bounded-max n=100 t=40000 c<=10 : Code01 vs Code02");
        check(a == c2, "bounded-max n=100 t=40000 c<=10 : Code01 vs Code04");
    }

    // (3) 一个重量 > 容量的货物，任何一份实现都不能选它
    {
        int n = 1, t = 10;
        std::vector<int> v = {0, 100}, w = {0, 11}, c = {0, 5};
        load01(n, t, v, w, c);
        clear01dp();
        check(C1::compute2() == 0, "w > t 的货物不能被选 Code01");
        check(run02(boundedInput(n, t, v, w, c)) == 0, "w > t 的货物不能被选 Code02");
        check(run04(boundedInput(n, t, v, w, c)) == 0, "w > t 的货物不能被选 Code04");
    }
}

// ============================================================
// Code03 ：观赏樱花（P1833）
//   输入 "hh:mm hh:mm" + n + 每行 "花费 价值 数量"，数量 0 表示无限
// ============================================================
static int cb_v[12], cb_w[12], cb_c[12], cb_n, cb_best;
static void dfsComplete(int i, int rest, int cur) {
    if (i > cb_n) {
        if (cur > cb_best) cb_best = cur;
        return;
    }
    int lim = (cb_c[i] == 0) ? rest / cb_w[i] : std::min(cb_c[i], rest / cb_w[i]);
    for (int k = 0; k <= lim; k++) {
        dfsComplete(i + 1, rest - k * cb_w[i], cur + k * cb_v[i]);
    }
}
static int bruteCherry(int n, int t, const std::vector<int>& cost, const std::vector<int>& val,
                       const std::vector<int>& cnt) {
    cb_n = n;
    for (int i = 1; i <= n; i++) {
        cb_w[i] = cost[i];
        cb_v[i] = val[i];
        cb_c[i] = cnt[i];
    }
    cb_best = 0;
    dfsComplete(1, t, 0);
    return cb_best;
}

static void testCherry() {
    for (int tc = 0; tc < 400; tc++) {
        // 先定容量 t，再倒推一段合法的时间区间
        int t = rnd(1, 60);
        int h1 = rnd(6, 20), m1 = rnd(0, 59);
        int total = h1 * 60 + m1 + t;
        int h2 = total / 60, m2 = total % 60;
        if (h2 > 23) continue;

        int n = rnd(1, 5);
        std::vector<int> cost(n + 1), val(n + 1), cnt(n + 1);
        std::ostringstream os;
        os << (h1 < 10 ? "0" : "") << h1 << ':' << (m1 < 10 ? "0" : "") << m1 << ' '
           << (h2 < 10 ? "0" : "") << h2 << ':' << (m2 < 10 ? "0" : "") << m2 << '\n';
        os << n << '\n';
        for (int i = 1; i <= n; i++) {
            cost[i] = rnd(1, 12);
            val[i] = rnd(1, 40);
            cnt[i] = rnd(0, 2) == 0 ? 0 : rnd(1, 5);   // 1/3 概率是「无限」
            os << cost[i] << ' ' << val[i] << ' ' << cnt[i] << '\n';
        }
        int want = bruteCherry(n, t, cost, val, cnt);

        std::istringstream in(os.str());
        std::ostringstream out;
        Code03_CherryBlossomViewing::run(in, out);
        int got = std::stoi(out.str());

        std::ostringstream tag;
        tag << "cherry tc=" << tc << " t=" << t << " n=" << n;
        check(got == want, tag.str());
    }

    // 原题样例：07:30 08:00 容量 30 分钟
    {
        std::istringstream in("07:30 08:00\n3\n10 5 2\n8 3 0\n5 4 1\n");
        std::ostringstream out;
        Code03_CherryBlossomViewing::run(in, out);
        std::vector<int> cost = {0, 10, 8, 5}, val = {0, 5, 3, 4}, cnt = {0, 2, 0, 1};
        check(std::stoi(out.str()) == bruteCherry(3, 30, cost, val, cnt), "cherry 样例 07:30-08:00");
    }

    // 跨小时的分钟借位：08:50 09:20 也是 30 分钟
    {
        std::istringstream in("08:50 09:20\n1\n7 9 4\n");
        std::ostringstream out;
        Code03_CherryBlossomViewing::run(in, out);
        check(std::stoi(out.str()) == 36, "cherry 分钟借位 08:50-09:20 -> 30 分钟");
    }

    // 容量打满 MAXW-1 = 1000 分钟：只有花费 1 的无限货物，答案 = t * 价值
    {
        std::istringstream in("00:00 16:40\n1\n1 3 0\n");
        std::ostringstream out;
        Code03_CherryBlossomViewing::run(in, out);
        check(std::stoi(out.str()) == 1000 * 3, "cherry 容量 1000 边界");
    }
}

// ============================================================
// Code05 ：能成功找零的钱数种类（POJ 1742 / 洛谷 P10973）
// ------------------------------------------------------------
// 独立参考解：「剩余张数」递推，O(n*m)
//   f[j] >= 0 表示 j 可达，值表示当前面值还能用几张；< 0 表示不可达
// 它和原题解（同余分组 + 窗口计数）思路完全不同，用来交叉验证。
// ============================================================
static int refCoins(int n, int m, const std::vector<int>& val, const std::vector<int>& cnt) {
    std::vector<int> f(m + 1, -1);
    f[0] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            if (f[j] >= 0) {
                f[j] = cnt[i];
            } else if (j < val[i] || f[j - val[i]] <= 0) {
                f[j] = -1;
            } else {
                f[j] = f[j - val[i]] - 1;
            }
        }
    }
    int ans = 0;
    for (int j = 1; j <= m; j++) {
        if (f[j] >= 0) ans++;
    }
    return ans;
}

static void testCoins() {
    using C = Code05_MixedKnapsack;

    // (1) 小数据：按张展开的 01 背包暴力 + 参考解，三方对拍
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 5);
        int m = rnd(0, 40);
        std::vector<int> val(n + 1), cnt(n + 1);
        std::ostringstream os;
        os << n << ' ' << m << '\n';
        for (int i = 1; i <= n; i++) {
            val[i] = rnd(1, 10);
            os << val[i] << (i == n ? '\n' : ' ');
        }
        for (int i = 1; i <= n; i++) {
            cnt[i] = rnd(0, 4);
            os << cnt[i] << (i == n ? '\n' : ' ');
        }
        os << "0 0\n";

        // 暴力：把每张货币摊开做 01 背包
        std::vector<char> can(m + 1, 0);
        can[0] = 1;
        for (int i = 1; i <= n; i++) {
            for (int k = 0; k < cnt[i]; k++) {
                for (int j = m; j >= val[i]; j--) {
                    if (can[j - val[i]]) can[j] = 1;
                }
            }
        }
        int brute = 0;
        for (int j = 1; j <= m; j++) brute += can[j] ? 1 : 0;

        std::istringstream in(os.str());
        std::ostringstream out;
        C::run(in, out);
        int got = std::stoi(out.str());
        std::ostringstream tag;
        tag << "coins tc=" << tc << " n=" << n << " m=" << m;
        check(got == brute, tag.str() + " 暴力");
        check(got == refCoins(n, m, val, cnt), tag.str() + " 参考解");
    }

    // (2) 最大值 m = 100000, n = 100：和参考解对拍
    for (int tc = 0; tc < 3; tc++) {
        int n = 100, m = 100000;
        std::vector<int> val(n + 1), cnt(n + 1);
        std::ostringstream os;
        os << n << ' ' << m << '\n';
        for (int i = 1; i <= n; i++) {
            val[i] = rnd(1, 1000);
            os << val[i] << (i == n ? '\n' : ' ');
        }
        for (int i = 1; i <= n; i++) {
            cnt[i] = rnd(1, 1000);
            os << cnt[i] << (i == n ? '\n' : ' ');
        }
        os << "0 0\n";

        std::istringstream in(os.str());
        std::ostringstream out;
        C::run(in, out);
        int got = std::stoi(out.str());
        int want = refCoins(n, m, val, cnt);
        std::ostringstream tag;
        tag << "coins-max n=100 m=100000 #" << tc;
        check(got == want, tag.str());
        check(got >= 0 && got <= m, tag.str() + " 答案落在 [0, m]");
    }

    // (3) 多组数据 + 0 0 结束符：原 Java 也是一直读到 EOF
    {
        std::istringstream in(
            "1 10\n3\n5\n"
            "1 10\n3\n1\n"
            "2 20\n5 7\n0 0\n"
            "0 0\n");
        std::ostringstream out;
        C::run(in, out);
        std::istringstream res(out.str());
        int a = 0, b = 0, c2 = 0;
        res >> a >> b >> c2;
        check(a == 3, "coins 多组 #1 : 5 张 3 元 -> 3/6/9 三种");
        check(b == 1, "coins 多组 #2 : 1 张 3 元 -> 只有 3");
    }

    // (4) 单种面值把 m 打满，cnt 巨大：答案 = m / val
    {
        int n = 1, m = 100000, val = 7;
        std::ostringstream os;
        os << n << ' ' << m << '\n' << val << '\n' << 100000 << '\n' << "0 0\n";
        std::istringstream in(os.str());
        std::ostringstream out;
        C::run(in, out);
        check(std::stoi(out.str()) == m / val, "coins 单种面值 100000 张");
    }
}

// ============================================================
// main
// ============================================================
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    testBoundedSmall();
    std::cout << "testBoundedSmall done\n";
    testBoundedMedium();
    std::cout << "testBoundedMedium done\n";
    testBoundedMax();
    std::cout << "testBoundedMax done\n";
    testCherry();
    std::cout << "testCherry done\n";
    testCoins();
    std::cout << "testCoins done\n";

    if (fails == 0) {
        std::cout << "all pass  (checks = " << checks << ")\n";
    } else {
        std::cout << fails << " FAILED / " << checks << " checks\n";
    }
    return fails == 0 ? 0 : 1;
}