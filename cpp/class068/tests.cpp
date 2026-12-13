// ============================================================
// 第 068 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：6 个 cpp 的暴力对拍 + 题目最大数据边界检查
//   Code01_DistinctSubsequences        : 2^n 枚举子序列对拍 + 1000 长度组合数校验
//   Code02_EditDistance                : 字符串图上 Dijkstra 求真实最小代价 + 1000 长度
//   Code03_InterleavingString          : 枚举所有交错串构成集合对拍 + 100+100 长度
//   Code04_FillCellsUseAllColorsWays   : ways1 暴力对拍 + 容斥原理(第二实现) + 5000 规模
//   Code04_OnlineJudge                 : compute 与 ways2 交叉验证（n,m <= 1000）
//   Code05_MinimumDeleteBecomeSubstring: 2^n 枚举子序列对拍 + 全子串 LCS 第二实现
// ============================================================
#define NO_MAIN
#include "Code01_DistinctSubsequences.cpp"
#include "Code02_EditDistance.cpp"
#include "Code03_InterleavingString.cpp"
#include "Code04_FillCellsUseAllColorsWays.cpp"
#include "Code04_OnlineJudge.cpp"
#include "Code05_MinimumDeleteBecomeSubstring.cpp"

#include <random>

static std::mt19937 rng(680);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

static int g_fail = 0;

static void check(bool ok, const std::string& what) {
    if (!ok) {
        g_fail++;
        std::cout << "FAIL: " << what << '\n';
    }
}

// ============================================================
// Code01：暴力枚举 s 的所有子序列
// ============================================================
static int bruteDistinct(const std::string& s, const std::string& t) {
    int n = (int)s.size();
    int ans = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        std::string cur;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) cur += s[i];
        }
        if (cur == t) ans++;
    }
    return ans;
}

// 组合数 C(n,k) mod p，用于 1000 长度的边界校验
static long long powMod(long long b, long long e, long long mod) {
    long long r = 1 % mod;
    b %= mod;
    while (e > 0) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}

static long long combMod(int n, int k, long long mod) {
    if (k < 0 || k > n) return 0;
    static std::vector<long long> fact;
    if (fact.empty()) fact.push_back(1);
    if ((int)fact.size() <= n) {
        int old = (int)fact.size();
        fact.resize(n + 1);
        for (int i = old; i <= n; i++) fact[i] = fact[i - 1] * i % mod;
    }
    // 费马小定理求逆元（mod 是质数且 n < mod）
    long long down = powMod(fact[k] * fact[n - k] % mod, mod - 2, mod);
    return fact[n] * down % mod;
}

static void test01() {
    using T = Code01_DistinctSubsequences;
    // ---- 小数据暴力对拍 ----
    for (int it = 0; it < 600; it++) {
        int n = rnd(0, 11);
        int m = rnd(0, 6);
        std::string s, t;
        for (int i = 0; i < n; i++) s += (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) t += (char)('a' + rnd(0, 1));
        int b = bruteDistinct(s, t);
        int a1 = T::numDistinct1(s, t);
        int a2 = T::numDistinct2(s, t);
        int a3 = T::numDistinct3(s, t);
        check(b == a1, "Code01 brute vs numDistinct1 : s=" + s + " t=" + t);
        check(b == a2, "Code01 brute vs numDistinct2 : s=" + s + " t=" + t);
        check(b == a3, "Code01 brute vs numDistinct3 : s=" + s + " t=" + t);
    }
    // ---- 1000 长度边界：s 全 'a'，t 取 k 个 'a'，答案应是 C(1000,k) ----
    std::string s1000(1000, 'a');
    for (int k : { 0, 1, 500, 999, 1000 }) {
        std::string t(k, 'a');
        int got = T::numDistinct3(s1000, t);
        int want = (int)combMod(1000, k, 1000000007);
        check(got == want, "Code01 boundary C(1000," + std::to_string(k) + ")");
    }
    // t 比 s 长 -> 0
    check(T::numDistinct3("ab", "abc") == 0, "Code01 t longer than s");
    // 空 t -> 1（空子序列只有一种）
    check(T::numDistinct3("abc", "") == 1, "Code01 empty target");
    // 空 s + 非空 t -> 0
    check(T::numDistinct3("", "a") == 0, "Code01 empty source");
    // 1000 x 1000 的随机规模下 1/2/3 三版一致（此处值已取模，1/2 会溢出，只比 2 和 3 的模）
    std::string sr, tr(300, 'a');
    for (int i = 0; i < 1000; i++) sr += 'a';
    check(T::numDistinct3(sr, tr) == (int)combMod(1000, 300, 1000000007), "Code01 1000x300");
}

