// ============================================================
// class069【必备】从递归入手三维动态规划  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe  必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_OnesAndZeroes.cpp"
#include "Code02_ProfitableSchemes.cpp"
#include "Code03_KnightProbabilityInChessboard.cpp"
#include "Code04_PathsDivisibleByK.cpp"
#include "Code05_ScrambleString.cpp"

#include <random>
#include <set>

static std::mt19937 rng(20261211u);

static int randInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static long long modPow(long long a, long long e, long long m) {
    long long r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) {
            r = r * a % m;
        }
        a = a * a % m;
        e >>= 1;
    }
    return r;
}

// ============================================================
// Code01 独立实现：枚举 2^len 个子集（小 len 用）
// ============================================================
static int bruteOnesAndZeroes(const std::vector<std::string>& strs, int m, int n) {
    int len = (int)strs.size();
    int best = 0;
    for (int mask = 0; mask < (1 << len); mask++) {
        int z = 0, o = 0, cnt = 0;
        for (int i = 0; i < len; i++) {
            if ((mask >> i) & 1) {
                cnt++;
                for (char c : strs[i]) {
                    if (c == '0') {
                        z++;
                    } else {
                        o++;
                    }
                }
            }
        }
        if (z <= m && o <= n) {
            best = std::max(best, cnt);
        }
    }
    return best;
}

