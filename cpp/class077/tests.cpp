// ============================================================
// 第 077 集【必备】区间dp-下  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe        期望输出 all pass
//
// 覆盖内容：
//   Code01 括号配对   ：长度 1~4 全枚举 + 暴力插入搜索对拍；长串用
//                       「最少插入 = n - 2 * 最大合法配对数」交叉验证
//   Code02 涂色       ：n <= 5 时用 BFS 枚举所有涂色状态求真实最少次数
//   Code03 合唱队     ：n <= 7 全排列暴力模拟入队过程对拍；n = 1000 两版互验
//   Code04 移除盒子   ：n <= 8 暴力（枚举任意同色连续段先消）对拍
//   Code05 合并石头   ：n <= 7 暴力枚举所有 k 连合并对拍；n = 30/k = 2 与朴素区间dp互验
//   Code06 不同回文子序列：n <= 12 枚举全部子序列去重对拍；n = 1000 边界
// ============================================================
#define NO_MAIN
#include "Code01_MinimumInsertionsToMatch.cpp"
#include "Code02_Coloring.cpp"
#include "Code03_HeightAndChoir.cpp"
#include "Code04_RemoveBoxes.cpp"
#include "Code05_MinimumCostToMergeStones.cpp"
#include "Code06_CountDifferentPalindromicSubsequences.cpp"

static int failed = 0;
static int checked = 0;

static void expectEq(long long got, long long want, const string& what) {
    checked++;
    if (got != want) {
        failed++;
        cout << "[FAIL] " << what << "  got=" << got << " want=" << want << "\n";
    }
}

// ------------------------------------------------------------
// Code01 的暴力
// ------------------------------------------------------------
static bool validBrackets(const string& t) {
    string st;
    for (char c : t) {
        if (c == '(' || c == '[') {
            st.push_back(c);
        } else {
            if (st.empty()) return false;
            char o = st.back();
            if (c == ')' && o != '(') return false;
            if (c == ']' && o != '[') return false;
            st.pop_back();
        }
    }
    return st.empty();
}

// 逐层枚举「插入 0,1,2... 个字符」的所有结果，第一个出现合法串的层数就是答案
static int bruteMinInsert(const string& s) {
    if (validBrackets(s)) return 0;
    set<string> cur{s}, nxt;
    for (int k = 1; k <= (int)s.size(); k++) {
        nxt.clear();
        for (const string& t : cur) {
            for (int pos = 0; pos <= (int)t.size(); pos++) {
                for (char c : string("()[]")) {
                    string u = t;
                    u.insert(u.begin() + pos, c);
                    if (validBrackets(u)) return k;
                    nxt.insert(u);
                }
            }
        }
        cur.swap(nxt);
    }
    return -1;
}

// 数学不变量：最少插入数 = n - 2 * (最多能配对的非交叉括号对数)
static int maxPairsDfs(const string& s, int l, int r, vector<vector<int>>& memo) {
    if (l >= r) return 0;
    if (memo[l][r] != -1) return memo[l][r];
    int best = max(maxPairsDfs(s, l + 1, r, memo), maxPairsDfs(s, l, r - 1, memo));
    if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')) {
        best = max(best, maxPairsDfs(s, l + 1, r - 1, memo) + 1);
    }
    for (int m = l; m < r; m++) {
        best = max(best, maxPairsDfs(s, l, m, memo) + maxPairsDfs(s, m + 1, r, memo));
    }
    return memo[l][r] = best;
}

static int formulaMinInsert(const string& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    vector<vector<int>> memo(n, vector<int>(n, -1));
    return n - 2 * maxPairsDfs(s, 0, n - 1, memo);
}

// ------------------------------------------------------------
// Code02 的暴力：BFS 遍历所有「部分涂色」状态
// ------------------------------------------------------------
static int brutePaintingBFS(const string& target) {
    int n = (int)target.size();
    vector<int> w(n);
    w[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--) w[i] = w[i + 1] * 4;
    int total = w[0] * 4;
    vector<int> dist(total, -1);
    dist[0] = 0;
    vector<int> q;
    q.push_back(0);
    auto digit = [&](int code, int i) { return (code / w[i]) % 4; };
    for (size_t head = 0; head < q.size(); head++) {
        int code = q[head];
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                for (int c = 1; c <= 3; c++) {
                    int nc = code;
                    bool changed = false;
                    for (int t = i; t <= j; t++) {
                        int d = digit(code, t);
                        if (d != c) {
                            nc += (c - d) * w[t];
                            changed = true;
                        }
                    }
                    if (!changed) continue;  // 涂了等于没涂，不产生新状态
                    if (dist[nc] == -1) {
                        dist[nc] = dist[code] + 1;
                        q.push_back(nc);
                    }
                }
            }
        }
    }
    int code = 0;
    for (int i = 0; i < n; i++) code += (target[i] - 'A' + 1) * w[i];
    return dist[code];
}