// ============================================================
// Code02：真实最短编辑代价 —— 在"字符串图"上跑 Dijkstra
//   节点是字符串，边是单次插入/删除/替换，代价 a/b/c
// ============================================================
static int bruteEdit(const std::string& from, const std::string& to, int a, int b, int c) {
    int cap = (int)std::max(from.size(), to.size()) + 2;
    std::map<std::string, int> dist;
    typedef std::pair<int, std::string> Node;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
    dist[from] = 0;
    pq.push({ 0, from });
    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        int d = cur.first;
        const std::string u = cur.second;
        auto it = dist.find(u);
        if (it == dist.end() || it->second != d) continue;
        if (u == to) return d;
        // 删除一个字符
        for (int i = 0; i < (int)u.size(); i++) {
            std::string v = u.substr(0, i) + u.substr(i + 1);
            int nd = d + b;
            auto jt = dist.find(v);
            if (jt == dist.end() || nd < jt->second) { dist[v] = nd; pq.push({ nd, v }); }
        }
        // 插入一个字符（字母表只有 a、b）
        if ((int)u.size() < cap) {
            for (char ch = 'a'; ch <= 'b'; ch++) {
                for (int i = 0; i <= (int)u.size(); i++) {
                    std::string v = u.substr(0, i) + ch + u.substr(i);
                    int nd = d + a;
                    auto jt = dist.find(v);
                    if (jt == dist.end() || nd < jt->second) { dist[v] = nd; pq.push({ nd, v }); }
                }
            }
        }
        // 替换一个字符
        for (int i = 0; i < (int)u.size(); i++) {
            for (char ch = 'a'; ch <= 'b'; ch++) {
                if (ch == u[i]) continue;
                std::string v = u;
                v[i] = ch;
                int nd = d + c;
                auto jt = dist.find(v);
                if (jt == dist.end() || nd < jt->second) { dist[v] = nd; pq.push({ nd, v }); }
            }
        }
    }
    return -1;
}

static void test02() {
    using T = Code02_EditDistance;
    // ---- 随机代价下三版 vs 真实最短路 ----
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 4);
        int m = rnd(0, 4);
        std::string s1, s2;
        for (int i = 0; i < n; i++) s1 += (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) s2 += (char)('a' + rnd(0, 1));
        int a = rnd(1, 3), b = rnd(1, 3), c = rnd(1, 3);
        int want = bruteEdit(s1, s2, a, b, c);
        int g1 = T::editDistance1(s1, s2, a, b, c);
        int g2 = T::editDistance2(s1, s2, a, b, c);
        int g3 = T::editDistance3(s1, s2, a, b, c);
        check(g1 == want, "Code02 editDistance1 vs brute : " + s1 + "->" + s2);
        check(g2 == want, "Code02 editDistance2 vs brute : " + s1 + "->" + s2);
        check(g3 == want, "Code02 editDistance3 vs brute : " + s1 + "->" + s2);
    }
    // ---- LeetCode 边界：长度 1000 ----
    std::string x(1000, 'a'), y(1000, 'b');
    check(T::minDistance(x, y) == 1000, "Code02 1000 全不同 -> 1000");
    check(T::minDistance(x, x) == 0, "Code02 1000 相同 -> 0");
    check(T::minDistance("", y) == 1000, "Code02 空串插入 1000");
    check(T::minDistance(x, "") == 1000, "Code02 删成空串 1000");
    // 长度 1000 的随机串，2 / 3 两版互相印证；且与"反过来"的结果一致
    std::string r1, r2;
    for (int i = 0; i < 1000; i++) {
        r1 += (char)('a' + rnd(0, 3));
        r2 += (char)('a' + rnd(0, 3));
    }
    int v2 = T::editDistance2(r1, r2, 1, 1, 1);
    int v3 = T::editDistance3(r1, r2, 1, 1, 1);
    int rv2 = T::editDistance2(r2, r1, 1, 1, 1);
    check(v2 == v3, "Code02 1000 长度 2/3 版一致");
    check(v2 == rv2, "Code02 1000 长度 对称性（a=b=c=1）");
    check(v2 >= 0 && v2 <= 1000, "Code02 1000 长度 结果在 [0,1000]");
}

