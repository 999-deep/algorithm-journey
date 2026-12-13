// ============================================================
// 第 042 集【必备】对数器打表找规律的技巧  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   期望输出 all pass
// ------------------------------------------------------------
// 覆盖：
//   Code01 买苹果最少袋子  —— 暴力递归 vs 规律 vs 独立 O(1) 求解 vs 自底向上 dp
//   Code02 吃草游戏        —— 博弈递归 vs 规律 vs 自底向上博弈 dp（到 2e6）
//   Code03 连续正整数和    —— 暴力枚举 vs 位运算规律 vs 独立「按长度」枚举
//   Code04 红回文好串      —— 3^n 暴力 vs 剪枝 dfs vs 规律，n 到 1e9 的模运算
// ============================================================
#define NO_MAIN
#include "Code01_AppleMinBags1.cpp"
#include "Code01_AppleMinBags2.cpp"
#include "Code02_EatGrass.cpp"
#include "Code03_IsSumOfConsecutiveNumbers.cpp"
#include "Code04_RedPalindromeGoodStrings.cpp"

#include <random>

static mt19937_64 rng(20261211ull);

// ============================================================
// 一、Code01：买苹果最少袋子
// ============================================================

// 独立实现 A：自底向上 dp，dp[i] = 装满 i 个苹果的最少袋子数
static vector<int> bagsDP(int n) {
    const int INF = 1e9;
    vector<int> dp(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        if (i >= 6 && dp[i - 6] != INF) dp[i] = min(dp[i], dp[i - 6] + 1);
        if (i >= 8 && dp[i - 8] != INF) dp[i] = min(dp[i], dp[i - 8] + 1);
    }
    return dp;
}

// 独立实现 B：O(1) 闭式求解，不依赖任何规律
// 设装 8 个的袋子有 b 个，则剩余 apple-8b 必须被 6 整除，
// 总袋数 = b + (apple-8b)/6 = apple/6 - b/3，所以「b 越大越好」。
// 约束 8b ≡ apple (mod 6) 把 b 限制在一个 mod 3 的同余类里，
// 因此在 apple/8 附近往下找最多 3 个数就够了。
static long long bagsClosedForm(long long apple) {
    if (apple < 0) return -1;
    const long long INF = LLONG_MAX;
    long long best = INF;
    long long top = apple / 8;
    for (long long r = 0; r < 3; r++) {
        long long b = top;
        while (b >= 0 && b % 3 != r) b--;
        if (b < 0) continue;
        long long rest = apple - 8 * b;
        if (rest < 0 || rest % 6 != 0) continue;
        best = min(best, b + rest / 6);
    }
    return best == INF ? -1 : best;
}

