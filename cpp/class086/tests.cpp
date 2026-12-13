// ============================================================
// 第 086 集【必备】动态规划中得到具体决策方案的技巧  ·  tests.cpp
// 小数据暴力对拍 + 最大数据边界检查
//   Code01_LCS            : 与「枚举所有子序列求最长公共子序列」对拍
//   Code02_SmallestTeam   : 与「枚举人员子集求最小覆盖」对拍（大边界用独立的状态压缩迭代 dp）
//   Code03_LIS            : 与「枚举所有递增子序列取字典序最小」对拍 + 独立 O(nlogn) 长度校验
//   Code04_Diving1/2      : 与「枚举工具子集」对拍，两个版本互相交叉验证
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_LCS.cpp"
#include "Code02_SmallestSufficientTeam.cpp"
#include "Code03_LIS.cpp"
#include "Code04_Diving1.cpp"
#include "Code04_Diving2.cpp"

#include <random>

static std::mt19937 rng(20261211u);
static long long checks = 0;

static void check(bool ok, const std::string& msg) {
    if (!ok) {
        std::cout << "FAIL: " << msg << std::endl;
        std::exit(1);
    }
    ++checks;
}

static int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

// ------------------------------------------------------------
// Code01_LCS
// ------------------------------------------------------------
static bool isSubseq(const std::string& s, const std::string& t) {
    size_t p = 0;
    for (char c : t) {
        if (p < s.size() && s[p] == c) {
            ++p;
        }
    }
    return p == s.size();
}

// 独立实现：滚动数组求 LCS 长度
static int lcsLen(const std::string& a, const std::string& b) {
    int n = (int) a.size(), m = (int) b.size();
    std::vector<int> prev(m + 1, 0), cur(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                cur[j] = prev[j - 1] + 1;
            } else {
                cur[j] = std::max(prev[j], cur[j - 1]);
            }
        }
        std::swap(prev, cur);
        std::fill(cur.begin(), cur.end(), 0);
    }
    return prev[m];
}

static void testLCS() {
    // 小数据：枚举 a 的所有子序列，找最长的且是 b 子序列的
    for (int iter = 0; iter < 2000; iter++) {
        int n = rnd(1, 8), m = rnd(1, 8);
        std::string a, b;
        for (int i = 0; i < n; i++) a += (char) ('a' + rnd(0, 2));
        for (int i = 0; i < m; i++) b += (char) ('a' + rnd(0, 2));
        std::string best;
        for (int mask = 0; mask < (1 << n); mask++) {
            std::string sub;
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) sub += a[i];
            }
            if ((int) sub.size() > (int) best.size() && isSubseq(sub, b)) {
                best = sub;
            }
        }
        Code01_LCS::s1 = a;
        Code01_LCS::s2 = b;
        Code01_LCS::n = n;
        Code01_LCS::m = m;
        Code01_LCS::k = 0;
        Code01_LCS::lcs();
        check(Code01_LCS::k == (int) best.size(), "LCS 长度不对 a=" + a + " b=" + b);
        std::string got(Code01_LCS::ans, Code01_LCS::ans + Code01_LCS::k);
        check(isSubseq(got, a) && isSubseq(got, b), "LCS 结果不是公共子序列 a=" + a + " b=" + b);
    }

    // 边界：5000 + 5000，结果长度与独立实现一致，且确实按序出现
    {
        std::string a, b;
        for (int i = 0; i < 5000; i++) a += (char) ('a' + rnd(0, 1));
        for (int i = 0; i < 5000; i++) b += (char) ('a' + rnd(0, 1));
        Code01_LCS::s1 = a;
        Code01_LCS::s2 = b;
        Code01_LCS::n = (int) a.size();
        Code01_LCS::m = (int) b.size();
        Code01_LCS::lcs();
        check(Code01_LCS::k == lcsLen(a, b), "LCS 大边界长度不对");
        std::string got(Code01_LCS::ans, Code01_LCS::ans + Code01_LCS::k);
        check(isSubseq(got, a) && isSubseq(got, b), "LCS 大边界结果不是公共子序列");
    }
    // 边界：完全无公共字符 -> k == 0
    {
        Code01_LCS::s1 = std::string(3000, 'a');
        Code01_LCS::s2 = std::string(3000, 'b');
        Code01_LCS::n = 3000;
        Code01_LCS::m = 3000;
        Code01_LCS::lcs();
        check(Code01_LCS::k == 0, "LCS 无公共字符时应该 k==0");
    }
    // 边界：完全相同 -> 输出原串（长度 5000）
    {
        std::string a(5000, 'z');
        Code01_LCS::s1 = a;
        Code01_LCS::s2 = a;
        Code01_LCS::n = 5000;
        Code01_LCS::m = 5000;
        Code01_LCS::lcs();
        check(Code01_LCS::k == 5000, "LCS 相同串长度不对");
        check(std::string(Code01_LCS::ans, Code01_LCS::ans + Code01_LCS::k) == a, "LCS 相同串结果不对");
    }
}

