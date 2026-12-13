// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  tests.cpp
// 对拍 + 边界测试，编译运行后必须打印 all pass
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_BashGame.cpp"
#include "Code02_PrimePowerStones.cpp"
#include "Code03_NimGame.cpp"
#include "Code04_AntiNimGame.cpp"
#include "Code05_FibonacciGame.cpp"
#include "Code06_WythoffGame.cpp"

static int fails = 0;

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL : " << what << '\n';
        fails++;
    }
}

// ---------------- 暴力：巴什博弈 ----------------
static bool bashBrute(int n, int m) { // true = 先手赢
    vector<char> w(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int p = 1; p <= m && p <= i; p++) {
            if (!w[i - p]) {
                w[i] = 1;
                break;
            }
        }
    }
    return w[n] != 0;
}

// ---------------- 暴力：质数次方取石子 ----------------
static vector<int> primePowers(int N) {
    vector<char> comp(N + 1, 0);
    vector<int> res;
    res.push_back(1); // k = 0 时 p^0 = 1，也是合法取法
    for (int p = 2; p <= N; p++) {
        if (comp[p]) {
            continue;
        }
        for (long long q = p; q <= N; q *= p) {
            res.push_back((int)q);
            if (q > N / p) {
                break;
            }
        }
        for (long long q = 2LL * p; q <= N; q += p) {
            comp[(int)q] = 1;
        }
    }
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

static bool primePowerBrute(int n, const vector<int>& moves) { // true = 先手赢
    vector<char> w(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int mv : moves) {
            if (mv > i) {
                break;
            }
            if (!w[i - mv]) {
                w[i] = 1;
                break;
            }
        }
    }
    return w[n] != 0;
}

// ---------------- 暴力：尼姆博弈 ----------------
static map<vector<int>, bool> memoNim;

static bool nimBrute(vector<int> h) {
    sort(h.begin(), h.end());
    if (h.empty() || h.back() == 0) {
        return false; // 无石子可拿，当前玩家输
    }
    auto it = memoNim.find(h);
    if (it != memoNim.end()) {
        return it->second;
    }
    bool win = false;
    for (size_t i = 0; i < h.size() && !win; i++) {
        for (int take = 1; take <= h[i]; take++) {
            vector<int> nh = h;
            nh[i] -= take;
            if (!nimBrute(nh)) {
                win = true;
                break;
            }
        }
    }
    memoNim[h] = win;
    return win;
}

// ---------------- 暴力：反尼姆博弈（拿最后一颗者输） ----------------
static map<vector<int>, bool> memoAnti;

static bool antiBrute(vector<int> h) {
    sort(h.begin(), h.end());
    long long tot = 0;
    for (int x : h) {
        tot += x;
    }
    if (tot == 0) {
        // 上一个玩家拿走了最后一颗，他输了，所以当前玩家赢
        return true;
    }
    auto it = memoAnti.find(h);
    if (it != memoAnti.end()) {
        return it->second;
    }
    bool win = false;
    for (size_t i = 0; i < h.size() && !win; i++) {
        for (int take = 1; take <= h[i]; take++) {
            vector<int> nh = h;
            nh[i] -= take;
            if (!antiBrute(nh)) {
                win = true;
                break;
            }
        }
    }
    memoAnti[h] = win;
    return win;
}

// ---------------- 暴力：斐波那契博弈 ----------------
static map<pair<int, int>, bool> memoFib;

// 当前玩家可以取 1~min(rem, 2*last) 颗，取完最后一颗者胜
static bool fibWin(int rem, int last) {
    if (rem == 0) {
        return false;
    }
    auto key = make_pair(rem, last);
    auto it = memoFib.find(key);
    if (it != memoFib.end()) {
        return it->second;
    }
    int up = min(rem, 2 * last);
    bool win = false;
    for (int mv = 1; mv <= up; mv++) {
        if (mv == rem || !fibWin(rem - mv, mv)) {
            win = true;
            break;
        }
    }
    memoFib[key] = win;
    return win;
}

// 先手第一轮至少取几颗才能必胜
static int fibBrute(int n) {
    for (int x = 1; x <= n; x++) {
        if (x == n || !fibWin(n - x, x)) {
            return x;
        }
    }
    return -1;
}

