// ============================================================
// 第 104 集【扩展】 Manacher算法相关题目  ·  对拍 / 边界测试
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests     期望输出 all pass
//
// 覆盖：
//   题目1 最长回文子串        —— 中心扩展暴力对拍 + 长度 1000 边界
//   题目2 回文子串数量        —— 中心扩展暴力对拍 + 长度 1000 边界
//   题目3 不重叠回文最多数目  —— O(n^2) DP 暴力对拍 + 长度 2000 边界
//   题目4 前 k 奇数回文乘积   —— 暴力枚举全排序对拍 + 长度 1e6 边界
//   题目5 最长双回文串        —— O(n^3) 暴力对拍 + 长度 1e5 边界
// ============================================================
#define NO_MAIN

#include "Code01_LongestPalindromeSubstring.cpp"
#include "Code02_NumberOfPalindromeSubstrings.cpp"
#include "Code03_SplitMaximumPalindromes.cpp"
#include "Code04_TopKOddLengthProduct.cpp"
#include "Code05_LongestDoublePalindrome.cpp"

#include <random>

// ------------------------- 通用暴力工具 -------------------------

// s[l..r] 是不是回文
static bool isPal(const string& s, int l, int r) {
    while (l < r) {
        if (s[l] != s[r]) return false;
        ++l;
        --r;
    }
    return true;
}

// 最长回文子串「长度」，中心扩展，和 Manacher 无关
static int longestPalLenBrute(const string& s) {
    int n = (int)s.size();
    int best = 0;
    for (int c = 0; c < 2 * n - 1; c++) {
        int l = c / 2, r = l + (c & 1);
        while (l >= 0 && r < n && s[l] == s[r]) {
            --l;
            ++r;
        }
        best = max(best, r - l - 1);
    }
    return best;
}

// 回文子串数量，中心扩展
static int countPalBrute(const string& s) {
    int n = (int)s.size();
    int ans = 0;
    for (int c = 0; c < 2 * n - 1; c++) {
        int l = c / 2, r = l + (c & 1);
        while (l >= 0 && r < n && s[l] == s[r]) {
            ++ans;
            --l;
            ++r;
        }
    }
    return ans;
}

// 不重叠回文子串最多数目，O(n^2) 区间 DP
static int maxPalindromesBrute(const string& s, int k) {
    int n = (int)s.size();
    if (k <= 0) return 0;
    vector<vector<char>> pal(n, vector<char>(n, 0));
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {
            pal[i][j] = (s[i] == s[j]) && (j - i < 2 || pal[i + 1][j - 1]);
        }
    }
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1];
        for (int j = 0; j + k <= i; j++) {
            if (pal[j][i - 1]) dp[i] = max(dp[i], dp[j] + 1);
        }
    }
    return dp[n];
}

// 前 k 名奇数长度回文子串长度乘积：把所有奇数回文子串长度都列出来排序
static int topKOddProductBrute(const string& s, long long k) {
    const int MOD = 19930726;
    vector<int> lens;
    int n = (int)s.size();
    for (int c = 0; c < n; c++) {
        for (int r = 0; c - r >= 0 && c + r < n; r++) {
            if (s[c - r] != s[c + r]) break;
            lens.push_back(2 * r + 1);
        }
    }
    if ((long long)lens.size() < k) return -1;
    sort(lens.rbegin(), lens.rend());
    long long ans = 1;
    for (long long i = 0; i < k; i++) {
        ans = ans * lens[i] % MOD;
    }
    return (int)ans;
}

// 调 Code04::compute 的包装：每次都要把全局 m / k / cnt 重置干净
static int compute04(const string& s, long long k) {
    Code04_TopKOddLengthProduct::m = (int)s.size();
    Code04_TopKOddLengthProduct::k = k;
    fill(Code04_TopKOddLengthProduct::cnt,
         Code04_TopKOddLengthProduct::cnt + (int)s.size() + 2, 0);
    return Code04_TopKOddLengthProduct::compute(s);
}

