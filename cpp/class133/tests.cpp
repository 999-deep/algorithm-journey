// ============================================================
// 第 133 集 测试：高斯消元（加法方程组）
//   Code01 / Code02  小数据对拍（独立秩判定）+ 唯一解精确验证 + n=100 边界
//   Code03           随机球面反推球心 + 手算特例
//   Code04 / 04b     小数据完全枚举暴力（枚举重量向量）+ 两版交叉验证
//   编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include <bits/stdc++.h>
using namespace std;

#include "Code01_GaussAdd.cpp"
#include "Code02_GaussAdd.cpp"
#include "Code03_SphereCenter.cpp"
#include "Code04_FindMaxWeighing.cpp"
#include "Code04_FindMaxWeighing2.cpp"
#include "ShowDetails.cpp"

static mt19937 rng(20261211u);

static int rndInt(int lo, int hi) {
    return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

static double rndReal(double lo, double hi) {
    return lo + (hi - lo) * (double) (rng() % 1000001u) / 1000000.0;
}

static int fails = 0;
static long long checks = 0;

static void fail(const string& msg) {
    printf("[FAIL] %s\n", msg.c_str());
    if (++fails > 20) {
        printf("too many failures, abort\n");
        exit(1);
    }
}

// ------------------------------------------------------------
// 独立的秩计算：long double 列主元消元，返回秩（用于判定
// 矛盾 / 多解 / 唯一解，和被测的高斯消元是两套写法）
// ------------------------------------------------------------
static int rankOf(vector<vector<long double>> a, int rows, int cols) {
    long double mx = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) mx = max(mx, fabsl(a[i][j]));
    long double tol = 1e-9L * (1.0L + mx);
    int r = 0;
    for (int c = 0; c < cols && r < rows; c++) {
        int p = r;
        for (int i = r; i < rows; i++)
            if (fabsl(a[i][c]) > fabsl(a[p][c])) p = i;
        if (fabsl(a[p][c]) <= tol) continue;
        swap(a[p], a[r]);
        for (int i = 0; i < rows; i++) {
            if (i == r) continue;
            long double f = a[i][c] / a[r][c];
            for (int j = c; j < cols; j++) a[i][j] -= a[r][j] * f;
        }
        r++;
    }
    return r;
}

// 用秩判定「矛盾(-1) / 多解(0) / 唯一解(1)」，rows = n 个方程，cols = n 个变量
// A[b][j]，b 是最后一列
static int rankClassify(int n, const vector<vector<long double>>& A) {
    vector<vector<long double>> a(n, vector<long double>(n));
    vector<vector<long double>> ab(n, vector<long double>(n + 1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = A[i][j];
            ab[i][j] = A[i][j];
        }
        ab[i][n] = A[i][n];
    }
    int ra = rankOf(a, n, n);
    int rb = rankOf(ab, n, n + 1);
    if (ra < rb) return -1;   // 矛盾
    if (ra < n) return 0;     // 多解
    return 1;                 // 唯一解
}

// ------------------------------------------------------------
// Code01：跑一遍模板，返回 gauss 的返回值
// ------------------------------------------------------------
static int runCode01(int n, const vector<vector<double>>& A) {
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= n + 1; j++) Code01_GaussAdd::mat[i][j] = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n + 1; j++) Code01_GaussAdd::mat[i][j] = A[i][j];
    Code01_GaussAdd::n = n;
    return Code01_GaussAdd::gauss(n);
}

// ------------------------------------------------------------
// Code02：跑一遍模板，再按原 main 的规则分类
// （这段分类就是 Code02_GaussAdd.cpp 的 main 里的那 12 行）
// ------------------------------------------------------------
static int runCode02(int n, const vector<vector<double>>& A) {
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= n + 1; j++) Code02_GaussAdd::mat[i][j] = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n + 1; j++) Code02_GaussAdd::mat[i][j] = A[i][j];
    Code02_GaussAdd::n = n;
    Code02_GaussAdd::gauss(n);
    int sign = 1;
    for (int i = 1; i <= n; i++) {
        if (fabs(Code02_GaussAdd::mat[i][i]) < Code02_GaussAdd::sml
            && fabs(Code02_GaussAdd::mat[i][n + 1]) >= Code02_GaussAdd::sml) {
            return -1;
        }
        if (fabs(Code02_GaussAdd::mat[i][i]) < Code02_GaussAdd::sml) sign = 0;
    }
    return sign;
}