// ---------------- 暴力：威佐夫博弈 ----------------
static bool wythoffBrute(int a, int b) { // true = 先手赢
    int N = max(a, b);
    vector<vector<char>> w(N + 1, vector<char>(N + 1, 0));
    for (int s = 0; s <= 2 * N; s++) {
        for (int i = 0; i <= N; i++) {
            int j = s - i;
            if (j < 0 || j > N) {
                continue;
            }
            bool win = false;
            for (int t = 1; t <= i && !win; t++) {
                if (!w[i - t][j]) {
                    win = true;
                }
            }
            for (int t = 1; t <= j && !win; t++) {
                if (!w[i][j - t]) {
                    win = true;
                }
            }
            for (int t = 1; t <= min(i, j) && !win; t++) {
                if (!w[i - t][j - t]) {
                    win = true;
                }
            }
            w[i][j] = win;
        }
    }
    return w[a][b] != 0;
}

// ---------------- 工具：ZECKENDORF 最小项 ----------------
// 贪心减最大斐波那契数，最后被减掉的那个就是最小项（1、2、3、5、8...）
static long long smallestZeckendorfTerm(long long n) {
    long long last = n;
    while (n > 0) {
        long long f = Code05_FibonacciGame::bs(n);
        last = f;
        n -= f;
    }
    return last;
}

static bool isFibNumber(long long n) {
    return Code05_FibonacciGame::bs(n) == n;
}

