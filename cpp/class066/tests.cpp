// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   （必须打印 all pass）
// ============================================================
#define NO_MAIN
#include "Code01_FibonacciNumber.cpp"
#include "Code02_MinimumCostForTickets.cpp"
#include "Code03_DecodeWays.cpp"
#include "Code04_DecodeWaysII.cpp"
#include "Code05_UglyNumberII.cpp"
#include "Code06_LongestValidParentheses.cpp"
#include "Code07_UniqueSubstringsWraparoundString.cpp"
#include "Code08_DistinctSubsequencesII.cpp"

#include <random>
#include <set>

static mt19937 rng(20261211);

static int rnd(int l, int r) {
    return (int)(rng() % (unsigned)(r - l + 1)) + l;
}

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL: " << what << '\n';
        exit(1);
    }
}

// ------------------------------------------------------------
// Code01 斐波那契数
// 暴力 f1 对拍记忆化 / dp / 空间压缩，另查大边界
// ------------------------------------------------------------
static void testFib() {
    for (int n = 0; n <= 25; n++) {
        int b = Code01_FibonacciNumber::fib1(n);
        check(Code01_FibonacciNumber::fib2(n) == b, "fib2 n=" + to_string(n));
        check(Code01_FibonacciNumber::fib3(n) == b, "fib3 n=" + to_string(n));
        check(Code01_FibonacciNumber::fib4(n) == b, "fib4 n=" + to_string(n));
    }
    // 题目上限 n = 30
    check(Code01_FibonacciNumber::fib4(30) == 832040, "fib4(30)");
    // int 范围内的大值：F(45) = 1134903170，F(46) 已超 int
    check(Code01_FibonacciNumber::fib3(45) == 1134903170, "fib3(45)");
    check(Code01_FibonacciNumber::fib4(45) == 1134903170, "fib4(45)");
    cout << "Code01 ok\n";
}

// ------------------------------------------------------------
// Code02 最低票价
// 暴力 f1 对拍记忆化 / 严格位置依赖 dp，另查给定样例与全年边界
// ------------------------------------------------------------
static void testTickets() {
    // 暴力 f1 无记忆化，规模控制在 n<=10、数百组，保证跑得快
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 10);
        set<int> used;
        while ((int)used.size() < n) {
            used.insert(rnd(1, 30));
        }
        vector<int> days(used.begin(), used.end());
        vector<int> costs = { rnd(1, 1000), rnd(1, 1000), rnd(1, 1000) };
        int b = Code02_MinimumCostForTickets::mincostTickets1(days, costs);
        check(Code02_MinimumCostForTickets::mincostTickets2(days, costs) == b,
              "tickets2 t=" + to_string(t));
        check(Code02_MinimumCostForTickets::mincostTickets3(days, costs) == b,
              "tickets3 t=" + to_string(t));
    }
    // LeetCode 样例：days=[1,4,6,7,8,20], costs=[2,7,15] -> 11
    vector<int> d1 = { 1, 4, 6, 7, 8, 20 };
    vector<int> c1 = { 2, 7, 15 };
    check(Code02_MinimumCostForTickets::mincostTickets1(d1, c1) == 11, "tickets sample1");
    check(Code02_MinimumCostForTickets::mincostTickets3(d1, c1) == 11, "tickets sample1 dp");
    // 边界：全年 365 天都要出行
    // 注意：暴力 f1 是纯递归（无记忆化），365 天会 3^365 爆炸，这里只让记忆化版与 dp 版互拍
    vector<int> d2;
    for (int i = 1; i <= 365; i++) {
        d2.push_back(i);
    }
    vector<int> c2 = { 1000, 1000, 1000 };
    int r2 = Code02_MinimumCostForTickets::mincostTickets2(d2, c2);
    int r3 = Code02_MinimumCostForTickets::mincostTickets3(d2, c2);
    check(r2 == r3, "tickets 365: " + to_string(r2) + " " + to_string(r3));
    // 全 365 天、30 天票最便宜时应该是 13 * 1000（前 12 张覆盖 360 天，剩 5 天一张 30 天票）
    vector<int> c3 = { 5000, 5000, 1000 };
    check(Code02_MinimumCostForTickets::mincostTickets3(d2, c3) == 13 * 1000, "tickets 365 cheap30");
    cout << "Code02 ok\n";
}