// ============================================================
// 1. Code01：唯一解 / 无唯一解 / n=100 边界
// ============================================================
static void testCode01() {
    // 1.1 随机唯一解：整数解 + 严格对角占优（保证满秩），检查解的值
    for (int it = 0; it < 2000; it++) {
        int n = rndInt(1, 6);
        vector<vector<double>> A(n + 2, vector<double>(n + 2, 0));
        vector<long long> x(n + 1, 0);
        for (int i = 1; i <= n; i++) x[i] = rndInt(-5, 5);
        for (int i = 1; i <= n; i++) {
            long long sum = 0;
            for (int j = 1; j <= n; j++) {
                A[i][j] = (i == j) ? rndInt(10, 15) : rndInt(-2, 2);
                sum += (long long) A[i][j] * x[j];
            }
            A[i][n + 1] = (double) sum;
        }
        int sign = runCode01(n, A);
        if (sign != 1) {
            fail("Code01: 对角占优矩阵居然不是唯一解, n=" + to_string(n));
            continue;
        }
        for (int i = 1; i <= n; i++) {
            double got = Code01_GaussAdd::mat[i][n + 1];
            if (fabs(got - (double) x[i]) > 1e-6 * (1.0 + fabs((double) x[i]))) {
                fail("Code01: 解错误, n=" + to_string(n) + " 期望 " + to_string(x[i])
                     + " 实得 " + to_string(got));
                break;
            }
        }
        checks++;
    }

    // 1.2 无唯一解的构造：重复行同系数不同右端（矛盾）、重复行同右端（多解）、全零行
    for (int it = 0; it < 500; it++) {
        int n = rndInt(2, 5);
        vector<vector<double>> A(n + 2, vector<double>(n + 2, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n + 1; j++) A[i][j] = rndInt(-3, 3);
        // 第 n 行复制第 1 行，右端故意不同 -> 矛盾
        for (int j = 1; j <= n; j++) A[n][j] = A[1][j];
        A[n][n + 1] = A[1][n + 1] + 1;
        if (runCode01(n, A) != 0) fail("Code01: 矛盾方程组应返回 0（No Solution）");
        // 改成相同右端 -> 多解
        A[n][n + 1] = A[1][n + 1];
        if (runCode01(n, A) != 0) fail("Code01: 多解方程组应返回 0（No Solution）");
        checks += 2;
    }

    // 1.3 n = 100 边界
    {
        int n = 100;
        vector<vector<double>> A(n + 2, vector<double>(n + 2, 0));
        vector<long long> x(n + 1, 0);
        for (int i = 1; i <= n; i++) x[i] = rndInt(-10, 10);
        for (int i = 1; i <= n; i++) {
            long long sum = 0;
            for (int j = 1; j <= n; j++) {
                A[i][j] = (i == j) ? 20 : rndInt(-1, 1);
                sum += (long long) A[i][j] * x[j];
            }
            A[i][n + 1] = (double) sum;
        }
        auto t0 = chrono::steady_clock::now();
        int sign = runCode01(n, A);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (sign != 1) fail("Code01: n=100 对角占优应为唯一解");
        double worst = 0;
        for (int i = 1; i <= n; i++)
            worst = max(worst, fabs(Code01_GaussAdd::mat[i][n + 1] - (double) x[i]));
        if (worst > 1e-5) fail("Code01: n=100 解误差过大 " + to_string(worst));
        printf("  Code01  n=100 用时 %.2f ms，最大误差 %.3e\n", ms, worst);
        checks++;
    }
}

// ============================================================
// 2. Code02：矛盾(-1) / 多解(0) / 唯一解(1)，与独立秩判定对拍
// ============================================================
static void testCode02() {
    // 2.1 随机小整数方程组，三种情况都会大量出现（随机矩阵经常奇异）
    for (int it = 0; it < 20000; it++) {
        int n = rndInt(1, 5);
        vector<vector<double>> A(n + 2, vector<double>(n + 2, 0));
        vector<vector<long double>> L(n, vector<long double>(n + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n + 1; j++) {
                int v = rndInt(-2, 2);
                A[i][j] = v;
                L[i - 1][j - 1] = v;
            }
        }
        int expect = rankClassify(n, L);
        int got = runCode02(n, A);
        if (expect != got) {
            fail("Code02: 分类不一致 n=" + to_string(n) + " 秩判定=" + to_string(expect)
                 + " 高斯=" + to_string(got));
            for (int i = 1; i <= n; i++) {
                string row;
                for (int j = 1; j <= n + 1; j++) row += to_string((int) A[i][j]) + " ";
                printf("    %s\n", row.c_str());
            }
            if (fails > 3) return;
            continue;
        }
        checks++;
    }

    // 2.2 唯一解时检查解的值
    for (int it = 0; it < 2000; it++) {
        int n = rndInt(1, 6);
        vector<vector<double>> A(n + 2, vector<double>(n + 2, 0));
        vector<long long> x(n + 1, 0);
        for (int i = 1; i <= n; i++) x[i] = rndInt(-6, 6);
        for (int i = 1; i <= n; i++) {
            long long sum = 0;
            for (int j = 1; j <= n; j++) {
                A[i][j] = (i == j) ? rndInt(10, 15) : rndInt(-2, 2);
                sum += (long long) A[i][j] * x[j];
            }
            A[i][n + 1] = (double) sum;
        }
        if (runCode02(n, A) != 1) {
            fail("Code02: 对角占优应为唯一解, n=" + to_string(n));
            continue;
        }
        for (int i = 1; i <= n; i++) {
            double got = Code02_GaussAdd::mat[i][n + 1];
            if (fabs(got - (double) x[i]) > 1e-6 * (1.0 + fabs((double) x[i]))) {
                fail("Code02: 解错误 n=" + to_string(n));
                break;
            }
        }
        checks++;
    }

    // 2.3 人工用例
    {
        // x1+x2 = 3 ; 2x1+2x2 = 6  -> 多解 0
        vector<vector<double>> A(4, vector<double>(4, 0));
        A[1][1] = 1; A[1][2] = 1; A[1][3] = 3;
        A[2][1] = 2; A[2][2] = 2; A[2][3] = 6;
        if (runCode02(2, A) != 0) fail("Code02: 人工多解用例失败");
        // x1+x2 = 3 ; 2x1+2x2 = 7  -> 矛盾 -1
        A[2][3] = 7;
        if (runCode02(2, A) != -1) fail("Code02: 人工矛盾用例失败");
        // 0*x1 + 2*x2 = 3 ; 0*x1+0*x2 = 0 -> 多解（x1 自由，x2 = 1.5）
        A[1][1] = 0; A[1][2] = 2; A[1][3] = 3;
        A[2][1] = 0; A[2][2] = 0; A[2][3] = 0;
        if (runCode02(2, A) != 0) fail("Code02: 自由元 + 可定主元用例失败");
        // 0*x1+0*x2 = 1 -> 矛盾
        A[1][1] = 0; A[1][2] = 0; A[1][3] = 1;
        if (runCode02(2, A) != -1) fail("Code02: 全零系数非零右端应为矛盾");
        checks += 4;
    }
}

// ============================================================
// 3. Code03：随机 n 维球面反推球心
// ============================================================
// 按 Code03_GaussAdd（Code03_SphereCenter）main 里的方式建矩阵并求解，
// 返回解向量
static vector<double> runCode03(int n, const vector<vector<double>>& pt) {
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= n + 1; j++) Code03_SphereCenter::mat[i][j] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            Code03_SphereCenter::mat[i][j] = 2 * (pt[i][j] - pt[i + 1][j]);
            Code03_SphereCenter::mat[i][n + 1] += pt[i][j] * pt[i][j] - pt[i + 1][j] * pt[i + 1][j];
        }
    }
    Code03_SphereCenter::n = n;
    Code03_SphereCenter::gauss(n);
    vector<double> res(n + 1, 0);
    for (int i = 1; i <= n; i++) res[i] = Code03_SphereCenter::mat[i][n + 1];
    return res;
}