int main() {
    cout << "=== class095 tests ===" << '\n';

    // ---- 1. 巴什博弈：n 0..40, m 1..12 ----
    for (int n = 0; n <= 40; n++) {
        for (int m = 1; m <= 12; m++) {
            bool brute = bashBrute(n, m);
            string got = Code01_BashGame::bashGame2(n, m);
            check((got == "先手") == brute, "bash n=" + to_string(n) + " m=" + to_string(m));
            // 记忆化搜索版（MAXN 之内）
            string got1 = Code01_BashGame::bashGame1(n, m);
            check(got1 == got, "bash dp n=" + to_string(n) + " m=" + to_string(m) + " got " + got1);
        }
    }
    // 巴什博弈大边界：m 远大于 n 时先手直接全拿
    check(Code01_BashGame::bashGame2(1000000000, 1000000000) == "先手", "bash big m>=n");
    check(Code01_BashGame::bashGame2(999999999, 1000000000) == "先手", "bash big n<m");
    check(Code01_BashGame::bashGame2(1000000000, 999999999) == "后手", "bash big n%(m+1)==0");
    check(Code01_BashGame::bashGame2(1000000001, 1000000000) == "后手", "bash big n=m+1");
    check(Code01_BashGame::bashGame2(1000000002, 1000000000) == "先手", "bash big n=m+2");
    for (int i = 0; i < 2000; i++) {
        long long n = rand() % 1000000000LL;
        long long m = rand() % 1000000000LL + 1;
        bool brute = (n % (m + 1)) != 0; // 公式本身即定义，这里只验不越界不炸
        check((Code01_BashGame::bashGame2((int)n, (int)m) == "先手") == brute, "bash rand");
    }

    // ---- 2. 质数次方取石子：n 0..300 与 n%6 对拍 ----
    vector<int> moves = primePowers(300);
    for (int n = 0; n <= 300; n++) {
        bool brute = primePowerBrute(n, moves);
        bool formula = (n % 6) != 0;
        check(brute == formula, "primePower n=" + to_string(n));
        check((Code02_PrimePowerStones::compute(n) == "October wins!") == formula,
              "primePower compute n=" + to_string(n));
    }
    check(Code02_PrimePowerStones::compute(1000000000) == "October wins!", "primePower big 1e9");
    check(Code02_PrimePowerStones::compute(999999996) == "Roy wins!", "primePower big %6==0");

    // ---- 3. 尼姆博弈：最多 3 堆，每堆 0..5 ----
    for (int a = 0; a <= 5; a++) {
        for (int b = 0; b <= 5; b++) {
            for (int c = 0; c <= 5; c++) {
                vector<int> h = {a, b, c};
                bool brute = nimBrute(h);
                bool formula = (a ^ b ^ c) != 0;
                check(brute == formula, "nim " + to_string(a) + "," + to_string(b) + "," + to_string(c));
                check((Code03_NimGame::compute(h) == "Yes") == formula, "nim compute");
            }
        }
    }
    // 4 堆随机对拍
    for (int it = 0; it < 3000; it++) {
        vector<int> h(4);
        int x = 0;
        for (int i = 0; i < 4; i++) {
            h[i] = rand() % 4;
            x ^= h[i];
        }
        check(nimBrute(h) == (x != 0), "nim rand4");
    }
    // 大边界：堆大小到 1e9
    {
        vector<int> h = {1000000000, 999999999, 123456789, 1};
        int x = 0;
        for (int v : h) {
            x ^= v;
        }
        check((Code03_NimGame::compute(h) == "Yes") == (x != 0), "nim big");
    }

    // ---- 4. 反尼姆博弈：最多 3 堆，每堆 1..5 ----
    for (int a = 1; a <= 5; a++) {
        for (int b = 1; b <= 5; b++) {
            for (int c = 1; c <= 5; c++) {
                vector<int> h = {a, b, c};
                bool brute = antiBrute(h);
                // 复用原版 compute（写全局 stones/n）
                Code04_AntiNimGame::n = 3;
                Code04_AntiNimGame::stones[0] = a;
                Code04_AntiNimGame::stones[1] = b;
                Code04_AntiNimGame::stones[2] = c;
                bool formula = (Code04_AntiNimGame::compute() == "John");
                check(brute == formula,
                      "antiNim " + to_string(a) + "," + to_string(b) + "," + to_string(c) +
                          " brute=" + to_string(brute) + " formula=" + to_string(formula));
            }
        }
    }
    // 单堆、两堆的极端情况
    for (int a = 1; a <= 30; a++) {
        for (int b = 1; b <= 30; b++) {
            Code04_AntiNimGame::n = 2;
            Code04_AntiNimGame::stones[0] = a;
            Code04_AntiNimGame::stones[1] = b;
            vector<int> h = {a, b};
            check((Code04_AntiNimGame::compute() == "John") == antiBrute(h),
                  "antiNim2 " + to_string(a) + "," + to_string(b));
        }
    }
    // 大边界：全是 1 的 50 堆
    {
        Code04_AntiNimGame::n = 50;
        for (int i = 0; i < 50; i++) {
            Code04_AntiNimGame::stones[i] = 1;
        }
        check(Code04_AntiNimGame::compute() == "John", "antiNim 50x1 (even)");
        Code04_AntiNimGame::n = 49;
        check(Code04_AntiNimGame::compute() == "Brother", "antiNim 49x1 (odd)");
        Code04_AntiNimGame::n = 50;
        for (int i = 0; i < 50; i++) {
            Code04_AntiNimGame::stones[i] = 1000000000;
        }
        check(Code04_AntiNimGame::compute() == "Brother", "antiNim 50x1e9 (eor=0)");
    }

    // ---- 5. 斐波那契博弈：n 1..45 与暴力对拍 ----
    Code05_FibonacciGame::build();
    for (int n = 1; n <= 45; n++) {
        long long got = Code05_FibonacciGame::compute(n);
        int brute = fibBrute(n);
        check(got == brute, "fib n=" + to_string(n) + " got=" + to_string(got) +
                                " brute=" + to_string(brute));
    }
    // 大边界 1e15：斐波那契数本身答案就是它自己
    for (int i = 0; i <= Code05_FibonacciGame::size; i++) {
        long long fv = Code05_FibonacciGame::f[i];
        check(Code05_FibonacciGame::compute(fv) == fv, "fib number " + to_string(fv));
    }
    // 非斐波那契数：答案 == Zeckendorf 最小项，且取完后对手的最小项 > 答案
    for (int it = 0; it < 20000; it++) {
        long long n = (long long)((((unsigned long long)rand() << 30) ^ ((unsigned long long)rand() << 15) ^ (unsigned long long)rand()) % 1000000000000000ULL) + 1;
        long long ans = Code05_FibonacciGame::compute(n);
        check(ans >= 1 && ans <= n, "fib range n=" + to_string(n));
        if (isFibNumber(n)) {
            check(ans == n, "fib isFib n=" + to_string(n) + " ans=" + to_string(ans));
        } else {
            check(ans == smallestZeckendorfTerm(n),
                  "fib zeck n=" + to_string(n) + " ans=" + to_string(ans) +
                      " zeck=" + to_string(smallestZeckendorfTerm(n)));
            // 取完后剩余部分的最小项必须 > ans，对手无法一次拿走，这就是必胜依据
            check(smallestZeckendorfTerm(n - ans) > ans,
                  "fib rest n=" + to_string(n) + " ans=" + to_string(ans));
        }
    }
    check(Code05_FibonacciGame::compute(1000000000000000LL) > 0, "fib 1e15");
    check(Code05_FibonacciGame::compute(1) == 1, "fib 1");
    check(Code05_FibonacciGame::compute(2) == 2, "fib 2");

    // ---- 6. 威佐夫博弈：0..16 网格与暴力对拍 ----
    for (int a = 0; a <= 16; a++) {
        for (int b = 0; b <= 16; b++) {
            bool bruteWin = wythoffBrute(a, b);
            Code06_WythoffGame::a = a;
            Code06_WythoffGame::b = b;
            int got = Code06_WythoffGame::computeExact();
            check((got == 1) == bruteWin, "wythoff " + to_string(a) + "," + to_string(b));
            // 浮点版在小数据上必须一致
            check(Code06_WythoffGame::compute() == got, "wythoff float " + to_string(a) + "," + to_string(b));
        }
    }
    // 大边界：奇异局势 (floor(kφ), floor(kφ)+k) 后手必胜；扰动一格先手必胜
    for (long long k = 1; k <= 300000; k++) {
        long long lo = Code06_WythoffGame::floorMulPhi(k);
        long long hi = lo + k;
        check(Code06_WythoffGame::floorMulPhi(hi - lo) == lo, "wythoff phi k=" + to_string(k));
        // 用 computeExact 走一遍（数值超过 int 时只验 floorMulPhi）
        if (hi <= 2000000000LL) {
            Code06_WythoffGame::a = (int)lo;
            Code06_WythoffGame::b = (int)hi;
            check(Code06_WythoffGame::computeExact() == 0, "wythoff lose k=" + to_string(k));
            Code06_WythoffGame::b = (int)(hi + 1);
            check(Code06_WythoffGame::computeExact() == 1, "wythoff win+1 k=" + to_string(k));
            Code06_WythoffGame::b = (int)hi;
            Code06_WythoffGame::a = (int)(lo + 1);
            check(Code06_WythoffGame::computeExact() == 1, "wythoff win2 k=" + to_string(k));
        }
    }
    // isqrt 正确性：s*s <= x < (s+1)^2
    {
        unsigned long long xs[] = {0ULL, 1ULL, 2ULL, 4ULL, 5ULL, 999999999999999999ULL,
                                   1000000000000000000ULL, 5000000000000000000ULL,
                                   18000000000000000000ULL};
        for (unsigned long long x : xs) {
            unsigned long long s = Code06_WythoffGame::isqrt((unsigned __int128)x);
            check((unsigned __int128)s * s <= x, "isqrt lower x=" + to_string(x));
            check((unsigned __int128)(s + 1) * (s + 1) > x, "isqrt upper x=" + to_string(x));
        }
    }
    // 已知奇异局势对
    {
        long long expect[][2] = {{1, 2}, {3, 5}, {4, 7}, {6, 10}, {8, 13}, {9, 15}, {11, 18}, {12, 20}};
        for (auto& e : expect) {
            Code06_WythoffGame::a = (int)e[0];
            Code06_WythoffGame::b = (int)e[1];
            check(Code06_WythoffGame::computeExact() == 0, "wythoff known pair");
        }
    }

    if (fails == 0) {
        cout << "all pass" << '\n';
    } else {
        cout << "failed cases: " << fails << '\n';
    }
    return fails == 0 ? 0 : 1;
}