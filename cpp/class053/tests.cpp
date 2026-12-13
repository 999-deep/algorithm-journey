// ============================================================
// 第 053 集【必备】单调栈-下  ·  tests.cpp
// 对拍 + 边界：暴力法 vs 单调栈各题实现
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_MaximumWidthRamp.cpp"
#include "Code02_RemoveDuplicateLetters.cpp"
#include "Code03_BigFishEatSmallFish.cpp"
#include "Code04_CountSubmatricesWithAllOnes.cpp"

#include <random>

static mt19937 rng(20251211u);

static int rnd(int l, int r) {
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

// ---------------- Code01 最大宽度坡 ----------------
static int rampBrute(const vector<int>& a) {
    int n = (int)a.size(), ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i] <= a[j]) ans = max(ans, j - i);
    return ans;
}

// 独立实现：suf[i] = max(a[i..n-1]) 单调不增，二分找最右的 suf[j] >= a[i]
static int rampSuffixMax(const vector<int>& a) {
    int n = (int)a.size();
    if (n == 0) return 0;
    vector<int> suf(n);
    suf[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) suf[i] = max(suf[i + 1], a[i]);
    int ans = 0;
    for (int i = 0; i < n; i++) {
        // 找第一个 suf < a[i] 的位置
        int lo = i, hi = n;  // [lo, hi)
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (suf[mid] >= a[i]) lo = mid + 1;
            else hi = mid;
        }
        int j = lo - 1;
        if (j > i) ans = max(ans, j - i);
    }
    return ans;
}

static void test01() {
    // 小数据暴力对拍
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 40);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 10);
        int got = Code01_MaximumWidthRamp::maxWidthRamp(a);
        int exp = rampBrute(a);
        if (got != exp) {
            printf("Code01 FAIL n=%d got=%d exp=%d arr=", n, got, exp);
            for (int x : a) printf("%d ", x);
            printf("\n");
            exit(1);
        }
    }
    // 全相等 / 严格递减 / 严格递增
    for (int n : {1, 2, 3, 1000}) {
        vector<int> eq(n, 7), dec(n), inc(n), nd(n);
        for (int i = 0; i < n; i++) {
            dec[i] = n - i;
            inc[i] = i;
            nd[i] = rnd(0, 1000000);
        }
        if (Code01_MaximumWidthRamp::maxWidthRamp(eq) != n - 1) { printf("Code01 FAIL eq n=%d\n", n); exit(1); }
        if (Code01_MaximumWidthRamp::maxWidthRamp(dec) != 0) { printf("Code01 FAIL dec n=%d\n", n); exit(1); }
        if (Code01_MaximumWidthRamp::maxWidthRamp(inc) != n - 1) { printf("Code01 FAIL inc n=%d\n", n); exit(1); }
        if (Code01_MaximumWidthRamp::maxWidthRamp(nd) != rampSuffixMax(nd)) { printf("Code01 FAIL nd n=%d\n", n); exit(1); }
    }
    // 最大边界 n = 50000（MAXN-1），用独立实现交叉验证
    for (int it = 0; it < 5; it++) {
        int n = 50000;
        vector<int> a(n);
        int mode = it % 5;
        for (int i = 0; i < n; i++) {
            if (mode == 0) a[i] = rnd(0, 1);            // 大量相等
            else if (mode == 1) a[i] = n - i;           // 严格递减
            else if (mode == 2) a[i] = i;               // 严格递增
            else if (mode == 3) a[i] = rnd(0, 1000);    // 小范围
            else a[i] = rnd(0, 1000000000);             // 大范围
        }
        int got = Code01_MaximumWidthRamp::maxWidthRamp(a);
        int exp = rampSuffixMax(a);
        if (got != exp) { printf("Code01 FAIL big mode=%d got=%d exp=%d\n", mode, got, exp); exit(1); }
        if (got < 0 || got > n - 1) { printf("Code01 FAIL range\n"); exit(1); }
    }
    printf("Code01 ok\n");
}

// ---------------- Code02 去除重复字母 ----------------
static bool isSubsequence(const string& sub, const string& s) {
    size_t p = 0;
    for (char c : s) if (p < sub.size() && sub[p] == c) p++;
    return p == sub.size();
}