static bool runCode01() {
    // 1) 暴力递归 vs 规律，0..130
    //    递归是 T(n)=T(n-6)+T(n-8) 的指数级，130 是能秒过的上限
    for (int apple = 0; apple <= 130; apple++) {
        int a = Code01_AppleMinBags1::bags1(apple);
        int b = Code01_AppleMinBags2::bags2(apple);
        int c = Code01_AppleMinBags1::bags2(apple);
        if (a != b || b != c) {
            cout << "FAIL c1 brute/pattern apple=" << apple << " bags1=" << a
                 << " bags2=" << b << " bags2(dup)=" << c << "\n";
            return false;
        }
        long long d = bagsClosedForm(apple);
        if (d != a) {
            cout << "FAIL c1 closed-form apple=" << apple << " bags1=" << a
                 << " closed=" << d << "\n";
            return false;
        }
    }

    // 2) 规律 vs 独立 dp，0..20000（dp 是另一种完全不同的写法）
    {
        const int N = 20000;
        vector<int> dp = bagsDP(N);
        for (int apple = 0; apple <= N; apple++) {
            int expect = (dp[apple] >= 1000000000) ? -1 : dp[apple];
            int got = Code01_AppleMinBags2::bags2(apple);
            if (got != expect) {
                cout << "FAIL c1 dp apple=" << apple << " got " << got << " expect "
                     << expect << "\n";
                return false;
            }
        }
    }

    // 3) 大边界：规律 vs 闭式解，覆盖 18 附近的每个值 + 随机大数
    for (int apple = 0; apple <= 3000; apple++) {
        long long expect = bagsClosedForm(apple);
        int got = Code01_AppleMinBags2::bags2(apple);
        if (expect != got) {
            cout << "FAIL c1 big apple=" << apple << " got " << got << " closed " << expect
                 << "\n";
            return false;
        }
    }
    // 18 是规律分段点，逐个检查两侧
    for (int apple = 10; apple <= 30; apple++) {
        long long expect = bagsClosedForm(apple);
        if (expect != Code01_AppleMinBags2::bags2(apple)) {
            cout << "FAIL c1 boundary apple=" << apple << "\n";
            return false;
        }
    }
    // 随机大数（直到 int 上限附近）
    for (int it = 0; it < 20000; it++) {
        int apple = (int) (rng() % 2147483000ull);
        long long expect = bagsClosedForm(apple);
        int got = Code01_AppleMinBags2::bags2(apple);
        if (expect != got) {
            cout << "FAIL c1 rand apple=" << apple << " got " << got << " closed " << expect
                 << "\n";
            return false;
        }
    }
    // 显式大边界
    {
        long long cases[] = {17, 18, 19, 20, 21, 22, 23, 24, 100,
                             999999999, 1000000000, 2147483646, 2147483647};
        for (long long apple : cases) {
            long long expect = bagsClosedForm(apple);
            int got = Code01_AppleMinBags2::bags2((int) apple);
            if (expect != got) {
                cout << "FAIL c1 edge apple=" << apple << " got " << got << " closed "
                     << expect << "\n";
                return false;
            }
        }
    }
    return true;
}

// ============================================================
// 二、Code02：吃草游戏
// ============================================================

// 独立实现：自底向上博弈 dp，win[i] = 轮到当前选手时还剩 i 份草会不会赢
static vector<char> grassDP(int n) {
    vector<char> win(n + 1, 0);
    win[0] = 0;  // 没有草可吃 == 上一手刚吃完，轮到我时我输了
    for (int i = 1; i <= n; i++) {
        for (long long p = 1; p <= i; p *= 4) {
            if (!win[i - (int) p]) {
                win[i] = 1;
                break;
            }
        }
    }
    return win;
}

static bool runCode02() {
    // 1) 博弈递归 vs 规律，0..60（递归同样是指数级，靠早返回剪枝）
    for (int n = 0; n <= 60; n++) {
        string a = Code02_EatGrass::win1(n);
        string b = Code02_EatGrass::win2(n);
        if (a != b) {
            cout << "FAIL c2 n=" << n << " win1=" << a << " win2=" << b << "\n";
            return false;
        }
    }

    // 2) 规律 vs 独立博弈 dp，0..2000000
    {
        const int N = 2000000;
        vector<char> win = grassDP(N);
        for (int n = 0; n <= N; n++) {
            string expect = win[n] ? "A" : "B";
            string got = Code02_EatGrass::win2(n);
            if (got != expect) {
                cout << "FAIL c2 dp n=" << n << " got " << got << " expect " << expect
                     << "\n";
                return false;
            }
        }
    }

    // 3) 大边界：n 到 int 上限，规律不能溢出、不能取到负数下标
    {
        int cases[] = {0, 1, 2, 3, 4, 5, 6, 7, 2147483647, 2147483646, 1000000000,
                       1000000005};
        for (int n : cases) {
            string got = Code02_EatGrass::win2(n);
            string expect = (n % 5 == 0 || n % 5 == 2) ? "B" : "A";
            if (got != expect) {
                cout << "FAIL c2 edge n=" << n << " got " << got << "\n";
                return false;
            }
        }
    }
    return true;
}