static void testCode03() {
    // 3.1 手算特例：3 维，球心 (1,2,3)，半径 5，取 4 个球面点
    {
        int n = 3;
        vector<vector<double>> pt(n + 2, vector<double>(n + 1, 0));
        pt[1] = {0, 6, 2, 3};
        pt[2] = {0, 1, 7, 3};
        pt[3] = {0, 1, 2, 8};
        pt[4] = {0, 1, 2, -2};
        vector<double> c = runCode03(n, pt);
        for (int j = 1; j <= n; j++) {
            if (fabs(c[j] - j) > 1e-6) fail("Code03: 手算特例球心错误");
        }
        checks++;
    }
    // 3.2 随机高维：随机球心 + 随机方向单位化取 n+1 个球面点
    for (int it = 0; it < 400; it++) {
        int n = rndInt(1, 10);
        vector<double> ctr(n + 1, 0);
        for (int j = 1; j <= n; j++) ctr[j] = rndReal(-50, 50);
        double radius = rndReal(1, 50);
        vector<vector<double>> pt(n + 2, vector<double>(n + 1, 0));
        if (n == 1) {
            // 1 维「球面」只有两个点，必须取对称的一对，否则两点重合、方程退化
            pt[1][1] = ctr[1] + radius;
            pt[2][1] = ctr[1] - radius;
        } else {
            // 随机 n+1 个方向，等距放到球面上
            for (int i = 1; i <= n + 1; i++) {
                double norm = 0;
                vector<double> dir(n + 1, 0);
                for (int j = 1; j <= n; j++) {
                    dir[j] = rndReal(-1, 1);
                    norm += dir[j] * dir[j];
                }
                norm = sqrt(norm);
                if (norm < 1e-9) norm = 1;
                for (int j = 1; j <= n; j++) pt[i][j] = ctr[j] + radius * dir[j] / norm;
            }
        }
        vector<double> got = runCode03(n, pt);
        double worst = 0;
        for (int j = 1; j <= n; j++) worst = max(worst, fabs(got[j] - ctr[j]));
        // 输出三位小数，内部误差应远小于 1e-3
        if (worst > 1e-4 * (1.0 + radius)) {
            fail("Code03: 球心误差过大 n=" + to_string(n) + " err=" + to_string(worst));
            continue;
        }
        checks++;
    }
}

