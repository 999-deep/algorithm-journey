// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  对拍与边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
//
// 覆盖：
//   1. Code01  isPrime 与埃氏筛对拍 0..20000、1e6 附近随机、1e9 附近大数
//   2. Code02_1 Miller-Rabin(long long 乘法) 与筛对拍；1e9 内的边界
//   3. Code02_4 龟速乘 Miller-Rabin 与筛对拍；与 Code02_3(__int128)、Code02_2 在
//      随机 63 位整数上交叉验证；2^61-1、最大的 63 位质数等已知答案
//   4. Code02_2 库函数路线的 64 位版：能装下 2^64 以内的最大质数
//   5. Code02_InputLong  f1 丢精度、f2 精确（重定向 cin/cout 实测）
//   6. Code03  f(n) 质因子输出与暴力对拍；largestComponentSize 与暴力/独立实现对拍
//   7. Code04  三种筛 0..200 与暴力对拍；π(1e6)、π(1e7) 已知值；边界 n=0/1/2
// ============================================================
#define NO_MAIN
#include "Code01_SmallNumberIsPrime.cpp"
#include "Code02_InputLong.cpp"
#include "Code02_LargeNumberIsPrime1.cpp"
#include "Code02_LargeNumberIsPrime2.cpp"
#include "Code02_LargeNumberIsPrime3.cpp"
#include "Code02_LargeNumberIsPrime4.cpp"
#include "Code03_PrimeFactors.cpp"
#include "Code04_EhrlichAndEuler.cpp"

static int g_fail = 0;
static int g_checks = 0;

static void check(bool cond, const string& msg) {
    g_checks++;
    if (!cond) {
        g_fail++;
        cout << "FAIL: " << msg << "\n";
    }
}

// ---------------- 参考实现 ----------------

// 小范围埃氏筛，返回 isPrime 表（0..n）
static vector<char> sieveTable(int n) {
    vector<char> isP(n + 1, 1);
    if (n >= 0) isP[0] = 0;
    if (n >= 1) isP[1] = 0;
    for (long long i = 2; i * i <= n; i++) {
        if (isP[i]) {
            for (long long j = i * i; j <= n; j += i) {
                isP[j] = 0;
            }
        }
    }
    return isP;
}

static bool bruteIsPrime(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

static vector<long long> bruteFactors(long long n) {
    vector<long long> r;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            r.push_back(p);
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) r.push_back(n);
    return r;
}

// 暴力求最大连通分量：两两 gcd > 1 就合并
static int bruteLargestComponent(const vector<int>& a) {
    int n = (int) a.size();
    vector<int> f(n), sz(n, 1);
    for (int i = 0; i < n; i++) f[i] = i;
    function<int(int)> find = [&](int x) {
        while (x != f[x]) {
            f[x] = f[f[x]];
            x = f[x];
        }
        return x;
    };
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (std::gcd(a[i], a[j]) > 1) {
                int x = find(i), y = find(j);
                if (x != y) {
                    f[x] = y;
                    sz[y] += sz[x];
                }
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (find(i) == i) ans = std::max(ans, sz[i]);
    }
    return ans;
}

