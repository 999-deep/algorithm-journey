// ============================================================
// 第 067 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：6 个 cpp 的暴力对拍 + 题目最大数据边界检查
//   Code01_MinimumPathSum                : 路径全枚举对拍；200x200 全 200 边界
//   Code02_WordSearch                    : 独立 bool 标记版 DFS 对拍；6x6 全 'a' 边界
//   Code03_LongestCommonSubsequence      : 子序列全枚举对拍；n=m=1000 交叉验证
//   Code04_LongestPalindromicSubsequence : 子序列全枚举（判回文）对拍；n=1000 交叉验证
//   Code05_NodenHeightNotLargerThanm     : 枚举所有树形的括号串独立计数；n=m=50 三版互拍
//   Code06_LongestIncreasingPath         : 按值排序的拓扑 DP 独立实现在对拍；200x200 规模
// ============================================================
#define NO_MAIN
#include "Code01_MinimumPathSum.cpp"
#include "Code02_WordSearch.cpp"
#include "Code03_LongestCommonSubsequence.cpp"
#include "Code04_LongestPalindromicSubsequence.cpp"
#include "Code05_NodenHeightNotLargerThanm.cpp"
#include "Code06_LongestIncreasingPath.cpp"

#include <random>
#include <set>
#include <functional>

static std::mt19937 rng(67);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

static int checks = 0;
static void check(bool ok, const char* what, int a = -1, int b = -1) {
    checks++;
    if (!ok) {
        std::cout << "FAIL: " << what << " (" << a << "," << b << ")\n";
        std::exit(1);
    }
}

// ============================================================
// Code01 最小路径和：独立暴力——枚举所有向右/向下走法
// ============================================================
static int bruteMinPathSum(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int best = INT_MAX;
    std::function<void(int, int, int)> dfs = [&](int i, int j, int sum) {
        sum += g[i][j];
        if (i == n - 1 && j == m - 1) {
            best = std::min(best, sum);
            return;
        }
        if (i + 1 < n) dfs(i + 1, j, sum);
        if (j + 1 < m) dfs(i, j + 1, sum);
    };
    dfs(0, 0, 0);
    return best;
}

// ============================================================
// Code02 单词搜索：独立暴力——用 bool 数组标记「已用过」
// ============================================================
static bool refExist(std::vector<std::vector<char>> b, const std::string& w) {
    int n = (int)b.size(), m = (int)b[0].size();
    std::vector<std::vector<bool>> used(n, std::vector<bool>(m, false));
    std::function<bool(int, int, int)> go = [&](int i, int j, int k) -> bool {
        if (k == (int)w.size()) return true;
        if (i < 0 || i >= n || j < 0 || j >= m || used[i][j] || b[i][j] != w[k]) return false;
        used[i][j] = true;
        bool ok = go(i - 1, j, k + 1) || go(i + 1, j, k + 1)
                || go(i, j - 1, k + 1) || go(i, j + 1, k + 1);
        used[i][j] = false;
        return ok;
    };
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (go(i, j, 0)) return true;
        }
    }
    return false;
}

// ============================================================
// Code03 最长公共子序列：独立暴力——枚举 s1 的全部子序列
// ============================================================
static bool isSubseq(const std::string& sub, const std::string& t) {
    size_t p = 0;
    for (char c : t) {
        if (p < sub.size() && sub[p] == c) p++;
    }
    return p == sub.size();
}

static int bruteLCS(const std::string& a, const std::string& b) {
    int n = (int)a.size();
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        std::string sub;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) sub += a[i];
        }
        if ((int)sub.size() > best && isSubseq(sub, b)) best = (int)sub.size();
    }
    return best;
}

// ============================================================
// Code04 最长回文子序列：独立暴力——枚举全部子序列并判回文
// ============================================================
static bool isPalindrome(const std::string& s) {
    for (int i = 0, j = (int)s.size() - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}

static int bruteLPS(const std::string& a) {
    int n = (int)a.size();
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        std::string sub;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) sub += a[i];
        }
        if ((int)sub.size() > best && isPalindrome(sub)) best = (int)sub.size();
    }
    return best;
}

