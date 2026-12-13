// ============================================================
// 第 049 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：7 个 cpp 的暴力对拍 + 题目最大数据边界检查 + 独立实现交叉验证
// ============================================================
#define NO_MAIN
#include "Code01_MinimumSizeSubarraySum.cpp"
#include "Code02_LongestSubstringWithoutRepeatingCharacters.cpp"
#include "Code03_MinimumWindowSubstring.cpp"
#include "Code04_GasStation.cpp"
#include "Code05_ReplaceTheSubstringForBalancedString.cpp"
#include "Code06_SubarraysWithKDifferentIntegers.cpp"
#include "Code07_LongestSubstringWithAtLeastKRepeating.cpp"

#include <random>
#include <set>

static mt19937 rng(49);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

static void fail(const string& tag, const string& detail) {
    cout << tag << " FAIL " << detail << "\n";
    exit(1);
}

// ---------------- Code01 : 长度最小的子数组 ----------------
static int brute01(int target, const vector<int>& a) {
    int n = (int)a.size();
    int best = INT_MAX;
    for (int l = 0; l < n; l++) {
        long long s = 0;
        for (int r = l; r < n; r++) {
            s += a[r];
            if (s >= target) { best = min(best, r - l + 1); break; }
        }
    }
    return best == INT_MAX ? 0 : best;
}

static void test01() {
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 12);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 10);
        int target = rnd(1, 40);
        int want = brute01(target, a);
        int got = Code01_MinimumSizeSubarraySum::minSubArrayLen(target, a);
        if (got != want) {
            fail("Code01", "tc=" + to_string(tc) + " got=" + to_string(got) +
                 " want=" + to_string(want));
        }
    }
    // 边界 1：n = 1e5 全 1
    {
        int n = 100000;
        vector<int> a(n, 1);
        if (Code01_MinimumSizeSubarraySum::minSubArrayLen(n, a) != n) fail("Code01", "all1 n");
        if (Code01_MinimumSizeSubarraySum::minSubArrayLen(n + 1, a) != 0) fail("Code01", "all1 n+1");
        if (Code01_MinimumSizeSubarraySum::minSubArrayLen(1, a) != 1) fail("Code01", "all1 t1");
    }
    // 边界 2：n = 1e5，每个都是 1e4，target = 全部和
    {
        int n = 100000;
        vector<int> a(n, 10000);
        long long total = 10000LL * n;   // 1e9，int 装得下但用 long long 传更稳
        if (Code01_MinimumSizeSubarraySum::minSubArrayLen((int)total, a) != n) fail("Code01", "sum all");
        if (Code01_MinimumSizeSubarraySum::minSubArrayLen((int)total + 1, a) != 0) fail("Code01", "sum all+1");
        if (Code01_MinimumSizeSubarraySum::minSubArrayLen(10000, a) != 1) fail("Code01", "one elem");
    }
    cout << "Code01 ok\n";
}

// ---------------- Code02 : 无重复字符的最长子串 ----------------
static bool unique02(const string& s, int l, int r) {
    int cnt[256] = {0};
    for (int i = l; i <= r; i++) {
        if (cnt[(unsigned char)s[i]]++) return false;
    }
    return true;
}

static int brute02(const string& s) {
    int n = (int)s.size();
    int best = 0;
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++)
            if (unique02(s, l, r)) best = max(best, r - l + 1);
    return best;
}

// 独立实现：窗口内出现重复就缩左边界（和原作者的 last 数组思路不同）
static int alt02(const string& s) {
    int cnt[256] = {0};
    int best = 0, l = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        unsigned char c = (unsigned char)s[r];
        cnt[c]++;
        while (cnt[c] > 1) {
            cnt[(unsigned char)s[l++]]--;
        }
        best = max(best, r - l + 1);
    }
    return best;
}