// 暴力：答案必是「所有不同字符的一个排列」，枚举排列取字典序最小且是子序列的那个
static string removeBrute(const string& s) {
    string chars;
    {
        bool vis[26] = {false};
        for (char c : s)
            if (!vis[c - 'a']) { vis[c - 'a'] = true; chars.push_back(c); }
    }
    sort(chars.begin(), chars.end());
    string best;
    bool found = false;
    do {
        if (isSubsequence(chars, s)) {
            if (!found || chars < best) { best = chars; found = true; }
            // 字典序升序遍历，第一个命中即最小
            return chars;
        }
    } while (next_permutation(chars.begin(), chars.end()));
    return "";
}

// 独立实现（不用单调栈）：每步取「最晚出现位置最小的那个字符」为界，
// 在界内选最小的、还需要的字符，然后从它的首次出现之后继续
static string removeGreedy(const string& s) {
    int n = (int)s.size();
    bool need[26] = {false};
    for (char c : s) need[c - 'a'] = true;
    string res;
    int pos = 0;
    while (true) {
        int last[26];
        for (int c = 0; c < 26; c++) last[c] = -1;
        for (int i = pos; i < n; i++) last[s[i] - 'a'] = i;
        int limit = INT_MAX;
        bool any = false;
        for (int c = 0; c < 26; c++)
            if (need[c]) { any = true; limit = min(limit, last[c]); }
        if (!any) break;
        int pick = -1, pickPos = -1;
        for (int c = 0; c < 26 && pick < 0; c++) {
            if (!need[c]) continue;
            int p = -1;
            for (int i = pos; i < n; i++)
                if (s[i] - 'a' == c) { p = i; break; }
            if (p != -1 && p <= limit) { pick = c; pickPos = p; }
        }
        if (pick < 0) break;
        res.push_back((char)('a' + pick));
        need[pick] = false;
        pos = pickPos + 1;
    }
    return res;
}

static void test02() {
    for (int it = 0; it < 3000; it++) {
        int alpha = rnd(1, 4);
        int len = rnd(1, 8);
        string s;
        for (int i = 0; i < len; i++) s.push_back((char)('a' + rnd(0, alpha - 1)));
        string got = Code02_RemoveDuplicateLetters::removeDuplicateLetters(s);
        string exp = removeBrute(s);
        if (got != exp) {
            printf("Code02 FAIL s=%s got=%s exp=%s\n", s.c_str(), got.c_str(), exp.c_str());
            exit(1);
        }
    }
    // 已知样例
    struct { const char* s; const char* e; } cases[] = {
        {"bcabc", "abc"}, {"cbacdcbc", "acdb"}, {"aaaa", "a"}, {"abacb", "abc"}
    };
    for (auto& c : cases) {
        string got = Code02_RemoveDuplicateLetters::removeDuplicateLetters(c.s);
        if (got != c.e) { printf("Code02 FAIL case %s got=%s exp=%s\n", c.s, got.c_str(), c.e); exit(1); }
    }
    // 26 字母各若干次：结果必是 26 个字符、是原串子序列，且与独立贪心实现一致
    for (int it = 0; it < 50; it++) {
        string s;
        for (int i = 0; i < 26; i++) {
            int t = rnd(1, 4);
            for (int k = 0; k < t; k++) s.push_back((char)('a' + i));
        }
        // 打乱顺序，保证每个字母都在
        shuffle(s.begin(), s.end(), rng);
        string got = Code02_RemoveDuplicateLetters::removeDuplicateLetters(s);
        if ((int)got.size() != 26) { printf("Code02 FAIL size\n"); exit(1); }
        if (!isSubsequence(got, s)) { printf("Code02 FAIL not subseq\n"); exit(1); }
        if (got != removeGreedy(s)) { printf("Code02 FAIL vs greedy s=%s\n", s.c_str()); exit(1); }
    }
    // 长度到 2000 的随机串，与独立贪心实现对拍
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 2000);
        int alpha = rnd(1, 26);
        string s;
        for (int i = 0; i < n; i++) s.push_back((char)('a' + rnd(0, alpha - 1)));
        string got = Code02_RemoveDuplicateLetters::removeDuplicateLetters(s);
        string exp = removeGreedy(s);
        if (got != exp) { printf("Code02 FAIL big n=%d alpha=%d\n", n, alpha); exit(1); }
    }
    // 单字符重复到长度上限 1000+
    string big(2000, 'a');
    if (Code02_RemoveDuplicateLetters::removeDuplicateLetters(big) != "a") { printf("Code02 FAIL big\n"); exit(1); }
    printf("Code02 ok\n");
}