// ------------------------------------------------------------
// Code03 的暴力：枚举所有初始队形（全排列），按题面规则模拟
// ------------------------------------------------------------
static int bruteChoir(const vector<int>& h) {
    int n = (int)h.size();
    if (n <= 1) return 1;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long cnt = 0;
    do {
        deque<int> dq;
        dq.push_back(h[p[0]]);
        for (int t = 1; t < n; t++) {
            if (h[p[t]] > h[p[t - 1]]) dq.push_back(h[p[t]]);
            else dq.push_front(h[p[t]]);
        }
        bool same = true;
        for (int i = 0; i < n; i++) {
            if (dq[i] != h[i]) {
                same = false;
                break;
            }
        }
        if (same) cnt++;
    } while (next_permutation(p.begin(), p.end()));
    int MOD = 19650827;
    return (int)(cnt % MOD);
}

static int callChoir1(const vector<int>& h, bool use1) {
    int n = (int)h.size();
    if (n == 1) return 1;
    Code03_HeightAndChoir::n = n;
    for (int i = 1; i <= n; i++) Code03_HeightAndChoir::nums[i] = h[i - 1];
    if (use1) return Code03_HeightAndChoir::compute1();
    return Code03_HeightAndChoir::compute2();
}

// ------------------------------------------------------------
// Code04 的暴力：枚举「先消掉哪一段同色连续段」
// ------------------------------------------------------------
static int bruteRemoveBoxes(const vector<int>& a, map<vector<int>, int>& memo) {
    if (a.empty()) return 0;
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    int m = (int)a.size();
    int best = 0;
    for (int i = 0; i < m; i++) {
        for (int j = i; j < m && a[j] == a[i]; j++) {
            vector<int> b;
            b.reserve(m - (j - i + 1));
            for (int t = 0; t < i; t++) b.push_back(a[t]);
            for (int t = j + 1; t < m; t++) b.push_back(a[t]);
            int len = j - i + 1;
            best = max(best, len * len + bruteRemoveBoxes(b, memo));
        }
    }
    return memo[a] = best;
}

// ------------------------------------------------------------
// Code05 的暴力：枚举任意一次 k 连合并
// ------------------------------------------------------------
static int bruteMergeStones(vector<int> a, int k, map<vector<int>, int>& memo) {
    const int INF = 1000000000;
    if ((int)a.size() == 1) return 0;
    if ((int)a.size() < k) return INF;
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    int best = INF;
    int m = (int)a.size();
    for (int i = 0; i + k <= m; i++) {
        int s = 0;
        for (int t = i; t < i + k; t++) s += a[t];
        vector<int> b;
        b.reserve(m - k + 1);
        for (int t = 0; t < i; t++) b.push_back(a[t]);
        b.push_back(s);
        for (int t = i + k; t < m; t++) b.push_back(a[t]);
        int sub = bruteMergeStones(b, k, memo);
        if (sub < INF) best = min(best, sub + s);
    }
    return memo[a] = best;
}

// Code05 的独立交叉验证：k = 2 时的朴素区间 dp
static int plainMerge2(const vector<int>& a, int l, int r, vector<vector<int>>& memo,
                       const vector<int>& pre) {
    if (l == r) return 0;
    if (memo[l][r] != -1) return memo[l][r];
    int best = INT_MAX;
    for (int m = l; m < r; m++) {
        best = min(best, plainMerge2(a, l, m, memo, pre) + plainMerge2(a, m + 1, r, memo, pre));
    }
    return memo[l][r] = best + pre[r + 1] - pre[l];
}

// ------------------------------------------------------------
// Code06 的暴力：枚举全部子序列，回文去重
// ------------------------------------------------------------
static int bruteCountPalin(const string& s) {
    int n = (int)s.size();
    set<string> st;
    for (int mask = 1; mask < (1 << n); mask++) {
        string t;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) t.push_back(s[i]);
        }
        bool ok = true;
        for (int i = 0, j = (int)t.size() - 1; i < j; i++, j--) {
            if (t[i] != t[j]) {
                ok = false;
                break;
            }
        }
        if (ok) st.insert(t);
    }
    return (int)(st.size() % 1000000007);
}