static void test02() {
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 8);
        string s;
        for (int i = 0; i < n; i++) s.push_back((char)('a' + rnd(0, 2)));
        int want = brute02(s);
        int got = Code02_LongestSubstringWithoutRepeatingCharacters::lengthOfLongestSubstring(s);
        if (got != want) fail("Code02", "small tc=" + to_string(tc) + " s=" + s);
    }
    // 边界：长度 5e4
    {
        string same(50000, 'a');
        if (Code02_LongestSubstringWithoutRepeatingCharacters::lengthOfLongestSubstring(same) != 1) {
            fail("Code02", "same char");
        }
        string cyc;
        for (int i = 0; i < 50000; i++) cyc.push_back((char)('a' + i % 26));
        if (Code02_LongestSubstringWithoutRepeatingCharacters::lengthOfLongestSubstring(cyc) != 26) {
            fail("Code02", "26 cycle");
        }
        string rnds;
        for (int i = 0; i < 50000; i++) rnds.push_back((char)('a' + rnd(0, 25)));
        int a = Code02_LongestSubstringWithoutRepeatingCharacters::lengthOfLongestSubstring(rnds);
        int b = alt02(rnds);
        if (a != b) fail("Code02", "big cross got=" + to_string(a) + " want=" + to_string(b));
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03 : 最小覆盖子串 ----------------
static bool cover03(const string& s, int l, int r, const string& t) {
    int need[256] = {0}, have[256] = {0};
    for (char c : t) need[(unsigned char)c]++;
    for (int i = l; i <= r; i++) have[(unsigned char)s[i]]++;
    for (int i = 0; i < 256; i++)
        if (have[i] < need[i]) return false;
    return true;
}

static int brute03(const string& s, const string& t) {
    int n = (int)s.size(), best = INT_MAX;
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++)
            if (cover03(s, l, r, t)) best = min(best, r - l + 1);
    return best;
}

static void test03() {
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 7);
        string s;
        for (int i = 0; i < n; i++) s.push_back((char)('a' + rnd(0, 1)));
        string t;
        int m = rnd(1, 3);
        for (int i = 0; i < m; i++) t.push_back((char)('a' + rnd(0, 2)));
        int want = brute03(s, t);
        string got = Code03_MinimumWindowSubstring::minWindow(s, t);
        if (want == INT_MAX) {
            if (!got.empty()) fail("Code03", "should be empty, s=" + s + " t=" + t + " got=" + got);
        } else {
            if ((int)got.size() != want) {
                fail("Code03", "len got=" + to_string(got.size()) + " want=" + to_string(want) +
                     " s=" + s + " t=" + t);
            }
            if (!cover03(got, 0, (int)got.size() - 1, t)) fail("Code03", "not cover, got=" + got);
        }
    }
    // 边界：s = 1e5 个 a，t = 5e4 个 a
    {
        string s(100000, 'a'), t(50000, 'a');
        string got = Code03_MinimumWindowSubstring::minWindow(s, t);
        if ((int)got.size() != 50000) fail("Code03", "big a");
        // s = ab 重复 5e4 次，t = "ab"
        string s2;
        for (int i = 0; i < 50000; i++) s2 += "ab";
        string got2 = Code03_MinimumWindowSubstring::minWindow(s2, "ab");
        if (got2.size() != 2 || got2 != "ab") fail("Code03", "big ab got=" + got2);
        // 无解
        if (!Code03_MinimumWindowSubstring::minWindow("aaa", "b").empty()) fail("Code03", "none");
    }
    cout << "Code03 ok\n";
}

// ---------------- Code04 : 加油站 ----------------
static int brute04(const vector<int>& gas, const vector<int>& cost) {
    int n = (int)gas.size();
    for (int st = 0; st < n; st++) {
        long long tank = 0;
        bool ok = true;
        for (int k = 0; k < n; k++) {
            int i = (st + k) % n;
            tank += gas[i] - cost[i];
            if (tank < 0) { ok = false; break; }
        }
        if (ok) return st;
    }
    return -1;
}

static bool valid04(const vector<int>& gas, const vector<int>& cost, int st) {
    int n = (int)gas.size();
    if (st < 0 || st >= n) return false;
    long long tank = 0;
    for (int k = 0; k < n; k++) {
        int i = (st + k) % n;
        tank += gas[i] - cost[i];
        if (tank < 0) return false;
    }
    return true;
}

