// ============================================================
// 第 002 集【入门】从社会实验到入门提醒  ·  tests.cpp
// 对拍 + 边界检查：
//   1. calculateGini 与两种独立实现（排序闭式、long double 暴力）对拍
//   2. 基尼系数的解析边界：全相等 = 0，一人独占 = (n-1)/n
//   3. 单轮规则检查：每人恰好给出 1 元、钱守恒、不会出现负数
//   4. 「本轮没钱的人不给，但仍可接收」——注入 0 元初始状态验证
//   5. 同种子镜像实现逐元素对拍（独立重写一遍模拟逻辑）
//   6. 最大数据边界：n = 100, t = 1000000
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Experiment.cpp"

static int failCount = 0;

static void expect(bool cond, const string& msg) {
    if (!cond) {
        cout << "[FAIL] " << msg << "\n";
        failCount++;
    }
}

// ---------- 独立实现 1：排序后的闭式公式 ----------
// G = 2 * Σ(i * x_(i)) / (n * Σx) - (n + 1) / n,  i 从 1 开始，x 升序
static double giniBySorted(vector<double> v) {
    sort(v.begin(), v.end());
    int n = (int)v.size();
    long double num = 0, sum = 0;
    for (int i = 0; i < n; i++) {
        num += (long double)(i + 1) * v[i];
        sum += v[i];
    }
    if (sum == 0) return 0;
    return (double)(2.0L * num / ((long double)n * sum) - (long double)(n + 1) / n);
}

// ---------- 独立实现 2：long double 暴力（与实现文件同公式、不同精度） ----------
static double giniByBrute(const vector<double>& v) {
    int n = (int)v.size();
    long double diff = 0, sum = 0;
    for (int i = 0; i < n; i++) {
        sum += v[i];
        for (int j = 0; j < n; j++) {
            diff += fabsl((long double)v[i] - v[j]);
        }
    }
    return (double)(diff / (2.0L * n * sum));
}

// ---------- 同种子镜像实现：独立重写一遍「社会实验」 ----------
// 与 Experiment::runExperiment 用同一个引擎、同一个种子、同样的取数顺序，
// 应当逐元素完全一致；任何规则理解偏差都会立刻暴露。
static vector<double> mirrorExperiment(vector<double> wealth, int t, unsigned long long seed) {
    int n = (int)wealth.size();
    mt19937_64 rng(seed);
    for (int round = 0; round < t; round++) {
        vector<char> can(0);
        can.assign(n, 0);
        for (int j = 0; j < n; j++) {
            can[j] = (wealth[j] > 0) ? 1 : 0;
        }
        for (int j = 0; j < n; j++) {
            if (!can[j]) continue;
            int other = j;
            while (true) {
                other = (int)(rng() % (unsigned long long)n);
                if (other != j) break;
            }
            wealth[j] -= 1;
            wealth[other] += 1;
        }
    }
    return wealth;
}

static bool allInt(const vector<double>& v) {
    for (double x : v) {
        if (x != floor(x)) return false;
    }
    return true;
}

static double total(const vector<double>& v) {
    double s = 0;
    for (double x : v) s += x;
    return s;
}