// ------------------------------------------------------------
// Code03 解码方法
// 暴力 f1 对拍其余三版，随机串含前导 0
// ------------------------------------------------------------
static void testDecodeWays() {
    for (int t = 0; t < 4000; t++) {
        int n = rnd(1, 10);
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back((char)('0' + rnd(0, 9)));
        }
        int b = Code03_DecodeWays::numDecodings1(s);
        check(Code03_DecodeWays::numDecodings2(s) == b, "decode2 s=" + s);
        check(Code03_DecodeWays::numDecodings3(s) == b, "decode3 s=" + s);
        check(Code03_DecodeWays::numDecodings4(s) == b, "decode4 s=" + s);
    }
    check(Code03_DecodeWays::numDecodings1("12") == 2, "decode 12");
    check(Code03_DecodeWays::numDecodings1("226") == 3, "decode 226");
    check(Code03_DecodeWays::numDecodings3("06") == 0, "decode 06");
    check(Code03_DecodeWays::numDecodings3("10") == 1, "decode 10");
    check(Code03_DecodeWays::numDecodings3("1") == 1, "decode 1");
    // 长度 30 全 '1'：答案 = Fib(31) = 1346269，仍在 int 内
    string big(30, '1');
    check(Code03_DecodeWays::numDecodings3(big) == 1346269, "decode 30 ones");
    check(Code03_DecodeWays::numDecodings4(big) == 1346269, "decode 30 ones compressed");
    cout << "Code03 ok\n";
}

// ------------------------------------------------------------
// Code04 解码方法 II
// 小数据用无取模暴力对拍；中等长度三版互拍；10^5 边界互拍
// ------------------------------------------------------------
static void testDecodeWaysII() {
    const long long MOD = 1000000007LL;
    string dict = "0123456789*";
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 6);
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back(dict[rnd(0, 10)]);
        }
        long long b = Code04_DecodeWaysII::numDecodings1(s) % MOD;
        check(Code04_DecodeWaysII::numDecodings2(s) == (int)b, "decodeII2 s=" + s);
        check(Code04_DecodeWaysII::numDecodings3(s) == (int)b, "decodeII3 s=" + s);
        check(Code04_DecodeWaysII::numDecodings4(s) == (int)b, "decodeII4 s=" + s);
    }
    check(Code04_DecodeWaysII::numDecodings3("*") == 9, "decodeII *");
    check(Code04_DecodeWaysII::numDecodings3("1*") == 18, "decodeII 1*");
    check(Code04_DecodeWaysII::numDecodings3("2*") == 15, "decodeII 2*");
    check(Code04_DecodeWaysII::numDecodings3("**") == 96, "decodeII **");
    check(Code04_DecodeWaysII::numDecodings3("0") == 0, "decodeII 0");
    check(Code04_DecodeWaysII::numDecodings3("06") == 0, "decodeII 06");
    // 中等长度互拍（含大量 '*'）
    for (int t = 0; t < 500; t++) {
        int n = rnd(10, 50);
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back(dict[rnd(0, 10)]);
        }
        int a = Code04_DecodeWaysII::numDecodings2(s);
        int b = Code04_DecodeWaysII::numDecodings3(s);
        int c = Code04_DecodeWaysII::numDecodings4(s);
        check(a == b && b == c, "decodeII mid s=" + s);
    }
    // 边界：10^5 个 '*'
    string huge(100000, '*');
    int h3 = Code04_DecodeWaysII::numDecodings3(huge);
    int h4 = Code04_DecodeWaysII::numDecodings4(huge);
    check(h3 == h4, "decodeII huge ***");
    // 10^5 个 '1'
    string ones(100000, '1');
    check(Code04_DecodeWaysII::numDecodings3(ones) == Code04_DecodeWaysII::numDecodings4(ones),
          "decodeII huge 111");
    cout << "Code04 ok\n";
}