static void test04() {
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 7);
        vector<int> gas(n), cost(n);
        for (int i = 0; i < n; i++) { gas[i] = rnd(0, 6); cost[i] = rnd(0, 6); }
        int got = Code04_GasStation::canCompleteCircuit(gas, cost);
        int want = brute04(gas, cost);
        // 有解时题目保证唯一，所以 got 必须等于 brute 的第一个解
        if (want == -1) {
            if (got != -1) fail("Code04", "should -1, got=" + to_string(got));
        } else {
            if (!valid04(gas, cost, got)) fail("Code04", "invalid start " + to_string(got));
            if (got != want) fail("Code04", "got=" + to_string(got) + " want=" + to_string(want));
        }
    }
    // 边界 1：n = 1e5，gas 全 1、cost 全 1 -> 0
    {
        int n = 100000;
        vector<int> gas(n, 1), cost(n, 1);
        if (Code04_GasStation::canCompleteCircuit(gas, cost) != 0) fail("Code04", "all equal");
        // 边界 2：只有 0 号站有油
        vector<int> g2(n, 0), c2(n, 1);
        g2[0] = n;   // 总余量刚好 0
        int got = Code04_GasStation::canCompleteCircuit(g2, c2);
        if (got != 0) fail("Code04", "only first got=" + to_string(got));
        // 边界 3：总油量不足 -> -1
        vector<int> g3(n, 0), c3(n, 1);
        if (Code04_GasStation::canCompleteCircuit(g3, c3) != -1) fail("Code04", "no fuel");
        // 边界 4：唯一解在最后一段
        vector<int> g4(n, 0), c4(n, 1);
        g4[n - 1] = n;
        got = Code04_GasStation::canCompleteCircuit(g4, c4);
        if (got != n - 1) fail("Code04", "only last got=" + to_string(got));
    }
    cout << "Code04 ok\n";
}

// ---------------- Code05 : 替换子串得到平衡字符串 ----------------
static int idx05(char c) { return c == 'W' ? 1 : (c == 'E' ? 2 : (c == 'R' ? 3 : 0)); }

static int brute05(const string& s) {
    int n = (int)s.size();
    int q = n / 4;
    for (int len = 0; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            int cnt[4] = {0};
            for (int i = 0; i < n; i++)
                if (i < l || i >= l + len) cnt[idx05(s[i])]++;
            if (cnt[0] <= q && cnt[1] <= q && cnt[2] <= q && cnt[3] <= q) return len;
        }
    }
    return n;
}

static void test05() {
    const char ch[4] = {'Q', 'W', 'E', 'R'};
    for (int tc = 0; tc < 400; tc++) {
        int n = 4 * rnd(1, 3);
        string s;
        for (int i = 0; i < n; i++) s.push_back(ch[rnd(0, 3)]);
        int want = brute05(s);
        int got = Code05_ReplaceTheSubstringForBalancedString::balancedString(s);
        if (got != want) fail("Code05", "s=" + s + " got=" + to_string(got) + " want=" + to_string(want));
    }
    // 边界 1：n = 1e5 全 Q -> 只需留 25000 个 Q，替换 75000
    {
        string s(100000, 'Q');
        if (Code05_ReplaceTheSubstringForBalancedString::balancedString(s) != 75000) fail("Code05", "all Q");
    }
    // 边界 2：已经平衡 -> 0
    {
        string s;
        for (int i = 0; i < 25000; i++) s += "QWER";
        if (Code05_ReplaceTheSubstringForBalancedString::balancedString(s) != 0) fail("Code05", "balanced");
    }
    // 边界 3：Q 多 15000 个（40000 + 三个 20000）
    {
        string s(40000, 'Q');
        for (int i = 0; i < 20000; i++) s += "WER";
        if (Code05_ReplaceTheSubstringForBalancedString::balancedString(s) != 15000) fail("Code05", "15000");
    }
    cout << "Code05 ok\n";
}

// ---------------- Code06 : K 个不同整数的子数组 ----------------
static int brute06(const vector<int>& a, int k) {
    int n = (int)a.size();
    int ans = 0;
    for (int l = 0; l < n; l++) {
        set<int> st;
        for (int r = l; r < n; r++) {
            st.insert(a[r]);
            if ((int)st.size() == k) ans++;
            else if ((int)st.size() > k) break;
        }
    }
    return ans;
}