// ============================================================
// 三、Code03：连续正整数和
// ============================================================

// 独立实现：枚举「长度 k」。若 num 能写成 a + (a+1) + ... + (a+k-1)，
// 则 num = k*(2a+k-1)/2，即 a = (num - k*(k-1)/2) / k，
// 只要 k*(k+1)/2 <= num 且整除、a >= 1 就成立。
static bool byLength(long long num) {
    if (num <= 2) return false;
    for (long long k = 2; k * (k + 1) / 2 <= num; k++) {
        long long t = num - k * (k - 1) / 2;
        if (t % k == 0 && t / k >= 1) {
            return true;
        }
    }
    return false;
}

static bool runCode03() {
    // 1) 双循环暴力 vs 位运算规律，1..3000
    for (int num = 1; num <= 3000; num++) {
        bool a = Code03_IsSumOfConsecutiveNumbers::is1(num);
        bool b = Code03_IsSumOfConsecutiveNumbers::is2(num);
        bool c = byLength(num);
        if (a != b || b != c) {
            cout << "FAIL c3 num=" << num << " is1=" << a << " is2=" << b
                 << " byLength=" << c << "\n";
            return false;
        }
    }

    // 2) 边界：0、1、2、2 的幂、2 的幂 -1 / +1
    for (int e = 0; e <= 30; e++) {
        long long p = 1LL << e;
        if (Code03_IsSumOfConsecutiveNumbers::is2((int) p) != byLength(p)) {
            cout << "FAIL c3 power of two 2^" << e << "\n";
            return false;
        }
        if (p - 1 > 0 && Code03_IsSumOfConsecutiveNumbers::is2((int) (p - 1)) != byLength(p - 1)) {
            cout << "FAIL c3 2^" << e << "-1\n";
            return false;
        }
        if (p + 1 <= 2147483647LL &&
            Code03_IsSumOfConsecutiveNumbers::is2((int) (p + 1)) != byLength(p + 1)) {
            cout << "FAIL c3 2^" << e << "+1\n";
            return false;
        }
    }
    if (Code03_IsSumOfConsecutiveNumbers::is2(0) != byLength(0)) {
        cout << "FAIL c3 num=0\n";
        return false;
    }

    // 3) 大边界：随机 1..1e9 抽查（byLength 是 O(sqrt(num)) 的独立实现）
    for (int it = 0; it < 200; it++) {
        long long num = (long long) (rng() % 1000000000ull) + 1;
        bool got = Code03_IsSumOfConsecutiveNumbers::is2((int) num);
        bool expect = byLength(num);
        if (got != expect) {
            cout << "FAIL c3 rand num=" << num << " got " << got << " expect " << expect
                 << "\n";
            return false;
        }
    }
    // int 上限附近
    {
        long long cases[] = {2147483647LL, 2147483646LL, 1073741824LL, 1073741823LL,
                             999999999LL, 1000000000LL};
        for (long long num : cases) {
            bool got = Code03_IsSumOfConsecutiveNumbers::is2((int) num);
            bool expect = byLength(num);
            if (got != expect) {
                cout << "FAIL c3 edge num=" << num << " got " << got << " expect " << expect
                     << "\n";
                return false;
            }
        }
    }
    return true;
}

// ============================================================
// 四、Code04：红回文好串
// ============================================================

// 独立实现：一边构造一边数「以新字符结尾、长度 >= 2 的回文子串」，
// 总数超过 1 立刻剪枝。只在叶子检查 cnt == 1。
static int palSuffix(const string& s, int i) {
    int cnt = 0;
    for (int l = 0; l < i; l++) {
        int a = l, b = i;
        bool ok = true;
        while (a < b) {
            if (s[a] != s[b]) {
                ok = false;
                break;
            }
            a++;
            b--;
        }
        if (ok) cnt++;
    }
    return cnt;
}