// ============================================================
// Code05 二叉树计数：独立暴力——枚举所有树形（括号串去重）再按高度筛
// ============================================================
static const std::set<std::string>& allShapes(int n) {
    static std::vector<std::set<std::string>> cache(9);
    static std::vector<bool> done(9, false);
    if (!done[n]) {
        done[n] = true;
        if (n == 0) {
            cache[0].insert("#");
        } else {
            for (int k = 0; k < n; k++) {
                for (const auto& L : allShapes(k)) {
                    for (const auto& R : allShapes(n - k - 1)) {
                        cache[n].insert("(" + L + R + ")");
                    }
                }
            }
        }
    }
    return cache[n];
}

// 空树高度 0；非空树高度 1 + max(左高, 右高)
static int treeHeight(const std::string& s) {
    if (s == "#") return 0;
    int depth = 0, split = -1;
    // 去掉最外层括号后，找到左右子树的分界（深度归 0 处）
    for (int i = 1; i < (int)s.size() - 1; i++) {
        if (s[i] == '(') depth++;
        if (s[i] == ')') depth--;
        if (depth == 0) { split = i; break; }
    }
    return 1 + std::max(treeHeight(s.substr(1, split)), treeHeight(s.substr(split + 1, (int)s.size() - split - 2)));
}

static int bruteTreeCount(int n, int m) {
    int cnt = 0;
    for (const auto& s : allShapes(n)) {
        if (treeHeight(s) <= m) cnt++;
    }
    return cnt;
}

// ============================================================
// Code06 最长递增路径：独立实现——按值升序做拓扑 DP
// ============================================================
static int refLongestIncreasingPath(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    std::vector<std::array<int, 3>> cells;
    cells.reserve((size_t)n * m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cells.push_back({ g[i][j], i, j });
        }
    }
    std::sort(cells.begin(), cells.end());
    std::vector<std::vector<int>> dp(n, std::vector<int>(m, 1));
    static const int dx[4] = { -1, 1, 0, 0 };
    static const int dy[4] = { 0, 0, -1, 1 };
    int ans = 0;
    for (const auto& c : cells) {
        int v = c[0], i = c[1], j = c[2];
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < n && y >= 0 && y < m && g[x][y] < v) {
                dp[i][j] = std::max(dp[i][j], dp[x][y] + 1);
            }
        }
        ans = std::max(ans, dp[i][j]);
    }
    return ans;
}

