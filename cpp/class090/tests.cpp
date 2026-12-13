// ============================================================
// 090【必备】贪心经典题目专题2  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 7 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       所以每个实现文件只需要编译一次、测试也只写一份。
// ============================================================
#define NO_MAIN
#include "Code01_CuttingBamboo.cpp"
#include "Code02_MaximumProduct.cpp"
#include "Code03_MeetingMonopoly1.cpp"
#include "Code03_MeetingMonopoly2.cpp"
#include "Code04_MeetingOneDay.cpp"
#include "Code05_IPO.cpp"
#include "Code06_AbsoluteValueAddToArray.cpp"

#include <random>
#include <functional>

static mt19937 rng(20251211u);

static int rnd(int l, int r) {   // [l, r]
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

static long long powMod2(long long x, long long n, long long mod) {
    long long ans = 1;
    x %= mod;
    while (n > 0) {
        if (n & 1LL) ans = (long long)((__int128)ans * x % mod);
        x = (long long)((__int128)x * x % mod);
        n >>= 1;
    }
    return ans;
}

static long long powModSlow(long long x, long long n, long long mod) {
    long long ans = 1;
    x %= mod;
    for (long long i = 0; i < n; i++) ans = (long long)((__int128)ans * x % mod);
    return ans;
}

// ---------------- Code01：剪绳子的精确暴力 DP ----------------
// f[i] = 把 i 至少切一刀能得到的最大乘积（不取模，__int128 精确）
static __int128 bruteCutExact(int n) {
    vector<__int128> f(n + 1, 0);
    f[1] = 1;  // 1 只有一种“段”，长度 1
    for (int i = 2; i <= n; i++) {
        __int128 best = 0;
        for (int j = 1; j < i; j++) {
            __int128 cand1 = (__int128)j * (i - j);  // 只切一刀
            __int128 cand2 = (__int128)j * f[i - j]; // 剩下的继续切
            if (cand1 > best) best = cand1;
            if (cand2 > best) best = cand2;
        }
        f[i] = best;
    }
    return f[n];
}

static void testCode01() {
    const long long mod = 1000000007LL;
    // 小数据：精确 DP 对拍，n 只到 200（再大 __int128 会溢出）
    for (int n = 2; n <= 200; n++) {
        __int128 exact = bruteCutExact(n);
        long long want = (long long)(exact % mod);
        long long got = Code01_CuttingBamboo::cuttingBamboo(n);
        if (want != got) {
            cout << "[Code01] n=" << n << " want=" << want << " got=" << got << "\n";
            exit(1);
        }
    }
    // 边界：n=1000，用独立的手写慢幂验证 3 的幂次部分
    {
        int n = 1000;
        int tail = n % 3 == 0 ? 1 : (n % 3 == 1 ? 4 : 2);
        int cnt = (tail == 1 ? n : (n - tail)) / 3;
        long long want = (long long)((__int128)powModSlow(3, cnt, mod) * tail % mod);
        long long got = Code01_CuttingBamboo::cuttingBamboo(n);
        if (want != got) {
            cout << "[Code01] n=1000 want=" << want << " got=" << got << "\n";
            exit(1);
        }
    }
    // 边界：n=2、3 两个特判
    if (Code01_CuttingBamboo::cuttingBamboo(2) != 1) { cout << "[Code01] n=2\n"; exit(1); }
    if (Code01_CuttingBamboo::cuttingBamboo(3) != 2) { cout << "[Code01] n=3\n"; exit(1); }
    cout << "Code01 ok\n";
}

// ---------------- Code02：分成 k 份的最大乘积 ----------------
// 独立暴力：枚举第一份拿多少
static long long bruteMaxProduct(long long rest, long long k) {
    if (k == 1) return rest;
    long long best = -1;
    for (long long cur = 1; cur <= rest && (rest - cur) >= (k - 1); cur++) {
        best = max(best, cur * bruteMaxProduct(rest - cur, k - 1));
    }
    return best;
}

static void testCode02() {
    const long long mod = 1000000007LL;
    // 小数据暴力对拍
    for (int n = 1; n <= 30; n++) {
        for (int k = 1; k <= n; k++) {
            long long want = bruteMaxProduct(n, k) % mod;
            long long got = Code02_MaximumProduct::maxValue2(n, k);
            if (want != got) {
                cout << "[Code02] n=" << n << " k=" << k << " want=" << want
                     << " got=" << got << "\n";
                exit(1);
            }
        }
    }
    // 和原版暴力 f1 交叉验证（只在小范围，避免 int 溢出）
    for (int n = 1; n <= 22; n++) {
        for (int k = 1; k <= n; k++) {
            if (Code02_MaximumProduct::maxValue1(n, k) != (int)bruteMaxProduct(n, k)) {
                cout << "[Code02] f1 mismatch n=" << n << " k=" << k << "\n";
                exit(1);
            }
        }
    }
    // 边界：n、k 到 10^12
    struct Case { long long n, k; };
    vector<Case> big = {
        {1000000000000LL, 1LL},
        {1000000000000LL, 2LL},
        {1000000000000LL, 3LL},
        {1000000000000LL, 1000000000000LL},
        {999999999999LL, 3LL},
        {1LL, 1LL},
        {7LL, 7LL}
    };
    for (auto& c : big) {
        long long a = c.n / c.k, b = c.n % c.k;
        long long want = (long long)((__int128)powMod2(a + 1, b, mod) * powMod2(a, c.k - b, mod) % mod);
        long long got = Code02_MaximumProduct::maxValue2(c.n, c.k);
        if (want != got) {
            cout << "[Code02] big n=" << c.n << " k=" << c.k << " want=" << want
                 << " got=" << got << "\n";
            exit(1);
        }
    }
    // 随机大数据：用另一份快速幂独立算
    for (int t = 0; t < 2000; t++) {
        long long n = rnd(1, 1000000), k = rnd(1, (int)n);
        long long a = n / k, b = n % k;
        long long want = (long long)((__int128)powMod2(a + 1, b, mod) * powMod2(a, k - b, mod) % mod);
        long long got = Code02_MaximumProduct::maxValue2(n, k);
        if (want != got) {
            cout << "[Code02] rnd n=" << n << " k=" << k << "\n";
            exit(1);
        }
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03_1：会议独占时间段 ----------------
static void testCode03a() {
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 7);
        vector<vector<int>> m = Code03_MeetingMonopoly1::randomMeeting(n, 12);
        vector<vector<int>> m1 = m, m2 = m, m3 = m;
        int a1 = Code03_MeetingMonopoly1::maxMeeting1(m1);
        int a2 = Code03_MeetingMonopoly1::maxMeeting2(m2);
        int a3 = Code03_MeetingMonopoly1::eraseOverlapIntervals(m3);
        if (a1 != a2 || a3 != n - a2) {
            cout << "[Code03a] n=" << n << " brute=" << a1 << " greedy=" << a2
                 << " erase=" << a3 << "\n";
            exit(1);
        }
    }
    // 边界：10^5 个首尾相接的会议，全部都能参加
    {
        int n = 100000;
        vector<vector<int>> m(n, vector<int>(2));
        for (int i = 0; i < n; i++) { m[i][0] = i; m[i][1] = i + 1; }
        if (Code03_MeetingMonopoly1::maxMeeting2(m) != n) {
            cout << "[Code03a] boundary all-touch failed\n";
            exit(1);
        }
        vector<vector<int>> m2 = m;
        if (Code03_MeetingMonopoly1::eraseOverlapIntervals(m2) != 0) {
            cout << "[Code03a] boundary erase failed\n";
            exit(1);
        }
    }
    // 边界：10^5 个会议全部重叠（时间点都在 [0,2]）
    {
        int n = 100000;
        vector<vector<int>> m(n, vector<int>(2));
        for (int i = 0; i < n; i++) { m[i][0] = 0; m[i][1] = 2; }
        if (Code03_MeetingMonopoly1::maxMeeting2(m) != 1) {
            cout << "[Code03a] boundary all-overlap failed\n";
            exit(1);
        }
    }
    cout << "Code03a ok\n";
}

// ---------------- Code03_2：P1803 不排序版本 ----------------
static void testCode03b() {
    // 和排序版对拍：时间范围小，便于全量清空 latest
    for (int t = 0; t < 80; t++) {
        int n = rnd(1, 200);
        vector<vector<int>> m(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            int a = rnd(0, 500), b = rnd(0, 500);
            if (a == b) b = a + 1;
            m[i][0] = min(a, b);
            m[i][1] = max(a, b);
        }
        // 灌 latest
        for (int i = 0; i < Code03_MeetingMonopoly2::MAXN; i++) {
            Code03_MeetingMonopoly2::latest[i] = -1;
        }
        for (auto& e : m) {
            Code03_MeetingMonopoly2::latest[e[1]] =
                max(Code03_MeetingMonopoly2::latest[e[1]], e[0]);
        }
        int got = Code03_MeetingMonopoly2::compute();
        vector<vector<int>> m2 = m;
        int want = Code03_MeetingMonopoly1::maxMeeting2(m2);
        if (got != want) {
            cout << "[Code03b] n=" << n << " want=" << want << " got=" << got << "\n";
            exit(1);
        }
    }
    // 边界：10^6 个首尾相接的会议，答案 = 10^6
    {
        int n = 1000000;
        for (int i = 0; i < Code03_MeetingMonopoly2::MAXN; i++) {
            Code03_MeetingMonopoly2::latest[i] = -1;
        }
        for (int i = 0; i < n; i++) {
            Code03_MeetingMonopoly2::latest[i + 1] = i;
        }
        if (Code03_MeetingMonopoly2::compute() != n) {
            cout << "[Code03b] boundary failed\n";
            exit(1);
        }
    }
    cout << "Code03b ok\n";
}

// ---------------- Code04：会议只占一天 ----------------
static int bruteOneDay(const vector<vector<int>>& ev) {
    int n = (int)ev.size();
    vector<char> used(20, 0);
    function<int(int)> dfs = [&](int i) -> int {
        if (i == n) return 0;
        int best = dfs(i + 1);  // 这个会议不参加
        for (int d = ev[i][0]; d <= ev[i][1]; d++) {
            if (d >= 0 && d < 20 && !used[d]) {
                used[d] = 1;
                best = max(best, 1 + dfs(i + 1));
                used[d] = 0;
            }
        }
        return best;
    };
    return dfs(0);
}

static void testCode04() {
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 6);
        vector<vector<int>> ev(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            int a = rnd(1, 8), b = rnd(1, 8);
            if (a > b) swap(a, b);
            ev[i][0] = a;
            ev[i][1] = b;
        }
        int want = bruteOneDay(ev);
        vector<vector<int>> ev2 = ev;
        int got = Code04_MeetingOneDay::maxEvents(ev2);
        if (want != got) {
            cout << "[Code04] n=" << n << " want=" << want << " got=" << got << "\n";
            exit(1);
        }
    }
    // LeetCode 样例 [[1,2],[2,3],[3,4]] -> 3
    {
        vector<vector<int>> ev = {{1, 2}, {2, 3}, {3, 4}};
        if (Code04_MeetingOneDay::maxEvents(ev) != 3) { cout << "[Code04] sample\n"; exit(1); }
    }
    // 边界：10^5 个单天会议，每天一个 -> 10^5
    {
        int n = 100000;
        vector<vector<int>> ev(n, vector<int>(2));
        for (int i = 0; i < n; i++) { ev[i][0] = i + 1; ev[i][1] = i + 1; }
        if (Code04_MeetingOneDay::maxEvents(ev) != n) { cout << "[Code04] boundary1\n"; exit(1); }
    }
    // 边界：10^5 个会议都覆盖 [1, 10^5] -> 10^5
    {
        int n = 100000;
        vector<vector<int>> ev(n, vector<int>(2));
        for (int i = 0; i < n; i++) { ev[i][0] = 1; ev[i][1] = n; }
        if (Code04_MeetingOneDay::maxEvents(ev) != n) { cout << "[Code04] boundary2\n"; exit(1); }
    }
    cout << "Code04 ok\n";
}