// ------------------------------------------------------------
// Code02_SmallestSufficientTeam
// ------------------------------------------------------------
static std::vector<int> arrOf(const std::vector<std::string>& skills,
                              const std::vector<std::vector<std::string>>& people) {
    std::unordered_map<std::string, int> id;
    for (int i = 0; i < (int) skills.size(); i++) id[skills[i]] = i;
    std::vector<int> arr(people.size(), 0);
    for (int i = 0; i < (int) people.size(); i++) {
        for (const std::string& s : people[i]) {
            auto it = id.find(s);
            if (it != id.end()) arr[i] |= 1 << it->second;
        }
    }
    return arr;
}

static void testTeam() {
    // 小数据：枚举人员子集
    for (int iter = 0; iter < 800; iter++) {
        int n = rnd(1, 5);
        int m = rnd(1, 9);
        std::vector<std::string> skills;
        for (int i = 0; i < n; i++) skills.push_back("s" + std::to_string(i));
        std::vector<std::vector<std::string>> people(m);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (rnd(0, 1)) people[i].push_back(skills[j]);
            }
        }
        // 保证有解：0 号人全会
        people[0] = skills;
        std::vector<int> arr = arrOf(skills, people);
        int full = (1 << n) - 1;
        int bestSize = INT_MAX;
        for (int mask = 0; mask < (1 << m); mask++) {
            int s = 0, cnt = 0;
            for (int i = 0; i < m; i++) {
                if (mask >> i & 1) {
                    s |= arr[i];
                    cnt++;
                }
            }
            if (s == full) bestSize = std::min(bestSize, cnt);
        }
        std::vector<int> ans = Code02_SmallestSufficientTeam::smallestSufficientTeam(skills, people);
        check((int) ans.size() == bestSize, "团队规模不是最小, n=" + std::to_string(n) + " m=" + std::to_string(m));
        int s = 0;
        for (int i = 0; i < (int) ans.size(); i++) {
            check(ans[i] >= 0 && ans[i] < m, "团队编号越界");
            check(i == 0 || ans[i] > ans[i - 1], "团队编号重复或乱序");
            s |= arr[ans[i]];
        }
        check(s == full, "团队没有覆盖全部技能");
    }

    // 大边界：16 项技能 + 60 人，用独立的状态压缩迭代 dp 校验最小人数
    {
        int n = 16, m = 60;
        std::vector<std::string> skills;
        for (int i = 0; i < n; i++) skills.push_back("k" + std::to_string(i));
        std::vector<std::vector<std::string>> people(m);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (rnd(0, 2) == 0) people[i].push_back(skills[j]);
            }
        }
        people[0] = skills;
        std::vector<int> arr = arrOf(skills, people);
        int full = (1 << n) - 1;
        std::vector<int> best(1 << n, INT_MAX);
        best[0] = 0;
        for (int i = 0; i < m; i++) {
            std::vector<int> nxt = best;
            for (int s = 0; s < (1 << n); s++) {
                if (best[s] == INT_MAX) continue;
                int t = s | arr[i];
                if (best[s] + 1 < nxt[t]) nxt[t] = best[s] + 1;
            }
            best.swap(nxt);
        }
        check(best[full] != INT_MAX, "大边界数据无解");
        std::vector<int> ans = Code02_SmallestSufficientTeam::smallestSufficientTeam(skills, people);
        check((int) ans.size() == best[full], "大边界团队规模不是最小");
        int s = 0;
        for (int idx : ans) s |= arr[idx];
        check(s == full, "大边界团队没有覆盖全部技能");
    }
}

