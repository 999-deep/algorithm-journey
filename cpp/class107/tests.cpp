// ============================================================
// 第 107 集【扩展】大厂面试中经常漫聊的有趣算法问题  ·  对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
// ============================================================
#define NO_MAIN
#include "Code01_ReservoirSampling.cpp"
#include "Code07_PrisonersEscapeGame.cpp"

static mt19937_64 rng(20261211ULL);

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        cout << "FAIL line " << __LINE__ << " : " << msg << '\n'; \
        failures++; \
    } \
} while (0)

// [0, bound) 均匀随机
static int rnd(int bound) {
    return (int) (rng() % (unsigned) bound);
}

// ------------------------------------------------------------
// 1. 蓄水池采样：结构性不变量
//    n <= size：前 n 个位置依次是 1..n，后面保持 0
//    n >  size：袋子始终装满、球互不相同、每个球都来自 [1, n]
// ------------------------------------------------------------
static void testReservoirInvariants() {
    // 1.1 球数不超过袋子容量
    for (int n = 1; n <= 12; n++) {
        for (int rep = 0; rep < 30; rep++) {
            Code01_ReservoirSampling::Pool pool(n);
            for (int i = 1; i <= n; i++) {
                pool.enter(i);
            }
            vector<int>& bag = pool.getBag();
            CHECK((int) bag.size() == n, "bag 容量应等于构造时给的 size");
            for (int i = 0; i < n; i++) {
                CHECK(bag[i] == i + 1, "n <= size 时应原样放入 bag[i-1] = i");
            }
        }
    }

    // 1.2 球数超过袋子容量
    for (int rep = 0; rep < 2000; rep++) {
        int n = 1 + rnd(200);
        int m = 1 + rnd(min(n, 20));
        Code01_ReservoirSampling::Pool pool(m);
        for (int i = 1; i <= n; i++) {
            pool.enter(i);
        }
        vector<int>& bag = pool.getBag();
        CHECK((int) bag.size() == m, "bag 容量固定为 m");
        vector<char> seen(n + 1, 0);
        for (int x : bag) {
            CHECK(x >= 1 && x <= n, "袋中球号必须落在 [1, n]");
            if (x >= 1 && x <= n) {
                CHECK(!seen[x], "同一个球不能同时出现两次");
                seen[x] = 1;
            }
        }
        if (n >= m) {
            int cnt = 0;
            for (int x : bag) {
                cnt += (x != 0);
            }
            CHECK(cnt == m, "n >= m 时袋子必须时刻装满");
        }
    }
}

// ------------------------------------------------------------
// 2. 蓄水池采样：统计正确性（每个球入选概率都 = m / n）
//    n = 41, m = 10, 实验 20 万次，理论值 10/41 ≈ 0.2439
//    σ = sqrt(p(1-p)/T) ≈ 0.00096，容差取 0.01（约 10σ）
// ------------------------------------------------------------
static void testReservoirUniform() {
    const int n = 41, m = 10, T = 200000;
    vector<long long> cnt(n + 1, 0);
    for (int t = 0; t < T; t++) {
        Code01_ReservoirSampling::Pool pool(m);
        for (int i = 1; i <= n; i++) {
            pool.enter(i);
        }
        for (int x : pool.getBag()) {
            cnt[x]++;
        }
    }
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += cnt[i];
    }
    // 不变量：每轮恰好 m 个球入袋
    CHECK(sum == (long long) T * m, "所有球被选中次数之和必须 = T * m");

    double p = (double) m / n;
    for (int i = 1; i <= n; i++) {
        double got = (double) cnt[i] / T;
        CHECK(fabs(got - p) < 0.01, "每个球入选概率都应接近 m/n = 0.2439");
    }
    // 不能出现「前 m 个球概率恒为 1」这种错误实现
    CHECK((double) cnt[1] / T < 0.30, "1 号球已经可能被挤掉，概率不可能接近 1");
}

// ------------------------------------------------------------
// 3. 囚徒问题：最大环长对拍（独立实现：染色数环）
// ------------------------------------------------------------
static int bruteMaxCircle(const vector<int>& arr) {
    int n = (int) arr.size();
    vector<char> vis(n, 0);
    int mx = 1;
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        int len = 0, cur = i;
        while (!vis[cur]) {
            vis[cur] = 1;
            cur = arr[cur];
            len++;
        }
        mx = max(mx, len);
    }
    return mx;
}

static void testMaxCircle() {
    for (int n = 1; n <= 60; n++) {
        for (int rep = 0; rep < 300; rep++) {
            vector<int> arr = Code07_PrisonersEscapeGame::generateRandomArray(n);
            int expect = bruteMaxCircle(arr);
            vector<int> copy = arr;
            int got = Code07_PrisonersEscapeGame::maxCircle(copy);
            CHECK(got == expect, "maxCircle 与暴力数环结果必须一致");
        }
    }

    // 3.1 定值构造
    {
        int n = 10;
        vector<int> id(n);
        for (int i = 0; i < n; i++) id[i] = i;
        vector<int> c1 = id;
        CHECK(Code07_PrisonersEscapeGame::maxCircle(c1) == 1, "恒等置换最大环长为 1");

        vector<int> one(n);
        for (int i = 0; i < n; i++) one[i] = (i + 1) % n;
        vector<int> c2 = one;
        CHECK(Code07_PrisonersEscapeGame::maxCircle(c2) == n, "单环置换最大环长为 n");

        // n = 1 的情形已在上面 n = 1..60 的对拍循环里覆盖（{0} → 1）
        // 两环：0<->1, 2->3->4->2
        vector<int> two = { 1, 0, 3, 4, 2 };
        vector<int> c4 = two;
        CHECK(Code07_PrisonersEscapeGame::maxCircle(c4) == 3, "两环取较长者");
    }

    // 3.2 maxCircle 是原地分解置换（会破坏入参），第二次调用必然全变不动点
    {
        int n = 20;
        vector<int> arr = Code07_PrisonersEscapeGame::generateRandomArray(n);
        Code07_PrisonersEscapeGame::maxCircle(arr);
        CHECK(Code07_PrisonersEscapeGame::maxCircle(arr) == 1, "maxCircle 会原地打散置换");
    }
}