int main() {
    mt19937 rng(20261211);

    // ===== Code01：长度 1~4 全枚举，和「暴力插入」对拍 =====
    {
        const string alpha = "()[]";
        for (int len = 1; len <= 4; len++) {
            vector<string> all;
            string cur(len, ' ');
            function<void(int)> gen = [&](int p) {
                if (p == len) {
                    all.push_back(cur);
                    return;
                }
                for (char c : alpha) {
                    cur[p] = c;
                    gen(p + 1);
                }
            };
            gen(0);
            for (const string& s : all) {
                expectEq(Code01_MinimumInsertionsToMatch::compute(s), bruteMinInsert(s),
                         "Code01 brute s=" + s);
            }
        }
        // 长串：与「n - 2 * 最大配对数」交叉验证
        for (int it = 0; it < 200; it++) {
            int n = 1 + (int)(rng() % 60);
            string s;
            for (int i = 0; i < n; i++) s.push_back(alpha[rng() % 4]);
            expectEq(Code01_MinimumInsertionsToMatch::compute(s), formulaMinInsert(s),
                     "Code01 formula n=" + to_string(n) + " s=" + s);
        }
        // 最大边界：n = 200
        {
            int n = 200;
            string s;
            for (int i = 0; i < n; i++) s.push_back(alpha[rng() % 4]);
            expectEq(Code01_MinimumInsertionsToMatch::compute(s), formulaMinInsert(s),
                     "Code01 boundary n=200");
            // 全 '(' 必须插入 n 个 ')'
            string t(n, '(');
            expectEq(Code01_MinimumInsertionsToMatch::compute(t), n, "Code01 n=200 all '('");
        }
    }

    // ===== Code02：n = 1..5 所有目标串，和 BFS 真实最少次数对拍 =====
    {
        for (int n = 1; n <= 5; n++) {
            string s(n, 'A');
            function<void(int)> gen = [&](int p) {
                if (p == n) {
                    expectEq(Code02_Coloring::strangePrinter(s), brutePaintingBFS(s),
                             "Code02 brute s=" + s);
                    return;
                }
                for (char c = 'A'; c <= 'C'; c++) {
                    s[p] = c;
                    gen(p + 1);
                }
            };
            gen(0);
        }
        // 边界：n = 100，答案必须落在 [颜色段数下界, 段数] 内，且压缩/翻转不变
        auto compress = [](const string& t) {
            string r;
            for (char c : t) {
                if (r.empty() || r.back() != c) r.push_back(c);
            }
            return r;
        };
        for (int it = 0; it < 20; it++) {
            int n = 100;
            string s;
            for (int i = 0; i < n; i++) s.push_back("ABC"[rng() % 3]);
            int v = Code02_Coloring::strangePrinter(s);
            string cs = compress(s);
            string rs = s;
            reverse(rs.begin(), rs.end());
            int runs = (int)cs.size();
            if (!(v >= 1 && v <= runs)) {
                failed++;
                cout << "[FAIL] Code02 boundary value out of range v=" << v << " runs=" << runs << "\n";
            }
            checked++;
            expectEq(v, Code02_Coloring::strangePrinter(cs), "Code02 compress invariant");
            expectEq(v, Code02_Coloring::strangePrinter(rs), "Code02 reverse invariant");
        }
        // 已涂好的单色串只需 1 次
        expectEq(Code02_Coloring::strangePrinter(string(100, 'A')), 1, "Code02 all same");
    }

    // ===== Code03：n <= 7 全排列暴力对拍；n = 1000 两版互验 =====
    {
        for (int n = 1; n <= 7; n++) {
            vector<int> h(n);
            iota(h.begin(), h.end(), 0);
            for (int it = 0; it < 40; it++) {
                shuffle(h.begin(), h.end(), rng);
                int want = bruteChoir(h);
                expectEq(callChoir1(h, true), want, "Code03 compute1 n=" + to_string(n));
                expectEq(callChoir1(h, false), want, "Code03 compute2 n=" + to_string(n));
            }
        }
        // 最大边界 n = 1000：两版必须一样
        {
            int n = 1000;
            vector<int> h(n);
            for (int i = 0; i < n; i++) h[i] = 1000 + i;
            shuffle(h.begin(), h.end(), rng);
            int a = callChoir1(h, true);
            int b = callChoir1(h, false);
            expectEq(a, b, "Code03 boundary n=1000 compute1 vs compute2");
            // 高度全相同不合法（题面保证互不相同），这里只测 n = 1000 递增序列
            vector<int> inc(n);
            for (int i = 0; i < n; i++) inc[i] = i;
            int a2 = callChoir1(inc, true);
            int b2 = callChoir1(inc, false);
            expectEq(a2, b2, "Code03 boundary n=1000 increasing");
            if (a2 <= 0) {
                failed++;
                cout << "[FAIL] Code03 increasing answer should be positive\n";
            }
            checked++;
        }
        // n = 2 时答案必为 2（两种初始队形都能得到同一个二元队形）
        expectEq(callChoir1(vector<int>{1, 2}, true), 2, "Code03 n=2");
    }

    // ===== Code04：n <= 8 暴力对拍 =====
    {
        for (int n = 1; n <= 8; n++) {
            for (int it = 0; it < 25; it++) {
                vector<int> a(n);
                for (int i = 0; i < n; i++) a[i] = 1 + (int)(rng() % 3);
                map<vector<int>, int> memo;
                int want = bruteRemoveBoxes(a, memo);
                vector<int> b = a;
                expectEq(Code04_RemoveBoxes::removeBoxes(b), want, "Code04 brute n=" + to_string(n));
            }
        }
        // 边界 n = 100：同色全部一次消，得分 100 * 100
        {
            vector<int> a(100, 7);
            expectEq(Code04_RemoveBoxes::removeBoxes(a), 10000, "Code04 n=100 all same");
            // 随机 n = 100：答案关于左右翻转对称（另一个独立不变量）
            vector<int> c(100);
            for (int i = 0; i < 100; i++) c[i] = 1 + (int)(rng() % 4);
            vector<int> c2 = c;
            reverse(c2.begin(), c2.end());
            vector<int> c3 = c;
            expectEq(Code04_RemoveBoxes::removeBoxes(c2),
                     Code04_RemoveBoxes::removeBoxes(c3), "Code04 n=100 reverse invariant");
        }
    }

    // ===== Code05：n <= 7 暴力对拍；n = 30 / k = 2 与朴素 dp 互验 =====
    {
        for (int n = 1; n <= 7; n++) {
            for (int k = 2; k <= 3; k++) {
                for (int it = 0; it < 15; it++) {
                    vector<int> a(n);
                    for (int i = 0; i < n; i++) a[i] = 1 + (int)(rng() % 9);
                    map<vector<int>, int> memo;
                    int want = bruteMergeStones(a, k, memo);
                    if (want >= 1000000000) want = -1;
                    vector<int> b = a;
                    expectEq(Code05_MinimumCostToMergeStones::mergeStones(b, k), want,
                             "Code05 brute n=" + to_string(n) + " k=" + to_string(k));
                }
            }
        }
        // n = 30, k = 2：和朴素区间 dp 互验
        {
            int n = 30, k = 2;
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = 1 + (int)(rng() % 100);
            vector<int> pre(n + 1, 0);
            for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
            vector<vector<int>> memo(n, vector<int>(n, -1));
            int want = plainMerge2(a, 0, n - 1, memo, pre);
            vector<int> b = a;
            expectEq(Code05_MinimumCostToMergeStones::mergeStones(b, k), want,
                     "Code05 boundary n=30 k=2");
            // 无法整除的情形
            vector<int> c(30, 5);
            expectEq(Code05_MinimumCostToMergeStones::mergeStones(c, 3), -1, "Code05 -1 case n=30 k=3");
            vector<int> d(1, 5);
            expectEq(Code05_MinimumCostToMergeStones::mergeStones(d, 3), 0, "Code05 n=1");
        }
    }

    // ===== Code06：n <= 12 枚举子序列对拍；n = 1000 边界 =====
    {
        for (int n = 1; n <= 12; n++) {
            for (int it = 0; it < 12; it++) {
                string s;
                for (int i = 0; i < n; i++) s.push_back("abc"[rng() % 3]);
                expectEq(Code06_CountDifferentPalindromicSubsequences::countPalindromicSubsequences(s),
                         bruteCountPalin(s), "Code06 brute n=" + to_string(n) + " s=" + s);
            }
        }
        // 边界：n = 1000 全 'a' -> 恰好 1000 个（a, aa, ..., a^1000）
        expectEq(Code06_CountDifferentPalindromicSubsequences::countPalindromicSubsequences(
                     string(1000, 'a')),
                 1000, "Code06 n=1000 all 'a'");
        // 边界：n = 1000 随机，结果必须在 [0, mod) 内
        {
            string s;
            for (int i = 0; i < 1000; i++) s.push_back("abcd"[rng() % 4]);
            long long v = Code06_CountDifferentPalindromicSubsequences::countPalindromicSubsequences(s);
            if (!(v >= 0 && v < 1000000007)) {
                failed++;
                cout << "[FAIL] Code06 n=1000 out of range v=" << v << "\n";
            }
            checked++;
        }
    }

    cout << "checked " << checked << " assertions\n";
    if (failed == 0) {
        cout << "all pass\n";
    } else {
        cout << "FAILED: " << failed << "\n";
    }
    return failed == 0 ? 0 : 1;
}