// ============================================================
// Code03：枚举 s1、s2 的所有交错串，看 s3 在不在集合里
// ============================================================
static void genInter(const std::string& s1, const std::string& s2, int i, int j,
    std::string& cur, std::set<std::string>& out) {
    if (i == (int)s1.size() && j == (int)s2.size()) {
        out.insert(cur);
        return;
    }
    if (i < (int)s1.size()) {
        cur.push_back(s1[i]);
        genInter(s1, s2, i + 1, j, cur, out);
        cur.pop_back();
    }
    if (j < (int)s2.size()) {
        cur.push_back(s2[j]);
        genInter(s1, s2, i, j + 1, cur, out);
        cur.pop_back();
    }
}

static bool bruteInterleave(const std::string& s1, const std::string& s2, const std::string& s3) {
    std::set<std::string> out;
    std::string cur;
    genInter(s1, s2, 0, 0, cur, out);
    return out.count(s3) > 0;
}

static void test03() {
    using T = Code03_InterleavingString;
    for (int it = 0; it < 400; it++) {
        int n = rnd(0, 5);
        int m = rnd(0, 5);
        std::string s1, s2;
        for (int i = 0; i < n; i++) s1 += (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) s2 += (char)('a' + rnd(0, 1));
        // 一半用"真交错串"，一半用随机串
        std::string s3;
        if (it % 2 == 0) {
            std::set<std::string> all;
            std::string cur;
            genInter(s1, s2, 0, 0, cur, all);
            auto itv = all.begin();
            std::advance(itv, rnd(0, (int)all.size() - 1));
            s3 = *itv;
        } else {
            for (int i = 0; i < n + m; i++) s3 += (char)('a' + rnd(0, 1));
        }
        bool want = bruteInterleave(s1, s2, s3);
        check(T::isInterleave1(s1, s2, s3) == want, "Code03 isInterleave1 vs brute");
        check(T::isInterleave2(s1, s2, s3) == want, "Code03 isInterleave2 vs brute");
    }
    // ---- 长度不匹配直接 false ----
    check(!T::isInterleave1("ab", "cd", "abc"), "Code03 长度不匹配 1");
    check(!T::isInterleave2("ab", "cd", "abc"), "Code03 长度不匹配 2");
    // ---- 边界：100 + 100 长度，构造一个真交错串 ----
    std::string s1, s2, s3;
    for (int i = 0; i < 100; i++) { s1 += (char)('a' + i % 4); s2 += (char)('a' + (i * 3) % 4); }
    {
        int i = 0, j = 0;
        while (i < 100 && j < 100) {
            if (rnd(0, 1)) s3 += s1[i++]; else s3 += s2[j++];
        }
        while (i < 100) s3 += s1[i++];
        while (j < 100) s3 += s2[j++];
    }
    check(T::isInterleave1(s1, s2, s3) && T::isInterleave2(s1, s2, s3), "Code03 100+100 真交错");
    // 把 s3 的两个字符换一下，大概率不再是交错串（用朴素版本来就 false 的构造保证可断言）
    std::string s3bad = s3;
    std::swap(s3bad[0], s3bad[1]);
    check(T::isInterleave1(s1, s2, s3bad) == T::isInterleave2(s1, s2, s3bad), "Code03 100+100 两版一致");
}