// ------------------------------------------------------------
// Code03_LIS
// ------------------------------------------------------------
static void testLIS() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 11);
        std::vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = rnd(1, 8);
        // 暴力：枚举所有严格递增子序列，取最长，长度相同取字典序最小（按数字整体比较）
        int bestLen = 0;
        std::vector<int> bestSeq;
        for (int mask = 0; mask < (1 << n); mask++) {
            std::vector<int> seq;
            bool ok = true;
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) {
                    if (!seq.empty() && seq.back() >= nums[i]) {
                        ok = false;
                        break;
                    }
                    seq.push_back(nums[i]);
                }
            }
            if (!ok) continue;
            if ((int) seq.size() > bestLen || ((int) seq.size() == bestLen && seq < bestSeq)) {
                bestLen = (int) seq.size();
                bestSeq = seq;
            }
        }
        Code03_LIS::n = n;
        for (int i = 0; i < n; i++) Code03_LIS::nums[i] = nums[i];
        Code03_LIS::lis();
        check(Code03_LIS::k == bestLen, "LIS 长度不对");
        std::vector<int> got(Code03_LIS::ans, Code03_LIS::ans + Code03_LIS::k);
        check(got == bestSeq, "LIS 字典序最小的方案不对");
    }

    // 边界：n = 100000，全递增 / 全递减 / 随机，长度用独立 O(nlogn) 校验
    {
        const int n = 100000;
        // 全递增
        for (int i = 0; i < n; i++) Code03_LIS::nums[i] = i + 1;
        Code03_LIS::n = n;
        Code03_LIS::lis();
        check(Code03_LIS::k == n, "LIS 全递增长度不对");
        for (int i = 0; i < n; i++) check(Code03_LIS::ans[i] == i + 1, "LIS 全递增方案不对");
    }
    {
        const int n = 100000;
        for (int i = 0; i < n; i++) Code03_LIS::nums[i] = n - i;
        Code03_LIS::n = n;
        Code03_LIS::lis();
        check(Code03_LIS::k == 1, "LIS 全递减长度应为 1");
        check(Code03_LIS::ans[0] == 1, "LIS 全递减应取最小的那个数");
    }
    {
        const int n = 100000;
        std::vector<int> tails;  // 独立的耐心排序求 LIS 长度
        for (int i = 0; i < n; i++) {
            Code03_LIS::nums[i] = rnd(1, 1000000000);
            auto it = std::lower_bound(tails.begin(), tails.end(), Code03_LIS::nums[i]);
            if (it == tails.end()) tails.push_back(Code03_LIS::nums[i]);
            else *it = Code03_LIS::nums[i];
        }
        Code03_LIS::n = n;
        Code03_LIS::lis();
        check(Code03_LIS::k == (int) tails.size(), "LIS 随机大边界长度不对");
        // 结果必须严格递增，且是 nums 的子序列
        std::vector<int> got(Code03_LIS::ans, Code03_LIS::ans + Code03_LIS::k);
        for (int i = 1; i < (int) got.size(); i++) check(got[i] > got[i - 1], "LIS 大边界结果不递增");
        size_t p = 0;
        for (int i = 0; i < n && p < got.size(); i++) {
            if (Code03_LIS::nums[i] == got[p]) p++;
        }
        check(p == got.size(), "LIS 大边界结果不是子序列");
    }
}

// ------------------------------------------------------------
// Code04_Diving1 / Code04_Diving2
// ------------------------------------------------------------
struct DiveRes {
    int best;
    std::string path;
};

static DiveRes diveBrute(int m, int v, int n, const std::vector<int>& a,
                         const std::vector<int>& b, const std::vector<int>& c) {
    DiveRes res{0, ""};
    for (int mask = 0; mask < (1 << n); mask++) {
        int sa = 0, sb = 0, sc = 0;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                sa += a[i + 1];
                sb += b[i + 1];
                sc += c[i + 1];
            }
        }
        if (sa > m || sb > v) continue;
        std::string p;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                if (!p.empty()) p += ' ';
                p += std::to_string(i + 1);
            }
        }
        if (sc > res.best) {
            res.best = sc;
            res.path = p;
        } else if (sc == res.best) {
            if (!p.empty() && (res.path.empty() || p < res.path)) {
                res.path = p;
            }
        }
    }
    return res;
}