int main() {
    // ---------------- Code01：小数据四版对拍 ----------------
    for (int t = 0; t < 400; t++) {
        int n = rnd(1, 5), m = rnd(1, 5);
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 9);
        }
        int ref = bruteMinPathSum(g);
        check(Code01_MinimumPathSum::minPathSum1(g) == ref, "minPathSum1", n, m);
        check(Code01_MinimumPathSum::minPathSum2(g) == ref, "minPathSum2", n, m);
        check(Code01_MinimumPathSum::minPathSum3(g) == ref, "minPathSum3", n, m);
        check(Code01_MinimumPathSum::minPathSum4(g) == ref, "minPathSum4", n, m);
    }
    // 1xN / Nx1 边界
    for (int t = 0; t < 20; t++) {
        int m = rnd(1, 30);
        std::vector<std::vector<int>> row(1, std::vector<int>(m));
        for (int j = 0; j < m; j++) row[0][j] = rnd(0, 9);
        int ref = 0;
        for (int j = 0; j < m; j++) ref += row[0][j];
        check(Code01_MinimumPathSum::minPathSum1(row) == ref, "minPathSum1-row", 1, m);
        check(Code01_MinimumPathSum::minPathSum4(row) == ref, "minPathSum4-row", 1, m);
        std::vector<std::vector<int>> col(m, std::vector<int>(1));
        for (int i = 0; i < m; i++) col[i][0] = row[0][i];
        check(Code01_MinimumPathSum::minPathSum2(col) == ref, "minPathSum2-col", m, 1);
        check(Code01_MinimumPathSum::minPathSum3(col) == ref, "minPathSum3-col", m, 1);
    }
    // 最大规模：200x200，全 200 -> 399 个格子 * 200
    {
        int n = 200, m = 200;
        std::vector<std::vector<int>> g(n, std::vector<int>(m, 200));
        int expect = 399 * 200;
        check(Code01_MinimumPathSum::minPathSum2(g) == expect, "minPathSum2-200", n, m);
        check(Code01_MinimumPathSum::minPathSum3(g) == expect, "minPathSum3-200", n, m);
        check(Code01_MinimumPathSum::minPathSum4(g) == expect, "minPathSum4-200", n, m);
        // 随机 200x200，三版互拍
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 200);
        }
        int a = Code01_MinimumPathSum::minPathSum2(g);
        check(Code01_MinimumPathSum::minPathSum3(g) == a, "minPathSum3-200r", n, m);
        check(Code01_MinimumPathSum::minPathSum4(g) == a, "minPathSum4-200r", n, m);
    }
    std::cout << "Code01 ok\n";

    // ---------------- Code02：小数据对拍 ----------------
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 3), m = rnd(1, 3);
        std::vector<std::vector<char>> b(n, std::vector<char>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) b[i][j] = (char)('a' + rnd(0, 2));
        }
        int len = rnd(1, 5);
        std::string w;
        for (int k = 0; k < len; k++) w += (char)('a' + rnd(0, 2));
        bool ref = refExist(b, w);
        std::vector<std::vector<char>> copy = b;
        check(Code02_WordSearch::exist(copy, w) == ref, "wordSearch", t, len);
        // 原实现必须把 board 复原
        check(copy == b, "wordSearch-restore", t, len);
    }
    // 长度 1 的单词 + 单格棋盘
    {
        std::vector<std::vector<char>> b(1, std::vector<char>(1, 'z'));
        check(Code02_WordSearch::exist(b, "z"), "wordSearch-single", 1, 1);
        check(!Code02_WordSearch::exist(b, "y"), "wordSearch-single-no", 1, 2);
        check(!Code02_WordSearch::exist(b, "zz"), "wordSearch-single-long", 1, 3);
    }
    // 最大规模：6x6 全 'a'，单词 15 个 'a'（LeetCode 上限 m,n<=6, len<=15）
    {
        int n = 6, m = 6;
        std::vector<std::vector<char>> b(n, std::vector<char>(m, 'a'));
        std::string w(15, 'a');
        check(Code02_WordSearch::exist(b, w), "wordSearch-6x6-a", n, m);
        // 棋盘复原
        check(b[0][0] == 'a' && b[5][5] == 'a', "wordSearch-6x6-restore", n, m);
    }
    // 同一个单元格不能重复使用：2x2 全 'a'，最多走 4 格
    {
        std::vector<std::vector<char>> b(2, std::vector<char>(2, 'a'));
        check(Code02_WordSearch::exist(b, "aaaa"), "wordSearch-2x2-4", 2, 2);
        check(!Code02_WordSearch::exist(b, "aaaaa"), "wordSearch-2x2-5", 2, 2);
        check(b[1][1] == 'a', "wordSearch-2x2-restore", 2, 2);
    }
    // 棋盘上真有一条蛇形长路径（格子字符互不相同，搜索被强剪枝）
    {
        int n = 6, m = 6;
        const std::string alpha = "abcdefghijklmnopqrstuvwxyz0123456789";  // 36 个互不相同的字符
        std::vector<std::vector<char>> b(n, std::vector<char>(m, 'a'));
        std::string w;
        // 蛇形：偶数行从左到右，奇数行从右到左
        for (int i = 0; i < n; i++) {
            for (int t = 0; t < m; t++) {
                int j = (i % 2 == 0) ? t : (m - 1 - t);
                b[i][j] = alpha[i * m + t];
                w += b[i][j];
            }
        }
        check(Code02_WordSearch::exist(b, w), "wordSearch-snake", n, (int)w.size());
        std::string bad = w;
        bad[bad.size() - 1] = '#';
        check(!Code02_WordSearch::exist(b, bad), "wordSearch-snake-no", n, (int)bad.size());
    }
    std::cout << "Code02 ok\n";

    // ---------------- Code03：小数据五版对拍 ----------------
    for (int t = 0; t < 400; t++) {
        int n = rnd(0, 10), m = rnd(0, 10);
        std::string a, b;
        for (int i = 0; i < n; i++) a += (char)('a' + rnd(0, 2));
        for (int j = 0; j < m; j++) b += (char)('a' + rnd(0, 2));
        int ref = bruteLCS(a, b);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence1(a, b) == ref, "lcs1", n, m);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence2(a, b) == ref, "lcs2", n, m);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence3(a, b) == ref, "lcs3", n, m);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence4(a, b) == ref, "lcs4", n, m);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5(a, b) == ref, "lcs5", n, m);
    }
    // 空串 / 完全不同 / 完全相同 / 一方是另一方子序列
    {
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence4("", "") == 0, "lcs-empty", 0, 0);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5("", "abc") == 0, "lcs-empty2", 0, 3);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence4("abc", "def") == 0, "lcs-none", 3, 3);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence4("abcde", "abcde") == 5, "lcs-same", 5, 5);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5("ace", "abcde") == 3, "lcs-sub", 3, 5);
        // 短串在前 / 长串在前，测空间压缩里的换串分支
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5("abcde", "ace") == 3, "lcs-sub-swap", 5, 3);
    }
    // 最大规模：n=m=1000
    {
        std::string a, b;
        for (int i = 0; i < 1000; i++) a += (char)('a' + rnd(0, 3));
        for (int i = 0; i < 1000; i++) b += (char)('a' + rnd(0, 3));
        int x = Code03_LongestCommonSubsequence::longestCommonSubsequence4(a, b);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5(a, b) == x, "lcs5-1000", 1000, 1000);
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence3(a, b) == x, "lcs3-1000", 1000, 1000);
        std::string same(1000, 'a');
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5(same, same) == 1000, "lcs-same1000", 1000, 1000);
        std::string other(1000, 'y');
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence4(same, other) == 0, "lcs-none1000", 1000, 1000);
    }
    std::cout << "Code03 ok\n";

    // ---------------- Code04：小数据四版对拍 ----------------
    for (int t = 0; t < 400; t++) {
        int n = rnd(1, 12);
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rnd(0, 2));
        int ref = bruteLPS(s);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq1(s) == ref, "lps1", n, ref);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq2(s) == ref, "lps2", n, ref);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq3(s) == ref, "lps3", n, ref);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq4(s) == ref, "lps4", n, ref);
    }
    // 边界：单字符、两字符相同/不同、全同、严格无回文（abab... 仍有长度 1）
    {
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq4("a") == 1, "lps-one", 1, 1);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq3("aa") == 2, "lps-aa", 2, 2);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq3("ab") == 1, "lps-ab", 2, 1);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq4("ab") == 1, "lps-ab4", 2, 1);
        std::string s(500, 'x');
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq4(s) == 500, "lps-all500", 500, 500);
    }
    // 最大规模：n=1000
    {
        int n = 1000;
        std::string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rnd(0, 3));
        int a = Code04_LongestPalindromicSubsequence::longestPalindromeSubseq3(s);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq4(s) == a, "lps4-1000", n, a);
        check(Code04_LongestPalindromicSubsequence::longestPalindromeSubseq2(s) == a, "lps2-1000", n, a);
        // 交叉验证：最长回文子序列 == s 与 reverse(s) 的最长公共子序列
        std::string r(s.rbegin(), s.rend());
        check(Code03_LongestCommonSubsequence::longestCommonSubsequence5(s, r) == a, "lps-vs-lcs-1000", n, a);
    }
    std::cout << "Code04 ok\n";

    // ---------------- Code05：小数据枚举树形对拍 ----------------
    for (int n = 0; n <= 7; n++) {
        for (int m = 0; m <= 5; m++) {
            int ref = bruteTreeCount(n, m);
            check(Code05_NodenHeightNotLargerThanm::compute1(n, m) == ref, "tree1", n, m);
            check(Code05_NodenHeightNotLargerThanm::compute3(n, m) == ref, "tree3", n, m);
            if (m >= 1) {
                check(Code05_NodenHeightNotLargerThanm::compute2(n, m) == ref, "tree2", n, m);
            }
        }
    }
    // 卡特兰数校验：m 足够大时，n 个节点的树形数就是第 n 个卡特兰数
    {
        long long cat[9] = { 1, 1, 2, 5, 14, 42, 132, 429, 1430 };
        for (int n = 0; n <= 8; n++) {
            int m = n + 1;   // 高度上限给够（n 个节点最高 n 层）
            check(Code05_NodenHeightNotLargerThanm::compute2(n, m) == (int)cat[n], "tree-catalan2", n, m);
            check(Code05_NodenHeightNotLargerThanm::compute3(n, m) == (int)cat[n], "tree-catalan3", n, m);
            check(Code05_NodenHeightNotLargerThanm::compute1(n, m) == (int)cat[n], "tree-catalan1", n, m);
        }
    }
    // 最大规模：n=m=50（牛客上限），三版互拍
    {
        int n = 50, m = 50;
        int a = Code05_NodenHeightNotLargerThanm::compute1(n, m);
        check(Code05_NodenHeightNotLargerThanm::compute2(n, m) == a, "tree2-50", n, m);
        check(Code05_NodenHeightNotLargerThanm::compute3(n, m) == a, "tree3-50", n, m);
        check(a >= 0 && a < 1000000007, "tree-mod-range", n, a);
        // 全表互拍：0<=n<=50, 1<=m<=50
        for (int i = 0; i <= 50; i++) {
            for (int j = 1; j <= 50; j++) {
                check(Code05_NodenHeightNotLargerThanm::compute2(i, j)
                      == Code05_NodenHeightNotLargerThanm::compute3(i, j), "tree2-3", i, j);
                check(Code05_NodenHeightNotLargerThanm::compute1(i, j)
                      == Code05_NodenHeightNotLargerThanm::compute3(i, j), "tree1-3", i, j);
            }
        }
    }
    std::cout << "Code05 ok\n";

    // ---------------- Code06：小数据对拍 ----------------
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 3), m = rnd(1, 3);
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 9);
        }
        int ref = refLongestIncreasingPath(g);
        check(Code06_LongestIncreasingPath::longestIncreasingPath1(g) == ref, "lip1", n, m);
        check(Code06_LongestIncreasingPath::longestIncreasingPath2(g) == ref, "lip2", n, m);
    }
    // 全相同 -> 1；行优先严格递减 -> 反着从 (n-1,m-1) 往 (0,0) 走就是最长递增路径，长 n+m-1
    {
        std::vector<std::vector<int>> g(3, std::vector<int>(3, 7));
        check(Code06_LongestIncreasingPath::longestIncreasingPath2(g) == 1, "lip-flat", 3, 3);
        std::vector<std::vector<int>> d(3, std::vector<int>(3));
        for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) d[i][j] = 9 - (i * 3 + j);
        check(Code06_LongestIncreasingPath::longestIncreasingPath2(d) == 5, "lip-desc", 3, 5);
        check(Code06_LongestIncreasingPath::longestIncreasingPath2(d) == refLongestIncreasingPath(d), "lip-desc-ref", 3, 5);
    }
    // 最大规模：200x200 随机（矩阵上限），与独立拓扑 DP 对拍
    {
        int n = 200, m = 200;
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1000000);
        }
        int ref = refLongestIncreasingPath(g);
        check(Code06_LongestIncreasingPath::longestIncreasingPath2(g) == ref, "lip2-200", n, m);
    }
    // 最坏递归深度：60x60 蛇形递增（把 1..3600 按蛇形铺满，整条蛇就是一条递增路径），答案 3600
    {
        int n = 60, m = 60;
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int idx = (i % 2 == 0) ? (i * m + j) : (i * m + (m - 1 - j));
                g[i][j] = idx;
            }
        }
        check(Code06_LongestIncreasingPath::longestIncreasingPath2(g) == n * m, "lip-snake", n, m);
        check(refLongestIncreasingPath(g) == n * m, "lip-snake-ref", n, m);
    }
    std::cout << "Code06 ok\n";

    std::cout << "all pass  (" << checks << " checks)\n";
    return 0;
}