// ============================================================
// 4. Code04 / Code04b：小数据完全枚举暴力 + 两版交叉
// ============================================================
// 一次称重的数据：coef[i][1..n] 为 0/1，rhs[i] 为总重量
struct WeighingCase {
    int n;
    vector<vector<int>> coef;   // (n+2) x (n+2)
    vector<int> rhs;            // (n+2)
};

// 跑 Code04_FindMaxWeighing（double 版），返回 {times, ans}
static pair<int, int> runCode04(const WeighingCase& c) {
    int n = c.n;
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= n + 1; j++) Code04_FindMaxWeighing::data[i][j] = 0;
    for (int i = 1; i <= n + 1; i++) {
        for (int j = 1; j <= n; j++) Code04_FindMaxWeighing::data[i][j] = c.coef[i][j];
        Code04_FindMaxWeighing::data[i][n + 1] = c.rhs[i];
    }
    Code04_FindMaxWeighing::n = n;
    int ans = 0, times = 0;
    for (int k = 1; k <= n + 1; k++) {
        Code04_FindMaxWeighing::swapData(k, n + 1);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n + 1; j++)
                Code04_FindMaxWeighing::mat[i][j] = Code04_FindMaxWeighing::data[i][j];
        Code04_FindMaxWeighing::swapData(k, n + 1);
        int cur = Code04_FindMaxWeighing::check();
        if (cur != 0) {
            times++;
            ans = cur;
        }
    }
    return {times, ans};
}

// 跑 Code04_FindMaxWeighing2（整数版），返回 {times, ans}
static pair<int, int> runCode04b(const WeighingCase& c) {
    int n = c.n;
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= n + 1; j++) {
            Code04_FindMaxWeighing2::data[i][j] = 0;
            Code04_FindMaxWeighing2::mat[i][j] = 0;
        }
    for (int i = 1; i <= n + 1; i++) {
        for (int j = 1; j <= n; j++) Code04_FindMaxWeighing2::data[i][j] = c.coef[i][j];
        Code04_FindMaxWeighing2::data[i][n + 1] = c.rhs[i];
    }
    Code04_FindMaxWeighing2::n = n;
    int ans = 0, times = 0;
    for (int k = 1; k <= n + 1; k++) {
        Code04_FindMaxWeighing2::swapData(k, n + 1);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n + 1; j++)
                Code04_FindMaxWeighing2::mat[i][j] = Code04_FindMaxWeighing2::data[i][j];
        Code04_FindMaxWeighing2::swapData(k, n + 1);
        int cur = Code04_FindMaxWeighing2::check();
        if (cur != 0) {
            times++;
            ans = cur;
        }
    }
    return {times, ans};
}