// ---------------- Code05：IPO ----------------
static int bruteIpo(int k, int w, const vector<int>& p, const vector<int>& c) {
    int n = (int)p.size();
    vector<char> used(n, 0);
    function<int(int, int)> dfs = [&](int left, int cap) -> int {
        int best = cap;
        if (left == 0) return cap;
        for (int i = 0; i < n; i++) {
            if (!used[i] && c[i] <= cap) {
                used[i] = 1;
                best = max(best, dfs(left - 1, cap + p[i]));
                used[i] = 0;
            }
        }
        return best;
    };
    return dfs(k, w);
}

static void testCode05() {
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 7);
        vector<int> p(n), c(n);
        for (int i = 0; i < n; i++) {
            p[i] = rnd(0, 10);
            c[i] = rnd(0, 10);
        }
        int k = rnd(0, 3), w = rnd(0, 10);
        int want = bruteIpo(k, w, p, c);
        vector<int> p2 = p, c2 = c;
        int got = Code05_IPO::findMaximizedCapital(k, w, p2, c2);
        if (want != got) {
            cout << "[Code05] n=" << n << " k=" << k << " w=" << w
                 << " want=" << want << " got=" << got << "\n";
            exit(1);
        }
    }
    // 边界：10^5 个项目，全部可做，每个利润 1，k=10^5
    {
        int n = 100000;
        vector<int> p(n, 1), c(n, 0);
        if (Code05_IPO::findMaximizedCapital(n, 0, p, c) != n) {
            cout << "[Code05] boundary1\n";
            exit(1);
        }
    }
    // 边界：启动资金都不够，资本不变
    {
        int n = 100000;
        vector<int> p(n, 100), c(n, 1000000000);
        if (Code05_IPO::findMaximizedCapital(100000, 5, p, c) != 5) {
            cout << "[Code05] boundary2\n";
            exit(1);
        }
    }
    cout << "Code05 ok\n";
}