// ---------------- Code03 大鱼吃小鱼 ----------------
// 直接按题意模拟：每轮每条鱼吃掉右边最近的、比自己小的鱼，同时发生
static int turnsBrute(vector<int> a) {
    int rounds = 0;
    while (true) {
        int n = (int)a.size();
        vector<char> eaten(n, 0);
        bool any = false;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (a[j] < a[i]) { eaten[j] = 1; any = true; break; }
            }
        }
        if (!any) break;
        rounds++;
        vector<int> b;
        for (int i = 0; i < n; i++) if (!eaten[i]) b.push_back(a[i]);
        a.swap(b);
    }
    return rounds;
}

static void test03() {
    for (int it = 0; it < 4000; it++) {
        int n = rnd(1, 12);
        Code03_BigFishEatSmallFish::n = n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rnd(1, 6);
            Code03_BigFishEatSmallFish::arr[i] = a[i];
        }
        int got = Code03_BigFishEatSmallFish::turns();
        int exp = turnsBrute(a);
        if (got != exp) {
            printf("Code03 FAIL n=%d got=%d exp=%d arr=", n, got, exp);
            for (int x : a) printf("%d ", x);
            printf("\n");
            exit(1);
        }
        int got2 = Code03_BigFishEatSmallFish::totalSteps(a);
        if (got2 != exp) { printf("Code03 FAIL leetcode n=%d got=%d exp=%d\n", n, got2, exp); exit(1); }
    }
    // 题目例子 8 3 1 5 6 7 2 4 -> 4
    {
        Code03_BigFishEatSmallFish::n = 8;
        int e[8] = {8, 3, 1, 5, 6, 7, 2, 4};
        vector<int> a(e, e + 8);
        for (int i = 0; i < 8; i++) Code03_BigFishEatSmallFish::arr[i] = e[i];
        if (Code03_BigFishEatSmallFish::turns() != 4) { printf("Code03 FAIL example\n"); exit(1); }
        if (Code03_BigFishEatSmallFish::totalSteps(a) != 4) { printf("Code03 FAIL example lc\n"); exit(1); }
    }
    // 单调序列：递增 -> 0 轮；严格递减时每轮整条链同时被吃，只剩最大值，n>=2 时为 1 轮
    for (int n : {1, 2, 1000, 100000}) {
        Code03_BigFishEatSmallFish::n = n;
        for (int i = 0; i < n; i++) Code03_BigFishEatSmallFish::arr[i] = i + 1;  // 递增
        if (Code03_BigFishEatSmallFish::turns() != 0) { printf("Code03 FAIL inc n=%d\n", n); exit(1); }
        for (int i = 0; i < n; i++) Code03_BigFishEatSmallFish::arr[i] = n - i;  // 递减
        if (Code03_BigFishEatSmallFish::turns() != (n == 1 ? 0 : 1)) { printf("Code03 FAIL dec n=%d\n", n); exit(1); }
    }
    // 最大边界 n = 100000：两份实现交叉验证 + 范围断言
    for (int it = 0; it < 4; it++) {
        int n = 100000;
        Code03_BigFishEatSmallFish::n = n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            int v = (it == 0) ? rnd(1, 1000000000)
                  : (it == 1) ? rnd(1, 2)
                  : (it == 2) ? n - i            // 严格递减 -> 0
                              : (i / 2) % 3 + 1; // 成段重复
            a[i] = v;
            Code03_BigFishEatSmallFish::arr[i] = v;
        }
        int got = Code03_BigFishEatSmallFish::turns();
        int got2 = Code03_BigFishEatSmallFish::totalSteps(a);
        if (got != got2) { printf("Code03 FAIL big cross it=%d %d %d\n", it, got, got2); exit(1); }
        if (got < 0 || got > n - 1) { printf("Code03 FAIL big range\n"); exit(1); }
        if (it == 2 && got != 1) { printf("Code03 FAIL big dec\n"); exit(1); }
    }
    printf("Code03 ok\n");
}