// 完全枚举：重量向量每一维取 1..W，统计「恰好违反 1 条称重且最重物品唯一」的方案
static vector<vector<int>> bruteForce(const WeighingCase& c, int W) {
    int n = c.n;
    vector<vector<int>> sols;
    vector<int> v(n + 1, 1);
    while (true) {
        int bad = 0;
        for (int i = 1; i <= n + 1 && bad <= 1; i++) {
            int s = 0;
            for (int j = 1; j <= n; j++) s += c.coef[i][j] * v[j];
            if (s != c.rhs[i]) bad++;
        }
        if (bad == 1) {
            int mx = 0, cnt = 0;
            for (int j = 1; j <= n; j++) {
                if (v[j] > mx) { mx = v[j]; cnt = 1; }
                else if (v[j] == mx) cnt++;
            }
            if (cnt == 1) sols.push_back(v);
        }
        int p = 1;
        while (p <= n && v[p] == W) { v[p] = 1; p++; }
        if (p > n) break;
        v[p]++;
    }
    return sols;
}

// ------------------------------------------------------------
// 精确分数版求解：与被测的高斯消元共用「删一行解 n 元方程组」的思路，
// 但算术换成精确有理数（__int128 中间量 + gcd 约分），不依赖任何浮点阈值
// ------------------------------------------------------------
struct Frac {
    long long num, den;   // den > 0
    Frac(long long n = 0, long long d = 1) {
        if (d < 0) { n = -n; d = -d; }
        long long a = llabs(n), b = d;
        while (b) { long long t = a % b; a = b; b = t; }
        long long g = a ? a : 1;
        num = n / g;
        den = d / g;
    }
};

static Frac operator-(const Frac& a, const Frac& b) {
    return Frac((long long) ((__int128) a.num * b.den - (__int128) b.num * a.den),
                (long long) ((__int128) a.den * b.den));
}
static Frac operator*(const Frac& a, const Frac& b) {
    return Frac((long long) ((__int128) a.num * b.num), (long long) ((__int128) a.den * b.den));
}
static Frac operator/(const Frac& a, const Frac& b) {
    return Frac((long long) ((__int128) a.num * b.den), (long long) ((__int128) a.den * b.num));
}
static bool isZero(const Frac& a) { return a.num == 0; }

// 精确解 n 元方程组，返回是否唯一解；解放在 x[1..n]
static bool exactSolve(int n, const vector<vector<long long>>& a0,
                       const vector<long long>& b0, vector<Frac>& x) {
    vector<vector<Frac>> a(n, vector<Frac>(n + 1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) a[i][j] = Frac(a0[i][j]);
        a[i][n] = Frac(b0[i]);
    }
    for (int i = 0; i < n; i++) {
        int p = i;
        while (p < n && isZero(a[p][i])) p++;
        if (p == n) return false;         // 奇异，无唯一解
        swap(a[p], a[i]);
        Frac piv = a[i][i];
        for (int j = i; j <= n; j++) a[i][j] = a[i][j] / piv;
        for (int k = 0; k < n; k++) {
            if (k == i || isZero(a[k][i])) continue;
            Frac f = a[k][i];
            for (int j = i; j <= n; j++) a[k][j] = a[k][j] - a[i][j] * f;
        }
    }
    x.assign(n + 1, Frac(0));
    for (int i = 0; i < n; i++) x[i + 1] = a[i][n];
    return true;
}

// 精确版：删掉第 k 条称重 -> 解 n 元方程组 -> 判合法，返回最重物品编号（0 表示不合法）
// 第二个返回值表示「这个解是否碰巧还满足被删掉的那条称重」（即数据其实一条都没错）
static pair<int, bool> exactCheckEx(const WeighingCase& c, int k, long long* maxComp = nullptr) {
    int n = c.n;
    if (maxComp) *maxComp = 0;
    vector<vector<long long>> a(n, vector<long long>(n, 0));
    vector<long long> b(n, 0);
    int r = 0;
    for (int i = 1; i <= n + 1; i++) {
        if (i == k) continue;
        for (int j = 1; j <= n; j++) a[r][j - 1] = c.coef[i][j];
        b[r] = c.rhs[i];
        r++;
    }
    vector<Frac> x;
    if (!exactSolve(n, a, b, x)) return {0, false};
    int mx = 0, cnt = 0, ans = 0;
    long long mxv = 0;
    for (int j = 1; j <= n; j++) {
        if (x[j].den != 1) return {0, false};   // 必须是整数
        long long v = x[j].num;
        if (v <= 0) return {0, false};          // 必须是正整数
        if (v > mxv) mxv = v;
        if (v > mx) { mx = (int) v; cnt = 1; ans = j; }
        else if (v == mx) cnt++;
    }
    if (cnt != 1) return {0, false};            // 最重物品必须唯一
    if (maxComp) *maxComp = mxv;
    long long s = 0;
    for (int j = 1; j <= n; j++) s += c.coef[k][j] * (long long) x[j].num;
    return {ans, s == c.rhs[k]};
}