// 独立实现：最小质因子 + 并查集，用于大数据交叉验证
static int spfLargestComponent(const vector<int>& a) {
    int n = (int) a.size();
    int maxv = 0;
    for (int v : a) maxv = std::max(maxv, v);
    vector<int> spf(maxv + 1, 0);
    for (int i = 2; i <= maxv; i++) {
        if (spf[i] == 0) {
            for (long long j = i; j <= maxv; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }
    vector<int> f(n), sz(n, 1);
    for (int i = 0; i < n; i++) f[i] = i;
    function<int(int)> find = [&](int x) {
        while (x != f[x]) {
            f[x] = f[f[x]];
            x = f[x];
        }
        return x;
    };
    unordered_map<int, int> first;
    for (int i = 0; i < n; i++) {
        int x = a[i];
        while (x > 1) {
            int p = spf[x];
            while (x % p == 0) x /= p;
            auto it = first.find(p);
            if (it == first.end()) {
                first[p] = i;
            } else {
                int u = find(it->second), v = find(i);
                if (u != v) {
                    f[u] = v;
                    sz[v] += sz[u];
                }
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (find(i) == i) ans = std::max(ans, sz[i]);
    }
    return ans;
}

// ---------------- 输入输出重定向工具 ----------------

static string runWithInput(const string& in, const function<void()>& fn) {
    istringstream iss(in);
    streambuf* oldIn = cin.rdbuf(iss.rdbuf());
    ostringstream os;
    streambuf* oldOut = cout.rdbuf(os.rdbuf());
    fn();
    cout.rdbuf(oldOut);
    cin.clear();
    cin.rdbuf(oldIn);
    return os.str();
}

static string capture(const function<void()>& fn) {
    ostringstream os;
    streambuf* oldOut = cout.rdbuf(os.rdbuf());
    fn();
    cout.rdbuf(oldOut);
    return os.str();
}

// 取最后一行（去掉行尾 \r）
static string lastLine(const string& s) {
    size_t end = s.find_last_not_of("\r\n");
    if (end == string::npos) return "";
    size_t beg = s.find_last_of('\n', end);
    beg = (beg == string::npos) ? 0 : beg + 1;
    return s.substr(beg, end - beg + 1);
}

// ---------------- 1. Code01 试除法 ----------------
static void testCode01() {
    vector<char> isP = sieveTable(20000);
    for (int n = 0; n <= 20000; n++) {
        if (Code01_SmallNumberIsPrime::isPrime(n) != (bool) isP[n]) {
            check(false, "Code01 0..20000 n=" + to_string(n));
            return;
        }
    }
    check(true, "Code01 0..20000 全部与埃氏筛一致");

    // 1e6 附近随机
    mt19937 rng(97);
    for (int k = 0; k < 200; k++) {
        long long n = 1000000 + (long long) (rng() % 100000);
        check(Code01_SmallNumberIsPrime::isPrime(n) == bruteIsPrime(n),
              "Code01 1e6 附近 n=" + to_string(n));
    }

    // 已知大数：1e9+7、1e9+9 是质数，1000000007*7 是合数
    check(Code01_SmallNumberIsPrime::isPrime(1000000007LL), "Code01 1e9+7 质数");
    check(Code01_SmallNumberIsPrime::isPrime(1000000009LL), "Code01 1e9+9 质数");
    check(!Code01_SmallNumberIsPrime::isPrime(1000000007LL * 7), "Code01 7*(1e9+7) 合数");
    check(!Code01_SmallNumberIsPrime::isPrime(1000001LL), "Code01 1000001=101*9901 合数");
    check(Code01_SmallNumberIsPrime::isPrime(1000003LL), "Code01 1000003 质数");
    cout << "  Code01 done\n";
}

// ---------------- 2. Code02_1 long long 乘法版 ----------------
static void testMillerRabinLong() {
    vector<char> isP = sieveTable(10000);
    for (int n = 0; n <= 10000; n++) {
        if (Code02_LargeNumberIsPrime1::millerRabin(n) != (bool) isP[n]) {
            check(false, "Code02_1 0..10000 n=" + to_string(n));
            return;
        }
    }
    check(true, "Code02_1 0..10000 全部与埃氏筛一致");

    // 1e9 范围内与筛/暴力一致；与龟速乘版交叉
    mt19937 rng(9701);
    for (int k = 0; k < 300; k++) {
        long long n = (long long) (rng() % 1000000000ULL);
        bool a = Code02_LargeNumberIsPrime1::millerRabin(n);
        bool b = Code02_LargeNumberIsPrime4::millerRabin(n);
        check(a == b, "Code02_1 vs Code02_4 n=" + to_string(n));
        if (n <= 1000000) {
            check(a == bruteIsPrime(n), "Code02_1 vs 暴力 n=" + to_string(n));
        }
    }
    check(Code02_LargeNumberIsPrime1::millerRabin(1000000007LL), "Code02_1 1e9+7 质数");
    check(!Code02_LargeNumberIsPrime1::millerRabin(1000000007LL * 2), "Code02_1 偶数合数");
    cout << "  Code02_1 done\n";
}

// ---------------- 3. Code02_3(__int128) / Code02_4(龟速乘) / Code02_2(库函数路线) ----------------
static void testMillerRabin128() {
    using ll = Code02_LargeNumberIsPrime3::ll;

    // 小范围与筛对拍（龟速乘版）
    vector<char> isP = sieveTable(10000);
    for (int n = 0; n <= 10000; n++) {
        if (Code02_LargeNumberIsPrime4::millerRabin(n) != (bool) isP[n]) {
            check(false, "Code02_4 0..10000 n=" + to_string(n));
            return;
        }
    }
    check(true, "Code02_4 0..10000 全部与埃氏筛一致");

    // 已知 63 位以内答案
    check(Code02_LargeNumberIsPrime3::miller_rabin((ll) 2305843009213693951ULL), "2^61-1 是质数(128 位版)");
    check(Code02_LargeNumberIsPrime4::millerRabin(2305843009213693951LL), "2^61-1 是质数(龟速乘版)");
    check(Code02_LargeNumberIsPrime3::miller_rabin((ll) 9223372036854775783ULL), "最大的 63 位质数");
    check(!Code02_LargeNumberIsPrime4::millerRabin(2305843009213693952LL), "2^61 是合数");
    check(!Code02_LargeNumberIsPrime4::millerRabin(1000000016000000063LL), "1e9+7 乘 1e9+9 是合数");

    // 随机 63 位奇数（保证转成 long long 仍是正数）：三个版本互相一致
    mt19937_64 rng(9702);
    for (int k = 0; k < 2000; k++) {
        unsigned long long n = (rng() >> 1) | 1ULL;
        bool b3 = Code02_LargeNumberIsPrime3::miller_rabin((ll) n);
        bool b4 = Code02_LargeNumberIsPrime4::millerRabin((long long) n);
        bool b2 = Code02_LargeNumberIsPrime2::isProbablePrime(n, 12);
        if (b3 != b4 || b3 != b2) {
            check(false, "随机 63 位三版本不一致 n=" + to_string(n));
            return;
        }
    }
    check(true, "随机 2000 个 63 位奇数三版本一致");

    // 无符号 64 位：Code02_2 用 unsigned __int128 中转，能装下 2^64 以内的最大质数；
    // Code02_3 的 __int128 是有符号的，(n-1)^2 会超过 2^127，只保证到 2^63 左右。
    unsigned long long bigPrime = 18446744073709551557ULL;
    check(Code02_LargeNumberIsPrime2::isProbablePrime(bigPrime, 12), "2^64 以内最大质数(无符号版)");
    check(!Code02_LargeNumberIsPrime2::isProbablePrime(bigPrime - 2, 12), "2^64 以内最大质数-2 是合数");
    cout << "  Code02_2/3/4 done\n";
}

// ---------------- 4. Code02_InputLong ----------------
static void testInputLong() {
    const string exact = "131237128371723187";
    string o1 = lastLine(runWithInput(exact + "\n", [] { Code02_InputLong::f1(); }));
    string o2 = lastLine(runWithInput(exact + "\n", [] { Code02_InputLong::f2(); }));
    check(o1 != exact, "Code02 f1 应当丢精度，实际输出 " + o1);
    check(o2 == exact, "Code02 f2 必须精确，实际输出 " + o2);
    cout << "  Code02_InputLong done（f1=" << o1 << "，f2=" << o2 << "）\n";
}

// ---------------- 5. Code03 ----------------
static void testPrimeFactors() {
    // 4012100 = 2^2 * 5^2 * 53 * 757
    string out = capture([] { Code03_PrimeFactors::f(4012100); });
    check(out == "2\n5\n53\n757\n", "Code03 f(4012100) 输出: " + out);

    check(capture([] { Code03_PrimeFactors::f(1); }) == "", "Code03 f(1) 无输出");
    check(capture([] { Code03_PrimeFactors::f(2); }) == "2\n", "Code03 f(2) 输出 2");

    mt19937 rng(9703);
    for (int k = 0; k < 300; k++) {
        int n = 1 + (int) (rng() % 100000);
        string got = capture([n] { Code03_PrimeFactors::f(n); });
        string want;
        for (long long p : bruteFactors(n)) want += to_string(p) + "\n";
        if (got != want) {
            check(false, "Code03 f(" + to_string(n) + ") 输出 " + got + " 期望 " + want);
            return;
        }
    }
    check(true, "Code03 f(n) 300 个随机数全部与暴力一致");
    cout << "  Code03 f done\n";
}

static void testLargestComponent() {
    // LeetCode 样例
    {
        vector<int> a = {4, 6, 15, 35};
        check(Code03_PrimeFactors::largestComponentSize(a) == 4, "LC952 [4,6,15,35] = 4");
        vector<int> b = {20, 50, 9, 63};
        check(Code03_PrimeFactors::largestComponentSize(b) == 2, "LC952 [20,50,9,63] = 2");
        vector<int> c = {2, 3, 5, 7};
        check(Code03_PrimeFactors::largestComponentSize(c) == 1, "LC952 全互质 = 1");
        vector<int> d = {1};
        check(Code03_PrimeFactors::largestComponentSize(d) == 1, "LC952 [1] = 1");
        vector<int> e = {1, 2, 3};
        check(Code03_PrimeFactors::largestComponentSize(e) == 1, "LC952 含 1 = 1");
    }

    // 小数据随机对拍
    mt19937 rng(9704);
    for (int k = 0; k < 500; k++) {
        int n = 1 + (int) (rng() % 8);
        vector<int> a;
        while ((int) a.size() < n) {
            int v = 1 + (int) (rng() % 3000);
            bool dup = false;
            for (int x : a) dup |= (x == v);
            if (!dup) a.push_back(v);
        }
        int got = Code03_PrimeFactors::largestComponentSize(a);
        int want = bruteLargestComponent(a);
        if (got != want) {
            check(false, "LC952 暴力对拍不等 got=" + to_string(got) + " want=" + to_string(want));
            return;
        }
    }
    check(true, "LC952 500 组小数据与暴力一致");

    // 20000 个元素的上边界：与独立实现交叉
    vector<int> big;
    for (int i = 2; i <= 20001; i++) big.push_back(i);
    check(Code03_PrimeFactors::largestComponentSize(big) == spfLargestComponent(big),
          "LC952 20000 个元素与独立实现一致");
    // 全部是 1
    vector<int> ones(20000, 1);
    check(Code03_PrimeFactors::largestComponentSize(ones) == 1, "LC952 20000 个 1 = 1");
    cout << "  Code03 largestComponentSize done\n";
}

// ---------------- 6. Code04 质数筛 ----------------
static void testSieves() {
    // 0..200 与暴力逐一对拍
    for (int n = 0; n <= 200; n++) {
        int m = n - 1;
        int brute = 0;
        for (int x = 2; x <= m; x++) brute += bruteIsPrime(x);
        int c1 = Code04_EhrlichAndEuler::countPrimes(n);
        int c2 = Code04_EhrlichAndEuler::ehrlich(m);
        int c3 = Code04_EhrlichAndEuler::euler(m);
        int c4 = Code04_EhrlichAndEuler::ehrlich2(m);
        if (c1 != brute || c2 != brute || c3 != brute || c4 != brute) {
            check(false, "Code04 n=" + to_string(n) + " " + to_string(c1) + "/" +
                             to_string(c2) + "/" + to_string(c3) + "/" + to_string(c4) +
                             " 暴力=" + to_string(brute));
            return;
        }
    }
    check(true, "Code04 0..200 四种写法与暴力一致");

    check(Code04_EhrlichAndEuler::countPrimes(0) == 0, "countPrimes(0)=0");
    check(Code04_EhrlichAndEuler::countPrimes(1) == 0, "countPrimes(1)=0");
    check(Code04_EhrlichAndEuler::countPrimes(2) == 0, "countPrimes(2)=0");
    check(Code04_EhrlichAndEuler::countPrimes(3) == 1, "countPrimes(3)=1");
    check(Code04_EhrlichAndEuler::countPrimes(4) == 2, "countPrimes(4)=2");

    // 已知值：π(1e6)=78498，π(1e7)=664579
    check(Code04_EhrlichAndEuler::ehrlich(1000000) == 78498, "π(1e6)=78498");
    check(Code04_EhrlichAndEuler::euler(1000000) == 78498, "欧拉筛 π(1e6)=78498");
    check(Code04_EhrlichAndEuler::ehrlich2(1000000) == 78498, "改进埃氏筛 π(1e6)=78498");

    check(Code04_EhrlichAndEuler::ehrlich(10000000) == 664579, "π(1e7)=664579");
    check(Code04_EhrlichAndEuler::euler(10000000) == 664579, "欧拉筛 π(1e7)=664579");
    check(Code04_EhrlichAndEuler::ehrlich2(10000000) == 664579, "改进埃氏筛 π(1e7)=664579");
    cout << "  Code04 done\n";
}

int main() {
    testCode01();
    testMillerRabinLong();
    testMillerRabin128();
    testInputLong();
    testPrimeFactors();
    testLargestComponent();
    testSieves();

    cout << "\ntotal checks: " << g_checks << ", failed: " << g_fail << "\n";
    if (g_fail == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "some tests failed\n";
    return 1;
}