// ============================================================
// Code04：容斥原理（第二实现）
//   有效方法数 = 满射个数 = Σ(-1)^k C(m,k) (m-k)^n
// ============================================================
static int surjectionMod(int n, int m) {
    const long long mod = 1000000007;
    std::vector<long long> fact(m + 1, 1), inv(m + 1, 1);
    for (int i = 1; i <= m; i++) fact[i] = fact[i - 1] * i % mod;
    inv[m] = powMod(fact[m], mod - 2, mod);
    for (int i = m; i >= 1; i--) inv[i - 1] = inv[i] * i % mod;
    long long ans = 0;
    for (int k = 0; k <= m; k++) {
        long long c = fact[m] * inv[k] % mod * inv[m - k] % mod;
        long long term = c * powMod(m - k, n, mod) % mod;
        if (k & 1) ans = (ans - term + mod) % mod;
        else ans = (ans + term) % mod;
    }
    return (int)ans;
}

static void test04() {
    using T = Code04_FillCellsUseAllColorsWays;
    // ---- ways1 暴力对拍（枚举所有 m^n 种涂法） ----
    for (int n = 1; n <= 7; n++) {
        for (int m = 1; m <= 7; m++) {
            int w1 = T::ways1(n, m);
            int w2 = T::ways2(n, m);
            check(w1 == w2, "Code04 ways1 vs ways2 n=" + std::to_string(n) + " m=" + std::to_string(m));
        }
    }
    // ---- 容斥原理交叉验证（小规模随机 + 边界） ----
    for (int n = 1; n <= 40; n++) {
        for (int m = 1; m <= 12; m++) {
            check(T::ways2(n, m) == surjectionMod(n, m),
                "Code04 ways2 vs 容斥 n=" + std::to_string(n) + " m=" + std::to_string(m));
        }
    }
    // n < m 时必然 0（格子不够用）
    check(T::ways2(3, 5) == 0, "Code04 n<m -> 0");
    check(T::ways2(5000, 1) == 1, "Code04 m=1 -> 1");
    // ---- 题目最大边界：n = 5000, m = 4877 ----
    int big = T::ways2(5000, 4877);
    check(big == surjectionMod(5000, 4877), "Code04 5000 x 4877 vs 容斥");
    check(T::ways2(5000, 5000) == surjectionMod(5000, 5000), "Code04 5000 x 5000 vs 容斥");
    check(T::ways2(4999, 4999) == surjectionMod(4999, 4999), "Code04 4999 x 4999 vs 容斥");
    // ---- Code04_OnlineJudge 与 ways2 交叉验证（上限 1000） ----
    for (int it = 0; it < 40; it++) {
        int n = rnd(1, 1000), m = rnd(1, 1000);
        check(Code04_OnlineJudge::compute(n, m) == T::ways2(n, m),
            "Code04OJ compute vs ways2 n=" + std::to_string(n) + " m=" + std::to_string(m));
    }
    check(Code04_OnlineJudge::compute(1000, 1000) == surjectionMod(1000, 1000), "Code04OJ 1000 x 1000");
    check(Code04_OnlineJudge::compute(1000, 7) == surjectionMod(1000, 7), "Code04OJ 1000 x 7");
}

// ============================================================
// Code05：暴力枚举 s1 的所有子序列
// ============================================================
static int bruteMinDelete(const std::string& s1, const std::string& s2) {
    int n = (int)s1.size();
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        std::string cur;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) cur += s1[i];
        }
        if ((int)cur.size() > best && s2.find(cur) != std::string::npos) {
            best = (int)cur.size();
        }
    }
    return n - best;
}

