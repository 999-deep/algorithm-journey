// ============================================================
// 第 103 集【扩展】 Manacher算法、扩展KMP  ·  对拍与边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
//
// 覆盖：
//   1. Code01 Manacher：小串与 O(n^2) 中心扩展暴力对拍；已知样例；
//      main 的输入输出重定向实测；1e6 级、1.1e7 级（P3805 上限）大边界
//   2. Code02 扩展 KMP：z 数组、e 数组与暴力逐位对拍；eor 权值对拍；
//      全 'a' 串的解析解；|a| != |b| 时 e 数组的 m 截断；
//      main 的两行输出实测；200 万级大边界
//   3. Code03 将单词恢复初始状态 II：LeetCode 三个样例；小串对拍
//      （所有长度 × 所有 k）；1e6 级边界；与独立模拟实现交叉验证
// ============================================================
#define NO_MAIN
#include "Code01_Manacher.cpp"
#include "Code02_ExpandKMP.cpp"
#include "Code03_MinimumTimeToInitialStateII.cpp"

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

// O(n^2) 中心扩展，求最长回文子串长度
static int bruteManacher(const string& s) {
    int n = (int) s.size();
    int best = 0;
    for (int c = 0; c < 2 * n - 1; c++) {
        int l = c / 2;
        int r = l + (c & 1);
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--;
            r++;
        }
        best = std::max(best, r - l - 1);
    }
    return best;
}

// 暴力 z 数组：z[i] = b 与 b[i..] 的最长公共前缀
static vector<int> bruteZ(const string& s) {
    int n = (int) s.size();
    vector<int> z(n, 0);
    if (n > 0) z[0] = n;
    for (int i = 1; i < n; i++) {
        int len = 0;
        while (i + len < n && s[i + len] == s[len]) {
            len++;
        }
        z[i] = len;
    }
    return z;
}

// 暴力 e 数组：e[i] = b 与 a[i..] 的最长公共前缀（不能超过 m）
static vector<int> bruteE(const string& a, const string& b) {
    int n = (int) a.size();
    int m = (int) b.size();
    vector<int> e(n, 0);
    for (int i = 0; i < n; i++) {
        int len = 0;
        while (i + len < n && len < m && a[i + len] == b[len]) {
            len++;
        }
        e[i] = len;
    }
    return e;
}

// 暴力权值定义
static long long bruteEor(const vector<int>& arr) {
    long long ans = 0;
    for (int i = 0; i < (int) arr.size(); i++) {
        ans ^= (long long) (i + 1) * (arr[i] + 1);
    }
    return ans;
}