// 最长双回文串：枚举断点，左边取最长回文后缀、右边取最长回文前缀
static int longestDoublePalindromeBrute(const string& s) {
    int n = (int)s.size();
    int best = 0;
    for (int cut = 1; cut < n; cut++) {
        int a = 0, b = 0;
        // 最长回文后缀：起点越靠左越长，所以 l 从 0 往上找第一个满足的
        for (int l = 0; l <= cut - 1; l++) {
            if (isPal(s, l, cut - 1)) {
                a = cut - l;
                break;
            }
        }
        // 最长回文前缀：终点越靠右越长，所以 r 从 n-1 往下找
        for (int r = n - 1; r >= cut; r--) {
            if (isPal(s, cut, r)) {
                b = r - cut + 1;
                break;
            }
        }
        if (a > 0 && b > 0) best = max(best, a + b);
    }
    return best;
}

int main() {
    mt19937 rng(20261211);

    auto randStr = [&](int len, int sigma) {
        string t(len, 'a');
        for (int i = 0; i < len; i++) t[i] = char('a' + (int)(rng() % sigma));
        return t;
    };

    // ================= 题目1：最长回文子串 =================
    {
        // LeetCode 样例：只比长度，并检查返回的串确实是回文且是 s 的子串
        struct { const char* s; int len; } samples[] = {
            {"babad", 3}, {"cbbd", 2}, {"a", 1}, {"", 0}, {"abacdfgdcaba", 3},
            {"aaaa", 4}, {"abcba", 5}, {"forgeeksskeegfor", 10},
        };
        for (auto& c : samples) {
            string s = c.s;
            string got = Code01_LongestPalindromeSubstring::longestPalindrome(s);
            if ((int)got.size() != c.len) {
                printf("题目1 样例失败: s=%s got=%s len=%d 期望 %d\n",
                       s.c_str(), got.c_str(), (int)got.size(), c.len);
                return 1;
            }
            if (!isPal(got, 0, (int)got.size() - 1) || s.find(got) == string::npos) {
                printf("题目1 样例结果不是回文子串: s=%s got=%s\n", s.c_str(), got.c_str());
                return 1;
            }
        }
        // 随机对拍：只比长度（并列时哪个都算对），另外检查回文 + 子串
        for (int t = 0; t < 3000; t++) {
            int len = (int)(rng() % 40);
            string s = randStr(len, 2 + (int)(rng() % 2));
            string got = Code01_LongestPalindromeSubstring::longestPalindrome(s);
            int exp = longestPalLenBrute(s);
            if ((int)got.size() != exp) {
                printf("题目1 对拍失败: s=%s got=%s(%d) 期望长度 %d\n",
                       s.c_str(), got.c_str(), (int)got.size(), exp);
                return 1;
            }
            if (!got.empty() &&
                (!isPal(got, 0, (int)got.size() - 1) || s.find(got) == string::npos)) {
                printf("题目1 对拍结果不是回文子串: s=%s got=%s\n", s.c_str(), got.c_str());
                return 1;
            }
        }
        // 边界：长度 1000（MAXN = 1001 的上限）
        for (int t = 0; t < 5; t++) {
            string s = randStr(1000, 2);
            string got = Code01_LongestPalindromeSubstring::longestPalindrome(s);
            int exp = longestPalLenBrute(s);
            if ((int)got.size() != exp) {
                printf("题目1 边界失败: len=%d 期望 %d\n", (int)got.size(), exp);
                return 1;
            }
        }
        // 边界：长度 1000 全 a，答案就是整串
        {
            string s(1000, 'a');
            string got = Code01_LongestPalindromeSubstring::longestPalindrome(s);
            if (got.size() != 1000) {
                printf("题目1 全 a 边界失败: %d\n", (int)got.size());
                return 1;
            }
        }
        cout << "题目1 最长回文子串 ok\n";
    }

    // ================= 题目2：回文子串数量 =================
    {
        struct { const char* s; int ans; } samples[] = {
            {"abc", 3}, {"aaa", 6}, {"", 0}, {"a", 1}, {"abba", 6}, {"aaaa", 10},
        };
        for (auto& c : samples) {
            int got = Code02_NumberOfPalindromeSubstrings::countSubstrings(c.s);
            if (got != c.ans) {
                printf("题目2 样例失败: s=%s got=%d 期望 %d\n", c.s, got, c.ans);
                return 1;
            }
        }
        for (int t = 0; t < 3000; t++) {
            int len = (int)(rng() % 40);
            string s = randStr(len, 2 + (int)(rng() % 2));
            int got = Code02_NumberOfPalindromeSubstrings::countSubstrings(s);
            int exp = countPalBrute(s);
            if (got != exp) {
                printf("题目2 对拍失败: s=%s got=%d 期望 %d\n", s.c_str(), got, exp);
                return 1;
            }
        }
        // 边界：长度 1000，全 a 时数量 = n(n+1)/2
        {
            string s(1000, 'a');
            int got = Code02_NumberOfPalindromeSubstrings::countSubstrings(s);
            if (got != 1000 * 1001 / 2) {
                printf("题目2 全 a 边界失败: %d\n", got);
                return 1;
            }
            for (int t = 0; t < 5; t++) {
                string r = randStr(1000, 3);
                if (Code02_NumberOfPalindromeSubstrings::countSubstrings(r) != countPalBrute(r)) {
                    printf("题目2 边界失败\n");
                    return 1;
                }
            }
        }
        cout << "题目2 回文子串数量 ok\n";
    }

    // ================= 题目3：不重叠回文子串最多数目 =================
    {
        struct { const char* s; int k; int ans; } samples[] = {
            {"abaccdbbd", 3, 2},
            {"adbcda", 2, 0},
            {"aab", 1, 3},   // k=1 时每个字符都算一个回文，答案是 n
            {"aa", 2, 1},
            {"aaa", 1, 3},
            {"", 1, 0},
        };
        for (auto& c : samples) {
            int got = Code03_SplitMaximumPalindromes::maxPalindromes(c.s, c.k);
            if (got != c.ans) {
                printf("题目3 样例失败: s=%s k=%d got=%d 期望 %d\n", c.s, c.k, got, c.ans);
                return 1;
            }
        }
        for (int t = 0; t < 2000; t++) {
            int len = 1 + (int)(rng() % 40);
            string s = randStr(len, 2 + (int)(rng() % 2));
            int k = 1 + (int)(rng() % (len + 1));
            int got = Code03_SplitMaximumPalindromes::maxPalindromes(s, k);
            int exp = maxPalindromesBrute(s, k);
            if (got != exp) {
                printf("题目3 对拍失败: s=%s k=%d got=%d 期望 %d\n", s.c_str(), k, got, exp);
                return 1;
            }
        }
        // 边界：长度 2000（MAXN = 2001）
        for (int t = 0; t < 6; t++) {
            string s = randStr(2000, 2);
            int k = 1 + (int)(rng() % 2000);
            int got = Code03_SplitMaximumPalindromes::maxPalindromes(s, k);
            int exp = maxPalindromesBrute(s, k);
            if (got != exp) {
                printf("题目3 边界失败: k=%d got=%d 期望 %d\n", k, got, exp);
                return 1;
            }
        }
        // 边界：长度 2000 全 a，k=1 时最多 2000 段
        {
            string s(2000, 'a');
            int got = Code03_SplitMaximumPalindromes::maxPalindromes(s, 1);
            if (got != 2000) {
                printf("题目3 全 a 边界失败: %d\n", got);
                return 1;
            }
        }
        cout << "题目3 不重叠回文最多数目 ok\n";
    }

    // ================= 题目4：前 k 奇数回文长度乘积 =================
    {
        // 洛谷 P1659 官方样例：n=5, K=3, s="ababa" -> 5*3*3 = 45
        if (compute04("ababa", 3) != 45) {
            printf("题目4 官方样例失败\n");
            return 1;
        }
        for (int t = 0; t < 800; t++) {
            int len = 1 + (int)(rng() % 30);
            string s = randStr(len, 2);
            long long k = 1 + (long long)(rng() % (len + 5));
            int got = compute04(s, k);
            int exp = topKOddProductBrute(s, k);
            if (got != exp) {
                printf("题目4 对拍失败: s=%s k=%lld got=%d 期望 %d\n", s.c_str(), k, got, exp);
                return 1;
            }
        }
        // 边界：长度 1e6 全 a（P1659 的 n 上限是 1e6）
        // 前 3 名奇数长度依次是 999999、999997、999995，各有 1、2、3 个
        {
            int n = 1000000;
            string s(n, 'a');
            const long long MOD = 19930726;
            {
                int got = compute04(s, 1);
                if (got != 999999 % MOD) {
                    printf("题目4 边界 k=1 失败: %d\n", got);
                    return 1;
                }
            }
            {
                // 长度 L 的奇数回文子串在全 a 串里有 n-L+1 个：
                // 999999 有两个，所以前 3 名是 999999、999999、999997
                int got = compute04(s, 3);
                long long exp = 999999LL * 999999 % MOD * 999997 % MOD;
                if (got != (int)exp) {
                    printf("题目4 边界 k=3 失败: %d 期望 %lld\n", got, exp);
                    return 1;
                }
            }
            {
                // 个数不够 -> -1（K 的上限是 1e12）
                int got = compute04(s, (long long)1e12);
                if (got != -1) {
                    printf("题目4 边界 k 过大失败: %d\n", got);
                    return 1;
                }
            }
            {
                // 全 a 时奇数回文子串总数 = sum_{奇数 L} (n - L + 1)
                long long total = 0;
                for (int i = 1; i <= n; i += 2) total += (long long)(n - i + 1);
                int got = compute04(s, total);
                if (got == -1) {
                    printf("题目4 边界 k=总数 失败: 返回 -1\n");
                    return 1;
                }
                int got2 = compute04(s, total + 1);
                if (got2 != -1) {
                    printf("题目4 边界 k=总数+1 失败: %d\n", got2);
                    return 1;
                }
            }
        }
        cout << "题目4 前 k 奇数回文长度乘积 ok\n";
    }

    // ================= 题目5：最长双回文串 =================
    {
        struct { const char* s; int ans; } samples[] = {
            {"aabb", 4}, {"abb", 3}, {"a", 0}, {"aa", 2}, {"ab", 2},
            {"abcd", 2}, {"abcba", 4},     // "abcba" 整串不能分成两段回文，"bcba" = "bcb"+"a" 才是 4
            {"aabbaa", 5},                 // 整串切不成，"aabba" = "a"+"abba" 是 5
        };
        for (auto& c : samples) {
            int got = Code05_LongestDoublePalindrome::compute(c.s);
            if (got != c.ans) {
                printf("题目5 样例失败: s=%s got=%d 期望 %d\n", c.s, got, c.ans);
                return 1;
            }
        }
        // 洛谷 P4555 官方样例：aacaabbacabb = "aacaa" + "bbacabb" -> 12
        if (Code05_LongestDoublePalindrome::compute("aacaabbacabb") != 12) {
            printf("题目5 官方样例失败\n");
            return 1;
        }
        for (int t = 0; t < 3000; t++) {
            int len = 1 + (int)(rng() % 16);
            string s = randStr(len, 2 + (int)(rng() % 2));
            int got = Code05_LongestDoublePalindrome::compute(s);
            int exp = longestDoublePalindromeBrute(s);
            if (got != exp) {
                printf("题目5 对拍失败: s=%s got=%d 期望 %d\n", s.c_str(), got, exp);
                return 1;
            }
        }
        // 边界：长度 100000（MAXN = 100002），全 a 时双回文串就是整串
        {
            int n = 100000;
            string s(n, 'a');
            int got = Code05_LongestDoublePalindrome::compute(s);
            if (got != n) {
                printf("题目5 全 a 边界失败: %d 期望 %d\n", got, n);
                return 1;
            }
        }
        // 边界：长度 100000 随机串，只检查不越界且答案合法（0 <= ans <= n 且为偶数? 不必偶数）
        {
            string s = randStr(100000, 2);
            int got = Code05_LongestDoublePalindrome::compute(s);
            if (got < 0 || got > 100000) {
                printf("题目5 随机边界失败: %d\n", got);
                return 1;
            }
            // 再加一条独立校验：交替串 "abab..." 的答案必然是 n（每个 "a"、"b" 都是回文）
            string alt;
            alt.reserve(100000);
            for (int i = 0; i < 100000; i++) alt.push_back(i % 2 == 0 ? 'a' : 'b');
            if (Code05_LongestDoublePalindrome::compute(alt) != 100000) {
                printf("题目5 交替串边界失败\n");
                return 1;
            }
        }
        cout << "题目5 最长双回文串 ok\n";
    }

    cout << "all pass\n";
    return 0;
}