int main() {
    // ===== 1. calculateGini 解析边界 =====
    {
        vector<double> eq(100, 100.0);
        expect(fabs(Experiment::calculateGini(eq)) < 1e-15, "全相等时基尼系数应为 0");

        for (int n : {2, 3, 10, 100}) {
            vector<double> one(n, 0.0);
            one[n - 1] = 1000.0 * n;
            double g = Experiment::calculateGini(one);
            double want = (double)(n - 1) / n;
            expect(fabs(g - want) < 1e-12,
                   "一人独占 n=" + to_string(n) + " 时基尼系数应为 (n-1)/n=" + to_string(want) +
                       "，实际 " + to_string(g));
        }
    }

    // ===== 2. 三种实现随机对拍 =====
    {
        mt19937_64 rng(777);
        for (int iter = 0; iter < 3000; iter++) {
            int n = 2 + (int)(rng() % 49);           // 2 ~ 50 人
            vector<double> v(n);
            double sum = 0;
            for (int i = 0; i < n; i++) {
                v[i] = (double)(rng() % 1000);        // 0 ~ 999
                sum += v[i];
            }
            if (sum == 0) v[0] = 1;                   // 避免全 0 时 0/0
            double g1 = Experiment::calculateGini(v);
            double g2 = giniBySorted(v);
            double g3 = giniByBrute(v);
            double scale = max(1.0, fabs(g2));
            if (fabs(g1 - g2) > 1e-9 * scale || fabs(g1 - g3) > 1e-9 * scale) {
                expect(false, "基尼系数三种实现不一致 iter=" + to_string(iter) +
                                  " g1=" + to_string(g1) + " g2=" + to_string(g2) +
                                  " g3=" + to_string(g3));
                break;
            }
            expect(g1 >= -1e-12 && g1 <= 1 + 1e-12, "基尼系数必须落在 [0,1]");
        }
    }

    // ===== 3. 单轮规则：每人恰好给出 1 元，钱守恒，没有负数 =====
    {
        for (int n : {2, 3, 5, 10, 37}) {
            for (int seed = 1; seed <= 30; seed++) {
                Experiment::setSeed(seed);
                vector<double> after = Experiment::runExperiment(n, 1);
                double sum = total(after);
                if (fabs(sum - 100.0 * n) > 1e-9) {
                    expect(false, "单轮后总财富不守恒 n=" + to_string(n));
                }
                // 每人只给出 1 元，所以 delta[j] = 收到次数 - 1：
                // delta[j] + 1 就是「收到了几个人给的钱」，必须非负整数，且总和 = n
                double receivedTotal = 0;
                for (int j = 0; j < n; j++) {
                    double delta = after[j] - 100.0;
                    if (delta < -1 - 1e-9) {
                        expect(false, "单轮内某人失去超过 1 元");
                    }
                    if (delta != floor(delta)) {
                        expect(false, "单轮后财富应仍为整数");
                    }
                    receivedTotal += delta + 1.0;
                }
                if (fabs(receivedTotal - n) > 1e-9) {
                    expect(false, "单轮应恰好发生 n 次转移，收到次数总和 " +
                                      to_string((long long)receivedTotal) + " / " +
                                      to_string(n));
                }
            }
        }
    }

    // ===== 4. 没钱的人不给，但仍可接收 =====
    {
        for (int seed = 1; seed <= 200; seed++) {
            Experiment::setSeed(seed);
            vector<double> before = {1, 0, 0, 0};
            vector<double> after = Experiment::runExperimentFrom(before, 1);
            if (fabs(total(after) - 1.0) > 1e-12) {
                expect(false, "0 元注入场景总财富不守恒");
            }
            if (after[0] != 0) {
                expect(false, "只有 1 元的人给出 1 元后应为 0，实际 " + to_string(after[0]));
            }
            for (int j = 1; j < 4; j++) {
                if (after[j] < 0) expect(false, "0 元的人不应给出钱（出现负数）");
            }
            // 全 0 的初始状态：谁都不用给，状态不变
            vector<double> zeros(5, 0.0);
            Experiment::setSeed(seed);
            vector<double> still = Experiment::runExperimentFrom(zeros, 3);
            expect(total(still) == 0, "全 0 状态下财富应恒为 0");
        }
    }

    // ===== 5. 同种子镜像实现逐元素对拍 =====
    {
        mt19937_64 rng(12345);
        for (int iter = 0; iter < 300; iter++) {
            int n = 2 + (int)(rng() % 9);             // 2 ~ 10 人
            int t = (int)(rng() % 40);                // 0 ~ 39 轮
            unsigned long long seed = rng();
            Experiment::setSeed(seed);
            vector<double> got = Experiment::runExperiment(n, t);
            vector<double> want = mirrorExperiment(vector<double>(n, 100.0), t, seed);
            if (got != want) {
                expect(false, "镜像实现对拍不一致 iter=" + to_string(iter) +
                                  " n=" + to_string(n) + " t=" + to_string(t) +
                                  " seed=" + to_string(seed));
                break;
            }
            expect(fabs(total(got) - 100.0 * n) < 1e-9, "长时间模拟后总财富不守恒");
            expect(allInt(got), "财富必须始终是整数（double 精确表示）");
        }
    }

    // ===== 6. 较长时间的小规模不变量 =====
    {
        Experiment::setSeed(2024);
        vector<double> wealth = Experiment::runExperiment(7, 20000);
        expect(fabs(total(wealth) - 700.0) < 1e-9, "n=7, t=20000 总财富应为 700");
        for (double x : wealth) {
            expect(x >= 0 && x == floor(x), "财富应为非负整数");
        }
        double g = Experiment::calculateGini(wealth);
        expect(g >= 0 && g <= 1, "n=7 长期模拟基尼系数应在 [0,1]");
    }

    // ===== 7. 最大数据边界：n = 100, t = 1000000 =====
    {
        Experiment::setSeed(20221231ULL);
        auto t0 = chrono::steady_clock::now();
        vector<double> wealth = Experiment::runExperiment(100, 1000000);
        auto t1 = chrono::steady_clock::now();
        double ms = chrono::duration<double, milli>(t1 - t0).count();

        expect(fabs(total(wealth) - 10000.0) < 1e-9, "最大边界：总财富必须仍为 10000");
        double lo = 1e18, hi = -1e18, g = Experiment::calculateGini(wealth);
        for (double x : wealth) {
            expect(x >= 0 && x == floor(x), "最大边界：财富应为非负整数");
            lo = min(lo, x);
            hi = max(hi, x);
        }
        expect(g >= 0 && g <= 1, "最大边界：基尼系数应在 [0,1]");

        cout << "  最大边界 n=100 t=1000000 -> 最穷 " << (long long)lo
             << "，最富 " << (long long)hi
             << "，基尼系数 " << fixed << setprecision(6) << g
             << "，用时 " << setprecision(1) << ms << " ms\n";
        cout.unsetf(ios::fixed);
    }

    if (failCount == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed: " << failCount << "\n";
    return 1;
}