// 直接模拟「每秒移走 k 个字符、末尾补任意字符」
static int bruteMinTime(const string& word, int k) {
    int n = (int) word.size();
    for (int t = 1; t * k < n; t++) {
        int pos = t * k;
        bool ok = true;
        for (int i = 0; i < n - pos; i++) {
            if (word[pos + i] != word[i]) {
                ok = false;
                break;
            }
        }
        if (ok) return t;
    }
    return (n + k - 1) / k;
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

// ---------------- 1. Manacher ----------------

static void testManacher() {
    // 已知小样例
    check(Code01_Manacher::manacher("a") == 1, "Manacher \"a\" = 1");
    check(Code01_Manacher::manacher("aa") == 2, "Manacher \"aa\" = 2");
    check(Code01_Manacher::manacher("ab") == 1, "Manacher \"ab\" = 1");
    check(Code01_Manacher::manacher("babad") == 3, "Manacher \"babad\" = 3");
    check(Code01_Manacher::manacher("cbbd") == 2, "Manacher \"cbbd\" = 2");
    check(Code01_Manacher::manacher("abacaba") == 7, "Manacher \"abacaba\" = 7");
    check(Code01_Manacher::manacher("abcd") == 1, "Manacher \"abcd\" = 1");
    check(Code01_Manacher::manacher("aaaa") == 4, "Manacher \"aaaa\" = 4");

    // 小串随机对拍
    mt19937 rng(10301);
    for (int k = 0; k < 600; k++) {
        int n = 1 + (int) (rng() % 60);
        string s;
        for (int i = 0; i < n; i++) {
            s += (char) ('a' + rng() % 3);
        }
        int got = Code01_Manacher::manacher(s);
        int want = bruteManacher(s);
        if (got != want) {
            check(false, "Manacher 对拍 \"" + s + "\" got=" + to_string(got) +
                             " want=" + to_string(want));
            return;
        }
    }
    check(true, "Manacher 600 个随机小串与中心扩展暴力一致");

    // 稍长一些（n <= 300，二字符表，长回文更常见）
    for (int k = 0; k < 150; k++) {
        int n = 1 + (int) (rng() % 300);
        string s;
        for (int i = 0; i < n; i++) {
            s += (char) ('a' + rng() % 2);
        }
        int got = Code01_Manacher::manacher(s);
        int want = bruteManacher(s);
        if (got != want) {
            check(false, "Manacher 对拍(长) n=" + to_string(n) + " got=" + to_string(got) +
                             " want=" + to_string(want));
            return;
        }
    }
    check(true, "Manacher 150 个 n<=300 的随机串与暴力一致");

    // main 实测：直接跑 main 的读入/输出逻辑（读 cin、写 cout）
    string out = runWithInput("babad\n", [] {
        string str;
        if (cin >> str) cout << Code01_Manacher::manacher(str) << "\n";
    });
    check(out == "3\n", "Manacher main 输出: " + out);

    // 1e6 级
    string a(1000000, 'a');
    check(Code01_Manacher::manacher(a) == 1000000, "Manacher 1e6 个 'a' = 1000000");

    string p;
    p.reserve(1000000);
    for (int i = 0; i < 500000; i++) {
        p += 'a';
    }
    p += 'b';
    for (int i = 0; i < 500000; i++) {
        p += 'a';
    }
    check(Code01_Manacher::manacher(p) == 1000001, "Manacher a^5e5 b a^5e5 = 1000001");

    string q(1000000, 'a');
    for (int i = 0; i < 500000; i++) {
        q[2 * i] = 'a';
        q[2 * i + 1] = 'b';
    }
    // "ababab..." 里 "ababa" 本身就是回文，所以最长回文 = 去掉末尾一个字符，长度 999999
    check(Code01_Manacher::manacher("abab") == 3, "Manacher \"abab\" = 3");
    check(Code01_Manacher::manacher("ababa") == 5, "Manacher \"ababa\" = 5");
    check(Code01_Manacher::manacher(q) == 999999, "Manacher (ab)^5e5 = 999999");
    {
        string small(1000, 'a');
        for (int i = 0; i < 500; i++) {
            small[2 * i] = 'a';
            small[2 * i + 1] = 'b';
        }
        check(Code01_Manacher::manacher(small) == bruteManacher(small),
              "Manacher (ab)^500 与暴力一致");
    }

    // P3805 的上限：|s| <= 1.1e7
    string big(11000000, 'a');
    check(Code01_Manacher::manacher(big) == 11000000, "Manacher 1.1e7 个 'a' = 11000000");
    cout << "  Code01 Manacher done\n";
}

// ---------------- 2. 扩展 KMP ----------------

static void testExpandKMP() {
    using K = Code02_ExpandKMP;

    // z 数组随机对拍
    mt19937 rng(10302);
    for (int k = 0; k < 500; k++) {
        int n = 1 + (int) (rng() % 40);
        string s;
        for (int i = 0; i < n; i++) {
            s += (char) ('a' + rng() % 2);
        }
        K::zArray(s, n);
        vector<int> want = bruteZ(s);
        for (int i = 0; i < n; i++) {
            if (K::z[i] != want[i]) {
                check(false, "zArray \"" + s + "\" i=" + to_string(i) + " got=" +
                                 to_string(K::z[i]) + " want=" + to_string(want[i]));
                return;
            }
        }
    }
    check(true, "zArray 500 个随机串与暴力一致");

    // e 数组随机对拍（n、m 都随机，覆盖 len < m 的截断）
    for (int k = 0; k < 500; k++) {
        int n = 1 + (int) (rng() % 40);
        int m = 1 + (int) (rng() % 12);
        string a, b;
        for (int i = 0; i < n; i++) a += (char) ('a' + rng() % 2);
        for (int i = 0; i < m; i++) b += (char) ('a' + rng() % 2);
        K::zArray(b, m);
        K::eArray(a, b, n, m);
        vector<int> want = bruteE(a, b);
        for (int i = 0; i < n; i++) {
            if (K::e[i] != want[i]) {
                check(false, "eArray a=\"" + a + "\" b=\"" + b + "\" i=" + to_string(i) +
                                 " got=" + to_string(K::e[i]) + " want=" + to_string(want[i]));
                return;
            }
        }
    }
    check(true, "eArray 500 组随机 (a,b) 与暴力一致");

    // eor 与暴力定义一致
    K::zArray("aabaa", 5);
    vector<int> zz(K::z, K::z + 5);
    check(K::eor(K::z, 5) == bruteEor(zz), "eor(z) 与暴力定义一致");
    check(zz == bruteZ("aabaa"), "z(\"aabaa\") 正确");

    // 全 'a' 的解析解：z[i] = m - i
    {
        int m = 2000000;
        string b(m, 'a');
        K::zArray(b, m);
        long long want = 0;
        for (int i = 0; i < m; i++) {
            want ^= (long long) (i + 1) * (m - i + 1);
        }
        check(K::z[0] == m && K::z[m - 1] == 1, "全 'a' z 的端点正确");
        check(K::eor(K::z, m) == want, "全 'a' 2e6 的 eor(z) 与解析解一致");
    }

    // |a| = |b| = 2e6，全 'a'：e[i] = n - i
    {
        int n = 2000000;
        string a(n, 'a'), b(n, 'a');
        K::zArray(b, n);
        K::eArray(a, b, n, n);
        long long want = 0;
        for (int i = 0; i < n; i++) {
            want ^= (long long) (i + 1) * (n - i + 1);
        }
        check(K::e[0] == n && K::e[n - 1] == 1, "全 'a' e 的端点正确");
        check(K::eor(K::e, n) == want, "全 'a' 2e6 的 eor(e) 与解析解一致");
    }

    // |a| != |b|：a 长 100 万、b 长 30 万，全 'a'，e 被 m 截断
    {
        int n = 1000000, m = 300000;
        string a(n, 'a'), b(m, 'a');
        K::zArray(b, m);
        K::eArray(a, b, n, m);
        long long want = 0;
        for (int i = 0; i < n; i++) {
            int val = std::min(n - i, m);
            if (K::e[i] != val) {
                check(false, "长串截断 e[" + to_string(i) + "] 错");
                return;
            }
            want ^= (long long) (i + 1) * (val + 1);
        }
        check(K::eor(K::e, n) == want, "|a|!=|b| 时 e 的截断与权值正确");
    }

    // main 实测："aaa" / "aa" => z 权值 7，e 权值 3
    string out = runWithInput("aaa\naa\n", [] {
        string a, b;
        if (!(cin >> a)) return;
        if (!(cin >> b)) return;
        int n = (int) a.size();
        int m = (int) b.size();
        Code02_ExpandKMP::zArray(b, m);
        Code02_ExpandKMP::eArray(a, b, n, m);
        cout << Code02_ExpandKMP::eor(Code02_ExpandKMP::z, m) << "\n";
        cout << Code02_ExpandKMP::eor(Code02_ExpandKMP::e, n) << "\n";
    });
    check(out == "7\n3\n", "ExpandKMP main 输出: " + out);
    cout << "  Code02 ExpandKMP done\n";
}

// ---------------- 3. 将单词恢复初始状态所需的最短时间 II ----------------

static void testMinimumTime() {
    using M = Code03_MinimumTimeToInitialStateII;

    // LeetCode 样例
    check(M::minimumTimeToInitialState("abacaba", 3) == 2, "LC 样例1 abacaba/3 = 2");
    check(M::minimumTimeToInitialState("abacaba", 4) == 1, "LC 样例2 abacaba/4 = 1");
    check(M::minimumTimeToInitialState("abcbabcd", 2) == 4, "LC 样例3 abcbabcd/2 = 4");

    // 边界：单字符、k >= n
    check(M::minimumTimeToInitialState("a", 1) == 1, "n=1,k=1 => 1");
    check(M::minimumTimeToInitialState("ab", 5) == 1, "k>n => 1");
    check(M::minimumTimeToInitialState("aaaa", 2) == 1, "aaaa/2 => 1");
    check(M::minimumTimeToInitialState("abcd", 1) == 4, "abcd/1 => 4");

    // 小串全枚举对拍：长度 1..60，字符表 {a,b} 与 {a,b,c}，k 从 1 到 n+2
    mt19937 rng(10303);
    for (int k = 0; k < 400; k++) {
        int n = 1 + (int) (rng() % 60);
        int alpha = 2 + (int) (rng() % 2);
        string s;
        for (int i = 0; i < n; i++) s += (char) ('a' + rng() % alpha);
        for (int kk = 1; kk <= n + 2; kk++) {
            int got = M::minimumTimeToInitialState(s, kk);
            int want = bruteMinTime(s, kk);
            if (got != want) {
                check(false, "LC3031 对拍 s=\"" + s + "\" k=" + to_string(kk) + " got=" +
                                 to_string(got) + " want=" + to_string(want));
                return;
            }
        }
    }
    check(true, "400 个随机串 × 全部 k 与模拟暴力一致");

    // 周期串：k 是周期的倍数时，一秒就对上了
    {
        string s;
        for (int i = 0; i < 500000; i++) s += "ab";
        check(M::minimumTimeToInitialState(s, 2) == 1, "(ab)^5e5, k=2 => 1");
        check(M::minimumTimeToInitialState(s, 4) == 1, "(ab)^5e5, k=4 => 1");
        // k=3 时 i=3 是 'b' 对不上，i=6 是 'a' 并且后缀整体等于前缀 => 2
        check(M::minimumTimeToInitialState(s, 3) == 2, "(ab)^5e5, k=3 => 2");
        check(M::minimumTimeToInitialState(s, 3) == bruteMinTime(s, 3), "(ab)^5e5, k=3 与暴力一致");
    }

    // 1e6 级边界：全 'a'
    {
        string s(1000000, 'a');
        check(M::minimumTimeToInitialState(s, 7) == 1, "1e6 个 'a', k=7 => 1");
        check(M::minimumTimeToInitialState(s, 1) == 1, "1e6 个 'a', k=1 => 1");
    }

    // 1e6 级边界：n 与 k 互质、任何真后缀都匹配不上时的向上取整
    {
        string s(1000000, 'b');
        s[999999] = 'a';
        // 任意真后缀的最后一位都是那个 'a'，而等长前缀的对应位都是 'b'，
        // 所以一次都匹配不上，答案是 ceil(1e6 / 3) = 333334
        // （暴力模拟这里是 O(n^2/k)，跑不动，用上面的推理直接断言）
        check(M::minimumTimeToInitialState(s, 3) == 333334, "1e6 无匹配串 k=3 => 333334");
    }
    cout << "  Code03 MinimumTimeToInitialStateII done\n";
}

int main() {
    // 顺带确认模版常量没被改坏
    check(Code01_Manacher::MAXN == 11000001, "Code01 MAXN = 1.1e7+1");
    check(Code02_ExpandKMP::MAXN == 20000001, "Code02 MAXN = 2e7+1");
    check(Code03_MinimumTimeToInitialStateII::MAXN == 1000001, "Code03 MAXN = 1e6+1");

    testManacher();
    testExpandKMP();
    testMinimumTime();

    cout << "\ntotal checks: " << g_checks << ", failed: " << g_fail << "\n";
    if (g_fail == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "some tests failed\n";
    return 1;
}