// 精确版整体：返回 {times, ans}；hasConsistent 报告是否存在「删掉的行其实也成立」的方案，
// maxComp 报告唯一合法方案里最大的重量（没有合法方案时为 0）
static pair<int, int> runExact(const WeighingCase& c, bool* hasConsistent = nullptr,
                              long long* maxComp = nullptr) {
    int ans = 0, times = 0;
    if (hasConsistent) *hasConsistent = false;
    if (maxComp) *maxComp = 0;
    for (int k = 1; k <= c.n + 1; k++) {
        long long mc = 0;
        pair<int, bool> cur = exactCheckEx(c, k, &mc);
        if (cur.first != 0) {
            times++;
            ans = cur.first;
            if (maxComp && mc > *maxComp) *maxComp = mc;   // 所有合法方案里最大的重量
            if (cur.second && hasConsistent) *hasConsistent = true;
        }
    }
    return {times, ans};
}

// 生成一个「n 个物品、n+1 条称重、恰好错 1 条」的用例；
// corrupt = -1 表示不制造错误；coefMax 是系数上限（1 表示和真题一样的 0/1 数据）
static WeighingCase makeCase(int n, int maxW, int corrupt, int coefMax = 1) {
    WeighingCase c;
    c.n = n;
    c.coef.assign(n + 2, vector<int>(n + 2, 0));
    c.rhs.assign(n + 2, 0);
    vector<int> w(n + 1, 0);
    int mxIdx = rndInt(1, n);
    for (int j = 1; j <= n; j++) w[j] = rndInt(1, maxW);
    w[mxIdx] = maxW + 1 + rndInt(0, 2);   // 保证最重物品唯一
    for (int i = 1; i <= n + 1; i++) {
        int m;
        do {
            // coefMax = 1 时是真题数据（每条称重里每个物品最多出现一次）；
            // 允许更大的系数只是为了让「只错一条」的合法方案更不容易撞车，
            // 便于暴力枚举对拍（系数越大，整数版内部的中间量增长越快，所以只在小 n 用）
            for (int j = 1; j <= n; j++)
                c.coef[i][j] = (rndInt(0, 99) < 45) ? rndInt(1, coefMax) : 0;
            m = 0;
            for (int j = 1; j <= n; j++) m += c.coef[i][j];
        } while (m == 0);
        int s = 0;
        for (int j = 1; j <= n; j++) s += c.coef[i][j] * w[j];
        c.rhs[i] = s;
    }
    if (corrupt >= 1 && corrupt <= n + 1) {
        int delta;
        do { delta = rndInt(-3, 3); } while (delta == 0);
        if (c.rhs[corrupt] + delta < 1) delta = -delta;
        c.rhs[corrupt] += delta;
    }
    return c;
}

// 良态检查：删掉任意一条称重后剩下的 n x n 系数矩阵都必须满秩，
// 否则会出现「有理数上无穷多解、但暴力能在有限范围里数出整数解」的分歧，
// 这种退化用例不反映程序该有的行为，直接跳过不测。
static bool wellPosed(const WeighingCase& c) {
    int n = c.n;
    for (int k = 1; k <= n + 1; k++) {
        vector<vector<long double>> a(n, vector<long double>(n, 0));
        int r = 0;
        for (int i = 1; i <= n + 1; i++) {
            if (i == k) continue;
            for (int j = 1; j <= n; j++) a[r][j - 1] = c.coef[i][j];
            r++;
        }
        if (rankOf(a, n, n) != n) return false;
    }
    return true;
}

static string dumpCase(const WeighingCase& c) {
    string s = "n=" + to_string(c.n) + " [";
    for (int i = 1; i <= c.n + 1; i++) {
        s += "(";
        for (int j = 1; j <= c.n; j++) s += to_string(c.coef[i][j]) + ",";
        s += "=" + to_string(c.rhs[i]) + ")";
    }
    return s + "]";
}

// 精确版候选集中是否存在「最重物品编号 = A」的合法方案
static bool hasLegalAnswer(const WeighingCase& c, int A) {
    for (int k = 1; k <= c.n + 1; k++) {
        if (exactCheckEx(c, k).first == A) return true;
    }
    return false;
}