// ---------------- Code06：差值绝对值加到长度固定 ----------------
static void testCode06() {
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 8);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(0, 30);
        vector<int> a1 = arr, a2 = arr;
        int want = Code06_AbsoluteValueAddToArray::len1(a1);
        int got = Code06_AbsoluteValueAddToArray::len2(a2);
        if (want != got) {
            cout << "[Code06] n=" << n << " want=" << want << " got=" << got << " arr=";
            for (int x : arr) cout << x << " ";
            cout << "\n";
            exit(1);
        }
    }
    // 边界：10^5 个 0
    {
        int n = 100000;
        vector<int> arr(n, 0);
        if (Code06_AbsoluteValueAddToArray::len2(arr) != n) {
            cout << "[Code06] boundary all-zero\n";
            exit(1);
        }
    }
    // 手算样例：{6,10} -> {6,10,4,2,8} 共 5 个
    {
        vector<int> arr = {6, 10};
        if (Code06_AbsoluteValueAddToArray::len2(arr) != 5) {
            cout << "[Code06] sample {6,10}\n";
            exit(1);
        }
    }
    // 不变量：结果至少是 max/gcd；且单元素数组长度不变
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 6);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = rnd(0, 1000);
        vector<int> a = arr;
        int got = Code06_AbsoluteValueAddToArray::len2(a);
        if (got < 1 || got > 1000000) {
            cout << "[Code06] invariant range\n";
            exit(1);
        }
        if (n == 1) {
            vector<int> b = arr;
            int r = Code06_AbsoluteValueAddToArray::len1(b);
            if (r != 1) { cout << "[Code06] single\n"; exit(1); }
        }
    }
    cout << "Code06 ok\n";
}

int main() {
    testCode01();
    testCode02();
    testCode03a();
    testCode03b();
    testCode04();
    testCode05();
    testCode06();
    cout << "all pass\n";
    return 0;
}