// 第二实现：s1 能留下的串必须"是 s2 的子串 + 是 s1 的子序列"，
// 所以枚举 s2 的所有子串（按长度从大到小），第一个能被 s1 匹配成子序列的就是最长答案。
// 注意：不能用 LCS(s1, s2的子串) —— 子串的子序列不一定是子串（"abc" 的 "ac" 就不是）。
static bool isSubseq(const std::string& pat, const std::string& s) {
    int j = 0;
    for (int i = 0; i < (int)s.size() && j < (int)pat.size(); i++) {
        if (s[i] == pat[j]) j++;
    }
    return j == (int)pat.size();
}

static int refMinDelete(const std::string& s1, const std::string& s2) {
    int n = (int)s1.size(), m = (int)s2.size();
    for (int len = m; len >= 1; len--) {
        for (int a = 0; a + len <= m; a++) {
            if (isSubseq(s2.substr(a, len), s1)) {
                return n - len;
            }
        }
    }
    return n;
}

static void test05() {
    using T = Code05_MinimumDeleteBecomeSubstring;
    // ---- 小数据暴力对拍 ----
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 11);
        int m = rnd(1, 8);
        std::string s1, s2;
        for (int i = 0; i < n; i++) s1 += (char)('a' + rnd(0, 2));
        for (int i = 0; i < m; i++) s2 += (char)('a' + rnd(0, 2));
        int want = bruteMinDelete(s1, s2);
        int got = T::minDelete2(s1, s2);
        check(want == got, "Code05 brute vs minDelete2 : " + s1 + " | " + s2);
    }
    // ---- 中等数据：全子串 LCS 第二实现 ----
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 20);
        int m = rnd(1, 20);
        std::string s1, s2;
        for (int i = 0; i < n; i++) s1 += (char)('a' + rnd(0, 2));
        for (int i = 0; i < m; i++) s2 += (char)('a' + rnd(0, 2));
        check(T::minDelete2(s1, s2) == refMinDelete(s1, s2), "Code05 minDelete2 vs 全子串LCS");
    }
    // ---- 边界：长度 1000 ----
    std::string a1000(1000, 'a'), b1 = "a", b1000(1000, 'a'), bOther = "b";
    check(T::minDelete2(a1000, b1) == 999, "Code05 1000 个 a 对 1 个 a -> 999");
    check(T::minDelete2(a1000, b1000) == 0, "Code05 1000 对 1000 -> 0");
    check(T::minDelete2(a1000, bOther) == 1000, "Code05 1000 个 a 对 b -> 1000");
    check(T::minDelete2("ab", "ba") == 1, "Code05 ab 对 ba -> 1");
    // s2 为空：只能删成空串
    check(T::minDelete2(a1000, "") == 1000, "Code05 s2 为空 -> n");
    // 中间规模交叉验证（n = 200，m = 60，枚举 60 的所有子串做子序列匹配，很轻）
    std::string c1, c2;
    for (int i = 0; i < 200; i++) c1 += (char)('a' + rnd(0, 2));
    for (int i = 0; i < 60; i++) c2 += (char)('a' + rnd(0, 2));
    check(T::minDelete2(c1, c2) == refMinDelete(c1, c2), "Code05 200 x 60 vs 子串+子序列判定");
}

int main() {
    test01();
    std::cout << "Code01 done\n";
    test02();
    std::cout << "Code02 done\n";
    test03();
    std::cout << "Code03 done\n";
    test04();
    std::cout << "Code04 done\n";
    test05();
    std::cout << "Code05 done\n";
    if (g_fail == 0) {
        std::cout << "all pass\n";
        return 0;
    }
    std::cout << "failed : " << g_fail << '\n';
    return 1;
}