// ------------------------------------------------------------
// 4. 随机置换生成器：必须真的产生 0..len-1 的一个排列
// ------------------------------------------------------------
static void testGenerateRandomArray() {
    for (int len = 1; len <= 200; len++) {
        for (int rep = 0; rep < 100; rep++) {
            vector<int> arr = Code07_PrisonersEscapeGame::generateRandomArray(len);
            CHECK((int) arr.size() == len, "长度必须为 len");
            vector<int> sorted = arr;
            sort(sorted.begin(), sorted.end());
            bool ok = true;
            for (int i = 0; i < len; i++) {
                if (sorted[i] != i) ok = false;
            }
            CHECK(ok, "生成结果必须是 0..len-1 的排列");
        }
    }
}

// ------------------------------------------------------------
// 5. 模拟版 escape1 与公式版 escape2 交叉验证
// ------------------------------------------------------------
static void testEscape1vs2() {
    // 原课最大规模：100 人，每人 50 次，模拟 10 万轮
    {
        double sim = Code07_PrisonersEscapeGame::escape1(100, 50, 100000);
        double fml = Code07_PrisonersEscapeGame::escape2(100, 50);
        CHECK(fabs(sim - fml) < 0.01, "100 人 / 50 次：模拟值应与公式值 0.31183 接近");
        CHECK(fabs(fml - 0.3118278) < 1e-5, "公式值应约为 0.3118278");
    }
    // 小规模：2 人 1 次 → 0.5；4 人 2 次 → 1 - (1/3 + 1/4) = 5/12
    {
        double sim = Code07_PrisonersEscapeGame::escape1(2, 1, 200000);
        CHECK(fabs(sim - 0.5) < 0.01, "2 人 / 1 次 应为 0.5");
        CHECK(fabs(Code07_PrisonersEscapeGame::escape2(2, 1) - 0.5) < 1e-12, "公式 2 人 / 1 次 = 0.5");
    }
    {
        double sim = Code07_PrisonersEscapeGame::escape1(4, 2, 200000);
        double fml = Code07_PrisonersEscapeGame::escape2(4, 2);
        CHECK(fabs(fml - 5.0 / 12.0) < 1e-12, "公式 4 人 / 2 次 = 5/12");
        CHECK(fabs(sim - fml) < 0.01, "4 人 / 2 次 模拟值应与 5/12 接近");
    }
    // 1 人 1 次：必活
    {
        CHECK(Code07_PrisonersEscapeGame::escape2(1, 1) == 1.0, "1 人时必活");
        CHECK(Code07_PrisonersEscapeGame::escape1(1, 1, 1000) == 1.0, "1 人时模拟也必活");
    }
    // tryTimes >= people：必活（环长最多 people）
    {
        CHECK(Code07_PrisonersEscapeGame::escape2(5, 5) == 1.0, "尝试次数 >= 人数必活");
        CHECK(Code07_PrisonersEscapeGame::escape1(5, 5, 2000) == 1.0, "尝试次数 >= 人数必活（模拟）");
    }
}

// ------------------------------------------------------------
// 6. 公式版边界 / 单调性
//    大边界：people = 1e6, tryTimes = 5e5
//    死亡概率 = Σ_{r=500001}^{1000000} 1/r ≈ ln 2 = 0.6931465
//    → 存活概率 ≈ 0.3068535
// ------------------------------------------------------------
static void testEscape2Boundary() {
    double big = Code07_PrisonersEscapeGame::escape2(1000000, 500000);
    CHECK(big > 0.3068 && big < 0.3069, "百万人规模存活概率应约为 0.3068535");

    // 与直接前缀和定义对比（独立写法）
    {
        int people = 100, tryTimes = 50;
        double die = 0;
        for (int r = 51; r <= people; r++) {
            die += 1.0 / r;
        }
        CHECK(fabs(Code07_PrisonersEscapeGame::escape2(people, tryTimes) - (1.0 - die)) < 1e-12,
              "escape2 必须等于 1 - Σ 1/r");
    }

    // 尝试次数越多，存活概率越大（严格单调）
    double prev = -1.0;
    for (int t = 50; t <= 100; t++) {
        double cur = Code07_PrisonersEscapeGame::escape2(100, t);
        CHECK(cur >= prev, "存活概率随尝试次数单调不减");
        prev = cur;
    }
    CHECK(fabs(Code07_PrisonersEscapeGame::escape2(100, 100) - 1.0) < 1e-12, "t = 100 时必活");
}

int main() {
    testReservoirInvariants();
    testReservoirUniform();
    testMaxCircle();
    testGenerateRandomArray();
    testEscape1vs2();
    testEscape2Boundary();

    if (failures == 0) {
        cout << "all pass" << '\n';
        return 0;
    }
    cout << "failures = " << failures << '\n';
    return 1;
}