// ---------------- Code04 统计全 1 子矩形 ----------------
static int submatBrute(const vector<vector<int>>& mat) {
    int n = (int)mat.size(), m = (int)mat[0].size(), ans = 0;
    for (int r1 = 0; r1 < n; r1++)
        for (int r2 = r1; r2 < n; r2++)
            for (int c1 = 0; c1 < m; c1++)
                for (int c2 = c1; c2 < m; c2++) {
                    bool ok = true;
                    for (int i = r1; i <= r2 && ok; i++)
                        for (int j = c1; j <= c2; j++)
                            if (!mat[i][j]) { ok = false; break; }
                    if (ok) ans++;
                }
    return ans;
}

// 独立实现：枚举左右列对，按行统计连续全 1 段
static int submatColPair(const vector<vector<int>>& mat) {
    int n = (int)mat.size(), m = (int)mat[0].size();
    // 前缀和：pre[i][j] = 第 i 行前 j 列的和
    vector<vector<int>> pre(n, vector<int>(m + 1, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) pre[i][j + 1] = pre[i][j] + mat[i][j];
    long long ans = 0;
    for (int l = 0; l < m; l++)
        for (int r = l; r < m; r++) {
            int run = 0;
            for (int i = 0; i < n; i++) {
                if (pre[i][r + 1] - pre[i][l] == r - l + 1) {
                    run++;
                    ans += run;
                } else {
                    run = 0;
                }
            }
        }
    return (int)ans;
}

static void test04() {
    for (int it = 0; it < 1500; it++) {
        int n = rnd(1, 5), m = rnd(1, 5);
        vector<vector<int>> mat(n, vector<int>(m));
        int p = rnd(1, 9);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) mat[i][j] = (rnd(1, 10) <= p) ? 1 : 0;
        int got = Code04_CountSubmatricesWithAllOnes::numSubmat(mat);
        int exp = submatBrute(mat);
        if (got != exp) {
            printf("Code04 FAIL %dx%d got=%d exp=%d\n", n, m, got, exp);
            for (auto& row : mat) { for (int x : row) printf("%d", x); printf("\n"); }
            exit(1);
        }
    }
    // 全 0 / 单点 / 单行单列全 1
    {
        vector<vector<int>> z(3, vector<int>(4, 0));
        if (Code04_CountSubmatricesWithAllOnes::numSubmat(z) != 0) { printf("Code04 FAIL zero\n"); exit(1); }
        vector<vector<int>> one(1, vector<int>(1, 1));
        if (Code04_CountSubmatricesWithAllOnes::numSubmat(one) != 1) { printf("Code04 FAIL one\n"); exit(1); }
        vector<vector<int>> row(1, vector<int>(150, 1));
        if (Code04_CountSubmatricesWithAllOnes::numSubmat(row) != 150 * 151 / 2) { printf("Code04 FAIL row\n"); exit(1); }
        vector<vector<int>> col(150, vector<int>(1, 1));
        if (Code04_CountSubmatricesWithAllOnes::numSubmat(col) != 150 * 151 / 2) { printf("Code04 FAIL col\n"); exit(1); }
    }
    // 最大边界 150x150 全 1：答案 = (150*151/2)^2 = 128255625
    {
        int n = 150, m = 150;
        vector<vector<int>> all(n, vector<int>(m, 1));
        long long exp = (long long)(n * (n + 1) / 2) * (long long)(m * (m + 1) / 2);
        int got = Code04_CountSubmatricesWithAllOnes::numSubmat(all);
        if (got != (int)exp) { printf("Code04 FAIL allones got=%d exp=%lld\n", got, exp); exit(1); }
        // 随机 150x150，与枚举列对的独立实现交叉验证
        for (int it = 0; it < 3; it++) {
            vector<vector<int>> r(n, vector<int>(m));
            int p = (it == 0) ? 9 : (it == 1 ? 5 : 2);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < m; j++) r[i][j] = (rnd(1, 10) <= p) ? 1 : 0;
            int g1 = Code04_CountSubmatricesWithAllOnes::numSubmat(r);
            int g2 = submatColPair(r);
            if (g1 != g2) { printf("Code04 FAIL big it=%d %d %d\n", it, g1, g2); exit(1); }
        }
    }
    printf("Code04 ok\n");
}

int main() {
    test01();
    test02();
    test03();
    test04();
    printf("all pass\n");
    return 0;
}