static void runDiving1(int m, int v, int n, const std::vector<int>& a,
                       const std::vector<int>& b, const std::vector<int>& c, int& best, std::string& path) {
    Code04_Diving1::m = m;
    Code04_Diving1::v = v;
    Code04_Diving1::n = n;
    for (int i = 1; i <= n; i++) {
        Code04_Diving1::a[i] = a[i];
        Code04_Diving1::b[i] = b[i];
        Code04_Diving1::c[i] = c[i];
    }
    Code04_Diving1::build();
    Code04_Diving1::compute();
    best = Code04_Diving1::dp[n][m][v];
    path = Code04_Diving1::path[n][m][v];
}

static void runDiving2(int m, int v, int n, const std::vector<int>& a,
                       const std::vector<int>& b, const std::vector<int>& c, int& best, std::string& path) {
    Code04_Diving2::m = m;
    Code04_Diving2::v = v;
    Code04_Diving2::n = n;
    for (int i = 1; i <= n; i++) {
        Code04_Diving2::a[i] = a[i];
        Code04_Diving2::b[i] = b[i];
        Code04_Diving2::c[i] = c[i];
    }
    Code04_Diving2::build();
    Code04_Diving2::compute();
    best = Code04_Diving2::dp[m][v];
    path = Code04_Diving2::path[m][v];
}

static void testDiving() {
    // 小数据：两个版本分别与暴力对拍
    for (int iter = 0; iter < 600; iter++) {
        int n = rnd(1, 9);
        int m = rnd(1, 12), v = rnd(1, 12);
        std::vector<int> a(n + 1), b(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 6);
            b[i] = rnd(1, 6);
            c[i] = rnd(1, 9);
        }
        DiveRes br = diveBrute(m, v, n, a, b, c);
        int best1, best2;
        std::string p1, p2;
        runDiving1(m, v, n, a, b, c, best1, p1);
        runDiving2(m, v, n, a, b, c, best2, p2);
        check(best1 == br.best, "Diving1 最大时间不对");
        check(p1 == br.path, "Diving1 方案字典序不对: got[" + p1 + "] want[" + br.path + "]");
        check(best2 == br.best, "Diving2 最大时间不对");
        check(p2 == br.path, "Diving2 方案字典序不对: got[" + p2 + "] want[" + br.path + "]");
    }

    // 中等规模：两个版本互相交叉验证（1-based 下标，含 a[i] > m 的无效工具）
    for (int iter = 0; iter < 120; iter++) {
        int n = rnd(1, 25);
        int m = rnd(1, 30), v = rnd(1, 30);
        std::vector<int> a(n + 1), b(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 35);
            b[i] = rnd(1, 35);
            c[i] = rnd(1, 1000);
        }
        int best1, best2;
        std::string p1, p2;
        runDiving1(m, v, n, a, b, c, best1, p1);
        runDiving2(m, v, n, a, b, c, best2, p2);
        check(best1 == best2, "Diving1/2 最大时间不一致");
        check(p1 == p2, "Diving1/2 方案不一致: [" + p1 + "] vs [" + p2 + "]");
    }

    // 大边界：n=100, m=200, v=200，检查方案可行、dp 值 == 方案收益之和
    {
        int n = 100, m = 200, v = 200;
        std::vector<int> a(n + 1), b(n + 1), c(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 6);
            b[i] = rnd(1, 6);
            c[i] = rnd(1, 1000);
        }
        int best2;
        std::string p2;
        runDiving2(m, v, n, a, b, c, best2, p2);
        check(!p2.empty(), "Diving2 大边界不应为空方案");
        std::istringstream iss(p2);
        int idx, last = 0, sa = 0, sb = 0, sc = 0, cnt = 0;
        while (iss >> idx) {
            check(idx > last && idx <= n, "Diving2 大边界下标不递增或越界");
            last = idx;
            sa += a[idx];
            sb += b[idx];
            sc += c[idx];
            cnt++;
        }
        check(cnt > 0, "Diving2 大边界方案为空");
        check(sa <= m && sb <= v, "Diving2 大边界方案超出背包限制");
        check(sc == best2, "Diving2 大边界 dp 值与方案收益不一致");
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cout << "testing class086 ...\n";
    testLCS();
    std::cout << "  LCS ok\n";
    testTeam();
    std::cout << "  SmallestSufficientTeam ok\n";
    testLIS();
    std::cout << "  LIS ok\n";
    testDiving();
    std::cout << "  Diving ok\n";
    std::cout << "checks = " << checks << "\n";
    std::cout << "all pass\n";
    return 0;
}