static long long dfsGood(string& s, int n, int cnt) {
    if ((int) s.size() == n) {
        return cnt == 1 ? 1 : 0;
    }
    long long ans = 0;
    for (char c : {'r', 'e', 'd'}) {
        s.push_back(c);
        int add = palSuffix(s, (int) s.size() - 1);
        if (cnt + add <= 1) {
            ans += dfsGood(s, n, cnt + add);
        }
        s.pop_back();
    }
    return ans;
}

static long long num3(int n) {
    if (n <= 0) return 0;
    string s;
    s.reserve(n);
    return dfsGood(s, n, 0);
}

static bool runCode04() {
    // 1) 3^n 暴力 vs 规律，1..11
    for (int n = 1; n <= 11; n++) {
        int a = Code04_RedPalindromeGoodStrings::num1(n);
        int b = Code04_RedPalindromeGoodStrings::num2(n);
        if (a != b) {
            cout << "FAIL c4 brute n=" << n << " num1=" << a << " num2=" << b << "\n";
            return false;
        }
    }

    // 2) 剪枝 dfs（独立实现）再往后推几层：n = 12..18
    for (int n = 12; n <= 18; n++) {
        long long a = num3(n);
        int b = Code04_RedPalindromeGoodStrings::num2(n);
        if (a != b) {
            cout << "FAIL c4 dfs n=" << n << " dfs=" << a << " num2=" << b << "\n";
            return false;
        }
    }
    // 小 n 也和剪枝 dfs 对一遍
    for (int n = 1; n <= 11; n++) {
        long long a = num3(n);
        int b = Code04_RedPalindromeGoodStrings::num2(n);
        if (a != b) {
            cout << "FAIL c4 dfs-small n=" << n << " dfs=" << a << " num2=" << b << "\n";
            return false;
        }
    }
    // 题面给的样例
    if (Code04_RedPalindromeGoodStrings::num2(1) != 0) {
        cout << "FAIL c4 sample n=1\n";
        return false;
    }
    if (Code04_RedPalindromeGoodStrings::num2(2) != 3) {
        cout << "FAIL c4 sample n=2\n";
        return false;
    }
    if (Code04_RedPalindromeGoodStrings::num2(3) != 18) {
        cout << "FAIL c4 sample n=3\n";
        return false;
    }

    // 3) 大边界：n 到 1e9，检查取模与 long long 溢出
    const long long MOD = 1000000007LL;
    {
        int cases[] = {4, 5, 100, 1000000, 1000000000};
        for (int n : cases) {
            long long expect = (6LL * (n + 1LL)) % MOD;
            int got = Code04_RedPalindromeGoodStrings::num2(n);
            if (got != (int) expect) {
                cout << "FAIL c4 big n=" << n << " got " << got << " expect " << expect
                     << "\n";
                return false;
            }
        }
    }
    // 连续 10 万个 n，答案必须每步 +6（模意义下），且和 6*(n+1) 一致
    {
        int prev = Code04_RedPalindromeGoodStrings::num2(4);
        for (int n = 5; n <= 100004; n++) {
            int cur = Code04_RedPalindromeGoodStrings::num2(n);
            long long expect = (6LL * (n + 1LL)) % MOD;
            if (cur != (int) expect) {
                cout << "FAIL c4 sweep n=" << n << " got " << cur << " expect " << expect
                     << "\n";
                return false;
            }
            int diff = (int) (((long long) cur - prev + MOD) % MOD);
            if (diff != 6) {
                cout << "FAIL c4 step n=" << n << " diff=" << diff << "\n";
                return false;
            }
            prev = cur;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);

    if (!runCode01()) return 1;
    cout << "Code01 ok\n";
    if (!runCode02()) return 1;
    cout << "Code02 ok\n";
    if (!runCode03()) return 1;
    cout << "Code03 ok\n";
    if (!runCode04()) return 1;
    cout << "Code04 ok\n";

    cout << "all pass\n";
    return 0;
}