static void test06() {
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 10);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, min(n, 4));
        int k = rnd(1, 4);
        int want = brute06(a, k);
        int got = Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(a, k);
        if (got != want) {
            fail("Code06", "n=" + to_string(n) + " k=" + to_string(k) +
                 " got=" + to_string(got) + " want=" + to_string(want));
        }
    }
    // 边界：n = 20000
    {
        int n = 20000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = i + 1;   // 全不同
        if (Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(a, 1) != n) {
            fail("Code06", "distinct k=1");
        }
        if (Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(a, n) != 1) {
            fail("Code06", "distinct k=n");
        }
        if (Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(a, n - 1) != 2) {
            fail("Code06", "distinct k=n-1");
        }
        vector<int> b(n, 1);   // 全相同
        long long all = 1LL * n * (n + 1) / 2;
        if (Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(b, 1) != (int)all) {
            fail("Code06", "same k=1");
        }
        if (Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(b, 2) != 0) {
            fail("Code06", "same k=2");
        }
    }
    cout << "Code06 ok\n";
}

// ---------------- Code07 : 至少有 K 个重复字符的最长子串 ----------------
static int brute07(const string& s, int k) {
    int n = (int)s.size();
    int best = 0;
    for (int l = 0; l < n; l++) {
        int cnt[256] = {0};
        for (int r = l; r < n; r++) {
            cnt[(unsigned char)s[r]]++;
            bool ok = true;
            for (int i = l; i <= r && ok; i++)
                if (cnt[(unsigned char)s[i]] < k) ok = false;
            if (ok) best = max(best, r - l + 1);
        }
    }
    return best;
}

// 独立实现：分治——出现次数不足 k 的字符一定不在答案里，按它切开递归
static int alt07(const string& s, int l, int r, int k) {
    if (r - l < k) return 0;
    int cnt[256] = {0};
    for (int i = l; i < r; i++) cnt[(unsigned char)s[i]]++;
    for (int i = l; i < r; i++) {
        if (cnt[(unsigned char)s[i]] < k) {
            int j = i + 1;
            while (j < r && cnt[(unsigned char)s[j]] < k) j++;
            return max(alt07(s, l, i, k), alt07(s, j, r, k));
        }
    }
    return r - l;
}

static void test07() {
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 9);
        string s;
        for (int i = 0; i < n; i++) s.push_back((char)('a' + rnd(0, 2)));
        int k = rnd(1, 3);
        int want = brute07(s, k);
        int got = Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s, k);
        if (got != want) {
            fail("Code07", "s=" + s + " k=" + to_string(k) +
                 " got=" + to_string(got) + " want=" + to_string(want));
        }
    }
    // 边界：n = 1e4
    {
        string s(10000, 'a');
        if (Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s, 10000) != 10000) {
            fail("Code07", "all a k=n");
        }
        if (Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s, 10001) != 0) {
            fail("Code07", "all a k>n");
        }
        string s2;
        for (int i = 0; i < 5000; i++) s2 += "ab";
        if (Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s2, 2) != 10000) {
            fail("Code07", "ab k=2");
        }
        // 整串 a、b 各 5000 个，k=3 时每个字符都够 3 次 -> 整串合法
        if (Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s2, 3) != 10000) {
            fail("Code07", "ab k=3");
        }
        if (Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s2, 5001) != 0) {
            fail("Code07", "ab k=5001");
        }
        // 随机串与独立的分治实现交叉验证
        for (int tc = 0; tc < 20; tc++) {
            string s3;
            for (int i = 0; i < 10000; i++) s3.push_back((char)('a' + rnd(0, 3)));
            int k = rnd(1, 4);
            int a = Code07_LongestSubstringWithAtLeastKRepeating::longestSubstring(s3, k);
            int b = alt07(s3, 0, (int)s3.size(), k);
            if (a != b) fail("Code07", "big cross k=" + to_string(k) +
                             " got=" + to_string(a) + " want=" + to_string(b));
        }
    }
    cout << "Code07 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    test07();
    cout << "all pass\n";
    return 0;
}