// ------------------------------------------------------------
// Code05 丑数 II
// 暴力判丑数生成前若干个，再查已知值
// ------------------------------------------------------------
static bool isUgly(int x) {
    if (x <= 0) return false;
    while (x % 2 == 0) x /= 2;
    while (x % 3 == 0) x /= 3;
    while (x % 5 == 0) x /= 5;
    return x == 1;
}

static void testUgly() {
    vector<int> first;
    for (int x = 1; (int)first.size() < 60; x++) {
        if (isUgly(x)) first.push_back(x);
    }
    for (int n = 1; n <= 60; n++) {
        check(Code05_UglyNumberII::nthUglyNumber(n) == first[n - 1], "ugly n=" + to_string(n));
    }
    // LeetCode 边界 n = 1690
    check(Code05_UglyNumberII::nthUglyNumber(1690) == 2123366400, "ugly 1690");
    cout << "Code05 ok\n";
}

// ------------------------------------------------------------
// Code06 最长有效括号
// O(n^2) 暴力对拍；另用栈解法交叉验证 10^5 边界
// ------------------------------------------------------------
static int bfLvp(const string& s) {
    int n = (int)s.size();
    int best = 0;
    for (int i = 0; i < n; i++) {
        int bal = 0;
        bool ok = true;
        for (int j = i; j < n; j++) {
            bal += (s[j] == '(' ? 1 : -1);
            if (bal < 0) {
                ok = false;
                break;
            }
            if (ok && bal == 0) {
                best = max(best, j - i + 1);
            }
        }
    }
    return best;
}

static int stackLvp(const string& s) {
    vector<int> st;
    st.push_back(-1);
    int best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            st.push_back(i);
        } else {
            st.pop_back();
            if (st.empty()) {
                st.push_back(i);
            } else {
                best = max(best, i - st.back());
            }
        }
    }
    return best;
}

static void testLvp() {
    for (int t = 0; t < 4000; t++) {
        int n = rnd(0, 14);
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back(rnd(0, 1) ? '(' : ')');
        }
        int b = bfLvp(s);
        check(Code06_LongestValidParentheses::longestValidParentheses(s) == b, "lvp s=" + s);
    }
    check(Code06_LongestValidParentheses::longestValidParentheses("(()") == 2, "lvp (()");
    check(Code06_LongestValidParentheses::longestValidParentheses(")()())") == 4, "lvp )()())");
    check(Code06_LongestValidParentheses::longestValidParentheses("") == 0, "lvp empty");
    check(Code06_LongestValidParentheses::longestValidParentheses("()(()") == 2, "lvp ()(()");
    // 边界：10^5 长度，与栈解法互拍
    string a;
    a.reserve(100000);
    for (int i = 0; i < 50000; i++) a += "()";
    check(Code06_LongestValidParentheses::longestValidParentheses(a) == 100000, "lvp huge even");
    check(stackLvp(a) == 100000, "lvp stack huge even");
    string b(100000, '(');
    check(Code06_LongestValidParentheses::longestValidParentheses(b) == 0, "lvp huge all(");
    string c;
    for (int i = 0; i < 100000; i++) c.push_back(rnd(0, 1) ? '(' : ')');
    check(Code06_LongestValidParentheses::longestValidParentheses(c) == stackLvp(c), "lvp huge random");
    cout << "Code06 ok\n";
}

// ------------------------------------------------------------
// Code07 环绕字符串中唯一的子字符串
// 暴力枚举子串判环；10^5 用 O(26n) 独立实现交叉验证
// ------------------------------------------------------------
static int bfWrap(const string& s) {
    int n = (int)s.size();
    set<string> st;
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            bool ok = true;
            for (int k = i; k < j; k++) {
                int d = (s[k + 1] - s[k] + 26) % 26;
                if (d != 1) {
                    ok = false;
                    break;
                }
            }
            if (ok) st.insert(s.substr(i, j - i + 1));
        }
    }
    return (int)st.size();
}