static void testCode01() {
    // 1) LeetCode 官方样例
    {
        std::vector<std::string> s1 = {"10", "0001", "111001", "1", "0"};
        if (Code01_OnesAndZeroes::findMaxForm1(s1, 5, 3) != 4 ||
            Code01_OnesAndZeroes::findMaxForm2(s1, 5, 3) != 4 ||
            Code01_OnesAndZeroes::findMaxForm3(s1, 5, 3) != 4 ||
            Code01_OnesAndZeroes::findMaxForm4(s1, 5, 3) != 4) {
            std::cout << "Code01 case1 fail\n";
            std::exit(1);
        }
        std::vector<std::string> s2 = {"10", "0", "1"};
        if (Code01_OnesAndZeroes::findMaxForm1(s2, 1, 1) != 2 ||
            Code01_OnesAndZeroes::findMaxForm2(s2, 1, 1) != 2 ||
            Code01_OnesAndZeroes::findMaxForm3(s2, 1, 1) != 2 ||
            Code01_OnesAndZeroes::findMaxForm4(s2, 1, 1) != 2) {
            std::cout << "Code01 case2 fail\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍：四个版本 + 暴力
    for (int t = 0; t < 400; t++) {
        int len = randInt(1, 10);
        std::vector<std::string> strs(len);
        for (int i = 0; i < len; i++) {
            int l = randInt(1, 5);
            strs[i].assign(l, '0');
            for (int j = 0; j < l; j++) {
                strs[i][j] = (char)('0' + randInt(0, 1));
            }
        }
        int m = randInt(0, 6), n = randInt(0, 6);
        int want = bruteOnesAndZeroes(strs, m, n);
        int a1 = Code01_OnesAndZeroes::findMaxForm1(strs, m, n);
        int a2 = Code01_OnesAndZeroes::findMaxForm2(strs, m, n);
        int a3 = Code01_OnesAndZeroes::findMaxForm3(strs, m, n);
        int a4 = Code01_OnesAndZeroes::findMaxForm4(strs, m, n);
        if (a1 != want || a2 != want || a3 != want || a4 != want) {
            std::cout << "Code01 random fail: m=" << m << " n=" << n
                      << " got=" << a1 << "," << a2 << "," << a3 << "," << a4
                      << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：600 个 "1"，m = n = 100 -> 最多 100 个
    {
        std::vector<std::string> strs(600, "1");
        int a3 = Code01_OnesAndZeroes::findMaxForm3(strs, 100, 100);
        int a4 = Code01_OnesAndZeroes::findMaxForm4(strs, 100, 100);
        if (a3 != 100 || a4 != 100) {
            std::cout << "Code01 boundary all-ones fail: " << a3 << " " << a4 << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：600 个 "0"，m = n = 100 -> 最多 100 个
    {
        std::vector<std::string> strs(600, "0");
        int a2 = Code01_OnesAndZeroes::findMaxForm2(strs, 100, 100);
        int a4 = Code01_OnesAndZeroes::findMaxForm4(strs, 100, 100);
        if (a2 != 100 || a4 != 100) {
            std::cout << "Code01 boundary all-zeros fail: " << a2 << " " << a4 << "\n";
            std::exit(1);
        }
    }
    // 5) 边界：600 个长 100 的随机串，m = n = 100（LeetCode 上限），三版本互验
    {
        std::vector<std::string> strs(600);
        for (int i = 0; i < 600; i++) {
            strs[i].assign(100, '0');
            for (int j = 0; j < 100; j++) {
                strs[i][j] = (char)('0' + randInt(0, 1));
            }
        }
        int a2 = Code01_OnesAndZeroes::findMaxForm2(strs, 100, 100);
        int a3 = Code01_OnesAndZeroes::findMaxForm3(strs, 100, 100);
        int a4 = Code01_OnesAndZeroes::findMaxForm4(strs, 100, 100);
        if (a2 != a3 || a3 != a4) {
            std::cout << "Code01 boundary 600x100 fail: " << a2 << " " << a3 << " " << a4 << "\n";
            std::exit(1);
        }
    }
}

// ============================================================
// Code02 独立实现：枚举 2^m 个子集
// ============================================================
static long long bruteSchemes(int n, int minProfit, const std::vector<int>& group,
                              const std::vector<int>& profit) {
    int m = (int)group.size();
    long long cnt = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        long long g = 0, p = 0;
        for (int i = 0; i < m; i++) {
            if ((mask >> i) & 1) {
                g += group[i];
                p += profit[i];
            }
        }
        if (g <= n && p >= minProfit) {
            cnt++;
        }
    }
    return cnt;
}

static void testCode02() {
    // 1) LeetCode 官方样例
    {
        std::vector<int> g1 = {2, 3, 5}, p1 = {6, 7, 8};
        if (Code02_ProfitableSchemes::profitableSchemes1(10, 5, g1, p1) != 7 ||
            Code02_ProfitableSchemes::profitableSchemes2(10, 5, g1, p1) != 7 ||
            Code02_ProfitableSchemes::profitableSchemes3(10, 5, g1, p1) != 7) {
            std::cout << "Code02 case1 fail\n";
            std::exit(1);
        }
        std::vector<int> g2 = {2, 2}, p2 = {2, 3};
        if (Code02_ProfitableSchemes::profitableSchemes1(5, 3, g2, p2) != 2 ||
            Code02_ProfitableSchemes::profitableSchemes2(5, 3, g2, p2) != 2 ||
            Code02_ProfitableSchemes::profitableSchemes3(5, 3, g2, p2) != 2) {
            std::cout << "Code02 case2 fail\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍
    //    注意：原题保证 group[i] >= 1（每人只能做一项工作，0 人的工作不会出现）。
    //    原 java 的 f1/f2 用「r <= 0 就直接收尾」来剪枝，这个剪枝依赖 group[i] >= 1；
    //    这里也按原题约束取 group[i] >= 1，profit[i] 可以是 0。
    for (int t = 0; t < 300; t++) {
        int m = randInt(1, 12);
        std::vector<int> group(m), profit(m);
        for (int i = 0; i < m; i++) {
            group[i] = randInt(1, 6);
            profit[i] = randInt(0, 6);
        }
        int n = randInt(0, 12);
        int minProfit = randInt(0, 12);
        long long want = bruteSchemes(n, minProfit, group, profit) % 1000000007;
        int a1 = Code02_ProfitableSchemes::profitableSchemes1(n, minProfit, group, profit);
        int a2 = Code02_ProfitableSchemes::profitableSchemes2(n, minProfit, group, profit);
        int a3 = Code02_ProfitableSchemes::profitableSchemes3(n, minProfit, group, profit);
        if ((long long)a1 != want || (long long)a2 != want || (long long)a3 != want) {
            std::cout << "Code02 random fail: n=" << n << " minProfit=" << minProfit
                      << " got=" << a1 << "," << a2 << "," << a3
                      << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：minProfit = 0、100 个只占 1 人的工作 -> 2^100 种全要
    {
        std::vector<int> group(100, 1), profit(100, 1);
        long long want = modPow(2, 100, 1000000007);
        int a2 = Code02_ProfitableSchemes::profitableSchemes2(100, 0, group, profit);
        int a3 = Code02_ProfitableSchemes::profitableSchemes3(100, 0, group, profit);
        if ((long long)a2 != want || (long long)a3 != want) {
            std::cout << "Code02 boundary 2^100 fail: " << a2 << " " << a3
                      << " want " << want << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：100 个工作、minProfit = 100，两版本互验（n 也取上限）
    {
        std::vector<int> group(100), profit(100);
        for (int i = 0; i < 100; i++) {
            group[i] = randInt(1, 10);
            profit[i] = randInt(1, 10);
        }
        int a2 = Code02_ProfitableSchemes::profitableSchemes2(100, 100, group, profit);
        int a3 = Code02_ProfitableSchemes::profitableSchemes3(100, 100, group, profit);
        if (a2 != a3) {
            std::cout << "Code02 boundary 100x100 fail: " << a2 << " " << a3 << "\n";
            std::exit(1);
        }
    }
}

// ============================================================
// Code03 独立实现 A：枚举 8^k 条路径（小 k 用）
// ============================================================
static double bruteKnight(int n, int k, int row, int col) {
    static const int dx[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
    static const int dy[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    long long stay = 0;
    std::function<void(int, int, int)> dfs = [&](int i, int j, int left) {
        if (i < 0 || i >= n || j < 0 || j >= n) {
            return;
        }
        if (left == 0) {
            stay++;
            return;
        }
        for (int d = 0; d < 8; d++) {
            dfs(i + dx[d], j + dy[d], left - 1);
        }
    };
    dfs(row, col, k);
    return (double)stay / std::pow(8.0, k);
}

// ============================================================
// Code03 独立实现 B：正向迭代 DP（大 k 用）
// ============================================================
static double forwardKnight(int n, int k, int row, int col) {
    static const int dx[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
    static const int dy[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    std::vector<std::vector<double>> cur(n, std::vector<double>(n, 0.0));
    cur[row][col] = 1.0;
    for (int step = 0; step < k; step++) {
        std::vector<std::vector<double>> nxt(n, std::vector<double>(n, 0.0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (cur[i][j] == 0.0) {
                    continue;
                }
                for (int d = 0; d < 8; d++) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (ni >= 0 && ni < n && nj >= 0 && nj < n) {
                        nxt[ni][nj] += cur[i][j] / 8.0;
                    }
                }
            }
        }
        cur.swap(nxt);
    }
    double sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            sum += cur[i][j];
        }
    }
    return sum;
}

static void testCode03() {
    // 1) LeetCode 官方样例
    {
        double a = Code03_KnightProbabilityInChessboard::knightProbability(3, 2, 0, 0);
        if (std::fabs(a - 0.0625) > 1e-12) {
            std::cout << "Code03 case1 fail: " << a << "\n";
            std::exit(1);
        }
        double b = Code03_KnightProbabilityInChessboard::knightProbability(1, 0, 0, 0);
        if (std::fabs(b - 1.0) > 1e-12) {
            std::cout << "Code03 case2 fail: " << b << "\n";
            std::exit(1);
        }
        double c = Code03_KnightProbabilityInChessboard::knightProbability(1, 1, 0, 0);
        if (std::fabs(c - 0.0) > 1e-12) {
            std::cout << "Code03 case3 fail: " << c << "\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍：记忆化 vs 枚举 8^k
    for (int t = 0; t < 120; t++) {
        int n = randInt(1, 5);
        int k = randInt(0, 5);
        int row = randInt(0, n - 1), col = randInt(0, n - 1);
        double a = Code03_KnightProbabilityInChessboard::knightProbability(n, k, row, col);
        double b = bruteKnight(n, k, row, col);
        if (std::fabs(a - b) > 1e-12) {
            std::cout << "Code03 random fail: n=" << n << " k=" << k
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：n = 25、k = 100（LeetCode 上限），与正向迭代 DP 互验
    for (int t = 0; t < 5; t++) {
        int n = 25, k = 100;
        int row = randInt(0, 24), col = randInt(0, 24);
        double a = Code03_KnightProbabilityInChessboard::knightProbability(n, k, row, col);
        double b = forwardKnight(n, k, row, col);
        if (std::fabs(a - b) > 1e-12) {
            std::cout << "Code03 boundary 25x100 fail: " << a << " " << b << "\n";
            std::exit(1);
        }
        if (!(a >= 0.0 && a <= 1.0)) {
            std::cout << "Code03 boundary range fail: " << a << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：n = 8、k = 0，任何起点概率都是 1
    {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                double a = Code03_KnightProbabilityInChessboard::knightProbability(8, 0, i, j);
                if (std::fabs(a - 1.0) > 1e-12) {
                    std::cout << "Code03 boundary k=0 fail\n";
                    std::exit(1);
                }
            }
        }
    }
}

// ============================================================
// Code04 独立实现 A：DFS 枚举所有路径（小棋盘）
// ============================================================
static int brutePathsDivisible(const std::vector<std::vector<int>>& grid, int k) {
    int n = (int)grid.size(), m = (int)grid[0].size();
    long long cnt = 0;
    std::function<void(int, int, long long)> dfs = [&](int i, int j, long long s) {
        s += grid[i][j];
        if (i == n - 1 && j == m - 1) {
            if (s % k == 0) {
                cnt++;
            }
            return;
        }
        if (i + 1 < n) {
            dfs(i + 1, j, s);
        }
        if (j + 1 < m) {
            dfs(i, j + 1, s);
        }
    };
    dfs(0, 0, 0);
    return (int)(cnt % 1000000007);
}

static void testCode04() {
    // 1) LeetCode 官方样例
    {
        std::vector<std::vector<int>> g1 = {{5, 2, 4}, {3, 0, 5}, {0, 7, 2}};
        if (Code04_PathsDivisibleByK::numberOfPaths1(g1, 3) != 2 ||
            Code04_PathsDivisibleByK::numberOfPaths2(g1, 3) != 2 ||
            Code04_PathsDivisibleByK::numberOfPaths3(g1, 3) != 2) {
            std::cout << "Code04 case1 fail\n";
            std::exit(1);
        }
        std::vector<std::vector<int>> g2 = {{0, 0}};
        if (Code04_PathsDivisibleByK::numberOfPaths1(g2, 5) != 1 ||
            Code04_PathsDivisibleByK::numberOfPaths2(g2, 5) != 1 ||
            Code04_PathsDivisibleByK::numberOfPaths3(g2, 5) != 1) {
            std::cout << "Code04 case2 fail\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍：三个版本 + 暴力 DFS
    for (int t = 0; t < 300; t++) {
        int n = randInt(1, 5), m = randInt(1, 5);
        std::vector<std::vector<int>> grid(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                grid[i][j] = randInt(0, 9);
            }
        }
        int k = randInt(1, 8);
        int want = brutePathsDivisible(grid, k);
        int a1 = Code04_PathsDivisibleByK::numberOfPaths1(grid, k);
        int a2 = Code04_PathsDivisibleByK::numberOfPaths2(grid, k);
        int a3 = Code04_PathsDivisibleByK::numberOfPaths3(grid, k);
        if (a1 != want || a2 != want || a3 != want) {
            std::cout << "Code04 random fail: n=" << n << " m=" << m << " k=" << k
                      << " got=" << a1 << "," << a2 << "," << a3
                      << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：200 x 100 全 1，任意路径都经过 299 个格子，和恒为 299
    //    299 = 13 * 23，k = 13 时答案应为 C(298,199) mod 1e9+7；k = 2 时应为 0
    {
        const long long MOD = 1000000007;
        int n = 200, m = 100;
        std::vector<std::vector<int>> grid(n, std::vector<int>(m, 1));
        int a3 = Code04_PathsDivisibleByK::numberOfPaths3(grid, 13);
        // 独立算 C(298,199) mod MOD
        std::vector<long long> fact(400), invfact(400);
        fact[0] = 1;
        for (int i = 1; i < 400; i++) {
            fact[i] = fact[i - 1] * i % MOD;
        }
        invfact[399] = modPow(fact[399], MOD - 2, MOD);
        for (int i = 399; i > 0; i--) {
            invfact[i - 1] = invfact[i] * i % MOD;
        }
        auto comb = [&](int N, int R) -> long long {
            if (R < 0 || R > N) {
                return 0;
            }
            return fact[N] * invfact[R] % MOD * invfact[N - R] % MOD;
        };
        long long want = comb(298, 199);
        if ((long long)a3 != want) {
            std::cout << "Code04 boundary all-ones fail: " << a3 << " want " << want << "\n";
            std::exit(1);
        }
        int a2 = Code04_PathsDivisibleByK::numberOfPaths2(grid, 13);
        if ((long long)a2 != want) {
            std::cout << "Code04 boundary all-ones (2) fail: " << a2 << "\n";
            std::exit(1);
        }
        if (Code04_PathsDivisibleByK::numberOfPaths3(grid, 2) != 0) {
            std::cout << "Code04 boundary k=2 fail\n";
            std::exit(1);
        }
    }
    // 4) 边界：1 x 500 单行，只有一条路径，验证和能否被 k 整除
    {
        int m = 500;
        std::vector<std::vector<int>> grid(1, std::vector<int>(m, 2));
        // 和 = 1000，k = 8 -> 1000 % 8 == 0 -> 1；k = 7 -> 0
        if (Code04_PathsDivisibleByK::numberOfPaths3(grid, 8) != 1 ||
            Code04_PathsDivisibleByK::numberOfPaths1(grid, 8) != 1 ||
            Code04_PathsDivisibleByK::numberOfPaths3(grid, 7) != 0) {
            std::cout << "Code04 boundary 1x500 fail\n";
            std::exit(1);
        }
    }
}

// ============================================================
// Code05 独立实现：穷举 s1 的全部扰乱串（小长度）
// ============================================================
static std::set<std::string> allScrambles(const std::string& s, int l, int r) {
    std::set<std::string> res;
    if (l == r) {
        res.insert(std::string(1, s[l]));
        return res;
    }
    for (int k = l; k < r; k++) {
        std::set<std::string> left = allScrambles(s, l, k);
        std::set<std::string> right = allScrambles(s, k + 1, r);
        for (const std::string& x : left) {
            for (const std::string& y : right) {
                res.insert(x + y);
                res.insert(y + x);
            }
        }
    }
    return res;
}

static bool isScrambleByEnum(const std::string& s1, const std::string& s2) {
    if (s1.size() != s2.size()) {
        return false;
    }
    if (s1.empty()) {
        return true;
    }
    std::set<std::string> all = allScrambles(s1, 0, (int)s1.size() - 1);
    return all.count(s2) > 0;
}

// 按定义随机扰乱一个串
static std::string randomScramble(const std::string& s) {
    if (s.size() <= 1) {
        return s;
    }
    int cut = randInt(1, (int)s.size() - 1);
    std::string x = randomScramble(s.substr(0, cut));
    std::string y = randomScramble(s.substr(cut));
    return randInt(0, 1) ? x + y : y + x;
}

static void testCode05() {
    // 1) LeetCode 官方样例
    {
        if (!Code05_ScrambleString::isScramble1("great", "rgeat") ||
            !Code05_ScrambleString::isScramble2("great", "rgeat") ||
            !Code05_ScrambleString::isScramble3("great", "rgeat") ||
            !Code05_ScrambleString::isScramble4("great", "rgeat")) {
            std::cout << "Code05 case1 fail\n";
            std::exit(1);
        }
        if (Code05_ScrambleString::isScramble1("abcde", "caebd") ||
            Code05_ScrambleString::isScramble2("abcde", "caebd") ||
            Code05_ScrambleString::isScramble3("abcde", "caebd") ||
            Code05_ScrambleString::isScramble4("abcde", "caebd")) {
            std::cout << "Code05 case2 fail\n";
            std::exit(1);
        }
        if (!Code05_ScrambleString::isScramble4("a", "a") ||
            Code05_ScrambleString::isScramble4("a", "b")) {
            std::cout << "Code05 case3 fail\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍：四个版本 vs 穷举全部扰乱串
    for (int t = 0; t < 200; t++) {
        int n = randInt(1, 7);
        std::string s1(n, 'a');
        for (int i = 0; i < n; i++) {
            s1[i] = (char)('a' + randInt(0, 2));
        }
        std::string s2 = s1;
        std::shuffle(s2.begin(), s2.end(), rng);
        bool want = isScrambleByEnum(s1, s2);
        bool b1 = Code05_ScrambleString::isScramble1(s1, s2);
        bool b2 = Code05_ScrambleString::isScramble2(s1, s2);
        bool b3 = Code05_ScrambleString::isScramble3(s1, s2);
        bool b4 = Code05_ScrambleString::isScramble4(s1, s2);
        if (b1 != want || b2 != want || b3 != want || b4 != want) {
            std::cout << "Code05 random fail: " << s1 << " -> " << s2
                      << " got=" << b1 << b2 << b3 << b4 << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 3) 随机扰乱出来的串，一定为 true（含重复字符）
    for (int t = 0; t < 100; t++) {
        int n = randInt(2, 7);
        std::string s1(n, 'a');
        for (int i = 0; i < n; i++) {
            s1[i] = (char)('a' + randInt(0, 2));
        }
        std::string s2 = randomScramble(s1);
        if (!Code05_ScrambleString::isScramble1(s1, s2) ||
            !Code05_ScrambleString::isScramble2(s1, s2) ||
            !Code05_ScrambleString::isScramble3(s1, s2) ||
            !Code05_ScrambleString::isScramble4(s1, s2)) {
            std::cout << "Code05 scramble fail: " << s1 << " -> " << s2 << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：长度 30（LeetCode 上限），随机扰乱 + 字符集不同的反例
    for (int t = 0; t < 20; t++) {
        int n = 30;
        std::string s1(n, 'a');
        for (int i = 0; i < n; i++) {
            s1[i] = (char)('a' + randInt(0, 3));
        }
        std::string s2 = randomScramble(s1);
        bool b3 = Code05_ScrambleString::isScramble3(s1, s2);
        bool b4 = Code05_ScrambleString::isScramble4(s1, s2);
        if (!b3 || !b4) {
            std::cout << "Code05 boundary n=30 fail: " << s1 << " -> " << s2 << "\n";
            std::exit(1);
        }
        // 造一个字符数量不同的串，必然 false
        std::string bad = s1;
        bad[0] = (char)('a' + ((bad[0] - 'a' + 1) % 4));
        if (Code05_ScrambleString::isScramble3(s1, bad) ||
            Code05_ScrambleString::isScramble4(s1, bad)) {
            std::cout << "Code05 boundary mismatch fail\n";
            std::exit(1);
        }
    }
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    std::cout << "all pass\n";
    return 0;
}