static void testCode04() {
    // 4.1 三路互证：完全枚举重量向量 / 精确分数解 / 整数精确消元版
    //     double 版只做「不给出非法答案」的可靠性检查：它的整数判定靠浮点等值，
    //     原作者注释里就写明后期数据会卡精度，所以不要求它和精确解逐例一致
    int tested = 0, illegalCnt = 0, validCnt = 0, skipped = 0, floatDeny = 0;
    for (int it = 0; it < 300; it++) {
        int n = 3;
        // 系数放大到 1..9：0/1 数据下「只违反一条」的整数解太容易撞车，暴力枚举几乎全是多解
        WeighingCase c = makeCase(n, 50, (it % 6 == 0) ? -1 : rndInt(1, n + 1), 9);
        if (!wellPosed(c)) { skipped++; continue; }
        auto r2 = runCode04b(c);
        auto r1 = runCode04(c);
        bool consistent = false;
        long long maxComp = 0;
        auto re = runExact(c, &consistent, &maxComp);
        if (r2 != re) {
            fail("Code04: 整数版与精确版不一致 n=3 整数=(" + to_string(r2.first) + ","
                 + to_string(r2.second) + ") 精确=(" + to_string(re.first) + ","
                 + to_string(re.second) + ") " + dumpCase(c));
            continue;
        }
        if (r1.first == 1 && !hasLegalAnswer(c, r1.second)) {
            fail("Code04: double 版给出了非法答案 n=3 ans=" + to_string(r1.second)
                 + " " + dumpCase(c));
            continue;
        }
        if (r1.first == 0) floatDeny++;
        if (consistent) {
            // 程序只验「删掉一行后剩下的 n 行」；若删掉的行其实也成立（数据一条都没错），
            // 程序的语义与「恰好违反 1 条」的暴力枚举不同。题目保证不会出现，这里跳过。
            skipped++;
            continue;
        }
        // 精确版没有重量的上界；只要它的合法解超出了暴力枚举的盒子（60），两边就没法比
        if (re.first != 0 && maxComp > 60) { skipped++; continue; }
        vector<vector<int>> sols = bruteForce(c, 60);   // 枚举 60^3 个重量向量
        if (sols.size() == 1) {
            validCnt++;
            int expect = 1, mx = sols[0][1];
            for (int j = 2; j <= n; j++) if (sols[0][j] > mx) { mx = sols[0][j]; expect = j; }
            if (re.first != 1 || re.second != expect) {
                fail("Code04: 唯一合法方案时答案错误 期望 " + to_string(expect)
                     + " 实得 (" + to_string(re.first) + "," + to_string(re.second)
                     + ") " + dumpCase(c));
                continue;
            }
        } else if (sols.empty()) {
            illegalCnt++;
            if (re.first != 0) {
                fail("Code04: 无合法方案却给出了答案 n=3 times=" + to_string(re.first)
                     + " " + dumpCase(c));
                continue;
            }
        } else {
            skipped++;
            continue;   // 多解：题目保证不会出现，跳过
        }
        tested++;
        checks++;
    }
    printf("  Code04  枚举暴力对拍通过 %d 例（唯一解 %d，illegal %d，多解/退化跳过 %d，"
           "double 版因精度丢解 %d 例）\n",
           tested, validCnt, illegalCnt, skipped, floatDeny);

    // 4.1b n=4 也用完全枚举对拍几例（30^4 = 81 万，只跑少量）
    for (int it = 0; it < 25; it++) {
        int n = 4;
        WeighingCase c = makeCase(n, 25, (it % 5 == 0) ? -1 : rndInt(1, n + 1), 9);
        if (!wellPosed(c)) { skipped++; continue; }
        bool consistent = false;
        long long maxComp = 0;
        auto re = runExact(c, &consistent, &maxComp);
        auto r2 = runCode04b(c);
        if (re != r2) {
            fail("Code04: n=4 精确版与整数版不一致 " + dumpCase(c));
            continue;
        }
        auto r1 = runCode04(c);
        if (r1.first == 1 && !hasLegalAnswer(c, r1.second)) {
            fail("Code04: n=4 double 版给出了非法答案 ans=" + to_string(r1.second));
            continue;
        }
        if (consistent) { skipped++; continue; }
        if (re.first != 0 && maxComp > 30) { skipped++; continue; }   // 解超出枚举盒子
        vector<vector<int>> sols = bruteForce(c, 30);
        if (sols.size() == 1 && re.first != 1) fail("Code04: n=4 唯一合法方案却 times!=1");
        if (sols.empty() && re.first != 0) fail("Code04: n=4 无合法方案却 times!=0");
        checks++;
    }

    // 4.2 中等规模：整数精确消元版 vs 精确分数版（n = 4..15）
    //     double 版只查可靠性（给出的答案必须在精确候选集里），差异只统计不判错
    int floatDiff = 0, midTested = 0;
    for (int it = 0; it < 400; it++) {
        int n = rndInt(4, 15);
        WeighingCase c = makeCase(n, 100, (it % 7 == 0) ? -1 : rndInt(1, n + 1));
        if (!wellPosed(c)) continue;
        auto r2 = runCode04b(c);
        auto re = runExact(c);
        if (r2 != re) {
            fail("Code04: 中规模整数版与精确版不一致 n=" + to_string(n)
                 + " 整数=(" + to_string(r2.first) + "," + to_string(r2.second)
                 + ") 精确=(" + to_string(re.first) + "," + to_string(re.second) + ")");
            continue;
        }
        auto r1 = runCode04(c);
        if (r1.first == 1 && !hasLegalAnswer(c, r1.second)) {
            fail("Code04: 中规模 double 版给出了非法答案 n=" + to_string(n)
                 + " ans=" + to_string(r1.second));
            continue;
        }
        if (r1 != r2) floatDiff++;
        midTested++;
        checks++;
    }
    printf("  Code04  中规模对拍 %d 例通过（double 版与精确解不同 %d 例，属已知精度局限）\n",
           midTested, floatDiff);

    // 4.3 n = 100 边界：手工构造一份「恰好一条错、且只有一种合法方案」的数据
    //   前 n-1 条称重是路径结构 {i, i+1}，第 n 条是 {n}（这 n 条正好唯一确定重量），
    //   第 n+1 条是错的 {1, 2} = 1（比真值小得多，谁想靠它凑数都会把 x1 顶成负数），
    //   所以只有「删掉第 n+1 条」这一种合法方案，答案必然是物品 n。
    {
        int n = 100;
        WeighingCase c;
        c.n = n;
        c.coef.assign(n + 2, vector<int>(n + 2, 0));
        c.rhs.assign(n + 2, 0);
        vector<int> w(n + 1, 0);
        for (int j = 1; j <= n; j++) w[j] = rndInt(1, 1000);
        w[n] = 5000;                       // 唯一最重物品，且和普通重量拉开差距
        for (int i = 1; i < n; i++) {      // 路径：x_i + x_{i+1}
            c.coef[i][i] = 1;
            c.coef[i][i + 1] = 1;
            c.rhs[i] = w[i] + w[i + 1];
        }
        c.coef[n][n] = 1;                  // 收口：x_n
        c.rhs[n] = w[n];
        c.coef[n + 1][1] = 1;              // 错的那条
        c.coef[n + 1][2] = 1;
        c.rhs[n + 1] = 1;

        auto t0 = chrono::steady_clock::now();
        auto r2 = runCode04b(c);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (r2.first != 1 || r2.second != n) {
            fail("Code04: n=100 手工构造数据的答案错误 times=" + to_string(r2.first)
                 + " ans=" + to_string(r2.second) + " 期望 (1," + to_string(n) + ")");
        }
        printf("  Code04  n=100 整数版用时 %.2f ms（times=%d ans=%d，期望 1/%d）\n",
               ms, r2.first, r2.second, n);
        checks++;

        // double 版同规模只查「能跑完 + 输出在合法范围内」，大数据会卡精度
        auto t1 = chrono::steady_clock::now();
        auto r1 = runCode04(c);
        double ms1 = chrono::duration<double, milli>(chrono::steady_clock::now() - t1).count();
        if (r1.first == 1 && (r1.second < 1 || r1.second > n))
            fail("Code04: n=100 double 版输出编号越界");
        printf("  Code04  n=100 double版用时 %.2f ms（times=%d ans=%d，仅查范围）\n",
               ms1, r1.first, r1.second);
        checks++;
    }
}

int main() {
    printf("class133 tests start\n");
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    printf("checks = %lld\n", checks);
    if (fails) {
        printf("FAILED: %d\n", fails);
        return 1;
    }
    printf("all pass\n");
    return 0;
}