// 独立实现：正向算「从 i 出发能延伸多长」，再按起始字母取最大长度。
// 与 Code07 的「反向 len + dp 取 max」不是同一套推导，可交叉验证。
static int altWrap(const string& s) {
    int n = (int)s.size();
    vector<int> fwd(n, 1);
    for (int i = n - 2; i >= 0; i--) {
        int d = (s[i + 1] - s[i] + 26) % 26;
        fwd[i] = (d == 1) ? fwd[i + 1] + 1 : 1;
    }
    int best[26] = { 0 };
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        best[c] = max(best[c], fwd[i]);
    }
    int ans = 0;
    for (int c = 0; c < 26; c++) ans += best[c];
    return ans;
}

static void testWrap() {
    string dict = "abcxyz";
    for (int t = 0; t < 4000; t++) {
        int n = rnd(1, 9);
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back(dict[rnd(0, 5)]);
        }
        check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString(s) == bfWrap(s),
              "wrap s=" + s);
    }
    check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString("a") == 1, "wrap a");
    check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString("cac") == 2, "wrap cac");
    check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString("zab") == 6, "wrap zab");
    check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString("aab") == 3, "wrap aab");
    // 边界：10^5 长度，连续循环串与独立实现互拍
    string cyc;
    for (int i = 0; i < 100000; i++) cyc.push_back((char)('a' + i % 26));
    check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString(cyc) == altWrap(cyc),
          "wrap huge cycle");
    // 随机 10^5 长度
    string rnds;
    for (int i = 0; i < 100000; i++) rnds.push_back((char)('a' + rnd(0, 25)));
    check(Code07_UniqueSubstringsWraparoundString::findSubstringInWraproundString(rnds) == altWrap(rnds),
          "wrap huge random");
    cout << "Code07 ok\n";
}

// ------------------------------------------------------------
// Code08 不同的子序列 II
// 枚举全部子序列对拍；10^5 用「dp[i] = 2dp[i-1] - dp[last-1]」独立实现交叉验证
// ------------------------------------------------------------
static int bfSubseq(const string& s) {
    int n = (int)s.size();
    set<string> st;
    for (int mask = 1; mask < (1 << n); mask++) {
        string t;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) t.push_back(s[i]);
        }
        st.insert(t);
    }
    return (int)st.size();
}

static int altSubseq(const string& s) {
    const long long MOD = 1000000007LL;
    int n = (int)s.size();
    vector<long long> dp(n + 1, 0);
    vector<int> last(26, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        int c = s[i - 1] - 'a';
        dp[i] = 2 * dp[i - 1] % MOD;
        if (last[c] > 0) {
            dp[i] = (dp[i] - dp[last[c] - 1] + MOD) % MOD;
        }
        last[c] = i;
    }
    return (int)((dp[n] - 1 + MOD) % MOD);
}

static void testSubseq() {
    string dict = "abc";
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 12);
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back(dict[rnd(0, 2)]);
        }
        check(Code08_DistinctSubsequencesII::distinctSubseqII(s) == bfSubseq(s), "subseq s=" + s);
    }
    check(Code08_DistinctSubsequencesII::distinctSubseqII("abc") == 7, "subseq abc");
    check(Code08_DistinctSubsequencesII::distinctSubseqII("aba") == 6, "subseq aba");
    check(Code08_DistinctSubsequencesII::distinctSubseqII("aaa") == 3, "subseq aaa");
    // 边界：10^5 长度，与独立递推互拍
    string rnds;
    for (int i = 0; i < 100000; i++) rnds.push_back((char)('a' + rnd(0, 25)));
    check(Code08_DistinctSubsequencesII::distinctSubseqII(rnds) == altSubseq(rnds), "subseq huge random");
    string same(100000, 'a');
    check(Code08_DistinctSubsequencesII::distinctSubseqII(same) == 100000, "subseq huge same");
    cout << "Code08 ok\n";
}

int main() {
    testFib();
    testTickets();
    testDecodeWays();
    testDecodeWaysII();
    testUgly();
    testLvp();
    testWrap();
    testSubseq();
    cout << "all pass\n";
    return 0;
}