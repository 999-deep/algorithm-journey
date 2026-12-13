// ============================================================
// 第 076 集【必备】区间dp-上  ·  tests.cpp
// 六道题全部对拍：
//   Code01 最少插入次数   —— 与「n - 最长回文子序列长度」独立实现对拍
//   Code02 预测赢家       —— 与「得分差」独立递归实现对拍
//   Code03 三角剖分       —— 与「枚举全部三角剖分」暴力对拍
//   Code04 切棍子         —— 与「枚举全部切割顺序」暴力对拍
//   Code05 戳气球         —— 与「枚举全部戳破顺序」暴力对拍
//   Code06 布尔运算       —— 与「枚举全部加括号方式」暴力对拍
// 每个题都跑小数据穷举/随机 + 题目允许的最大数据边界。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_MinimumInsertionToPalindrome.cpp"
#include "Code02_PredictTheWinner.cpp"
#include "Code03_MinimumScoreTriangulationOfPolygon.cpp"
#include "Code04_MinimumCostToCutAStick.cpp"
#include "Code05_BurstBalloons.cpp"
#include "Code06_BooleanEvaluation.cpp"

#include <random>

static mt19937 rng(20261211u);
static long long checks = 0;

static void chk(bool cond, const string& what) {
    checks++;
    if (!cond) {
        cout << "FAILED: " << what << "\n";
        exit(1);
    }
}

static int rnd(int lo, int hi) {
    return (int)(rng() % (unsigned)(hi - lo + 1)) + lo;
}

// ------------------------------------------------------------
// Code01 独立实现：最少插入次数 = n - 最长回文子序列长度
// （经典 O(n^2) 区间 dp，和原题的「插入次数」递推是两条不同的推导）
// ------------------------------------------------------------
static int lpsLength(const string& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) dp[i][i] = 1;
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if (s[i] == s[j]) {
                dp[i][j] = (len == 2 ? 0 : dp[i + 1][j - 1]) + 2;
            } else {
                dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[0][n - 1];
}

static int refMinInsertions(const string& s) {
    return (int)s.size() - lpsLength(s);
}

static void testCode01() {
    using T = Code01_MinimumInsertionToPalindrome;

    // 1. 长度 1~10 的二进制串全部穷举（2+4+...+1024 = 2046 个）
    for (int len = 1; len <= 10; len++) {
        for (int mask = 0; mask < (1 << len); mask++) {
            string s(len, 'a');
            for (int i = 0; i < len; i++) {
                if ((mask >> i) & 1) s[i] = 'b';
            }
            int r = refMinInsertions(s);
            chk(T::minInsertions1(s) == r, "Code01 v1 len=" + to_string(len) + " s=" + s);
            chk(T::minInsertions2(s) == r, "Code01 v2 s=" + s);
            chk(T::minInsertions3(s) == r, "Code01 v3 s=" + s);
            chk(T::minInsertions4(s) == r, "Code01 v4 s=" + s);
        }
    }

    // 2. 随机四字母串，长度 1~14
    const string abc = "abcd";
    for (int t = 0; t < 400; t++) {
        int len = rnd(1, 14);
        string s(len, 'a');
        for (int i = 0; i < len; i++) s[i] = abc[rnd(0, 3)];
        int r = refMinInsertions(s);
        chk(T::minInsertions1(s) == r, "Code01 random v1 s=" + s);
        chk(T::minInsertions2(s) == r, "Code01 random v2 s=" + s);
        chk(T::minInsertions3(s) == r, "Code01 random v3 s=" + s);
        chk(T::minInsertions4(s) == r, "Code01 random v4 s=" + s);
    }

    // 3. 边界：单字符 / 双字符 / 已回文
    chk(T::minInsertions4("a") == 0, "Code01 n=1");
    chk(T::minInsertions4("ab") == 1, "Code01 n=2 不同");
    chk(T::minInsertions4("aa") == 0, "Code01 n=2 相同");
    chk(T::minInsertions4("abacaba") == 0, "Code01 回文串");

    // 4. 最大数据边界：长度 500（LeetCode 上限）
    for (int t = 0; t < 20; t++) {
        int len = 500;
        string s(len, 'a');
        for (int i = 0; i < len; i++) s[i] = (char)('a' + rnd(0, 25));
        int r = refMinInsertions(s);
        chk(T::minInsertions3(s) == r, "Code01 big v3");
        chk(T::minInsertions4(s) == r, "Code01 big v4");
    }
    // 极端：长度 500 全部相同 / 全部两两不同
    {
        string same(500, 'z');
        chk(T::minInsertions3(same) == 0, "Code01 big 同字符 v3");
        chk(T::minInsertions4(same) == 0, "Code01 big 同字符 v4");
    }
}

// ------------------------------------------------------------
// Code02 独立实现：不区分先手后手的总分，直接算「先手得分 - 后手得分」的最大值
//   diff(l,r) = max(nums[l] - diff(l+1,r), nums[r] - diff(l,r-1))
// 先手赢 <=> diff(0,n-1) >= 0（平局算先手赢）
// ------------------------------------------------------------
static int refDiff(const vector<int>& a, int l, int r) {
    if (l == r) return a[l];
    return max(a[l] - refDiff(a, l + 1, r), a[r] - refDiff(a, l, r - 1));
}

static void testCode02() {
    using T = Code02_PredictTheWinner;

    // 1. 长度 1~4、取值 0~3 全部穷举
    for (int n = 1; n <= 4; n++) {
        int total = 1;
        for (int i = 0; i < n; i++) total *= 4;
        for (int code = 0; code < total; code++) {
            vector<int> a(n);
            int x = code;
            for (int i = 0; i < n; i++) { a[i] = x % 4; x /= 4; }
            bool r = refDiff(a, 0, n - 1) >= 0;
            chk(T::predictTheWinner1(a) == r, "Code02 v1");
            chk(T::predictTheWinner2(a) == r, "Code02 v2");
            chk(T::predictTheWinner3(a) == r, "Code02 v3");
        }
    }

    // 2. 随机长度 5~10
    for (int t = 0; t < 600; t++) {
        int n = rnd(5, 10);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 10);
        bool r = refDiff(a, 0, n - 1) >= 0;
        chk(T::predictTheWinner1(a) == r, "Code02 random v1");
        chk(T::predictTheWinner2(a) == r, "Code02 random v2");
        chk(T::predictTheWinner3(a) == r, "Code02 random v3");
    }

    // 3. 平衡用例：一奇一偶交替，先手按理占优 / 平局
    {
        vector<int> a{1, 5, 2};
        chk(T::predictTheWinner3(a) == (refDiff(a, 0, 2) >= 0), "Code02 case1");
        vector<int> b{1, 5, 233, 7};
        chk(T::predictTheWinner3(b) == (refDiff(b, 0, 3) >= 0), "Code02 case2");
        vector<int> c{0, 0};
        chk(T::predictTheWinner3(c) == true, "Code02 平局算赢");
    }

    // 4. 最大数据边界：n = 20，nums[i] = 10^7（和 2*10^8，int 不溢出）
    for (int t = 0; t < 200; t++) {
        int n = 20;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 1) ? 10000000 : rnd(0, 10000000);
        bool r = refDiff(a, 0, n - 1) >= 0;
        chk(T::predictTheWinner2(a) == r, "Code02 big v2");
        chk(T::predictTheWinner3(a) == r, "Code02 big v3");
    }
}

// ------------------------------------------------------------
// Code03 独立实现：枚举所有三角剖分（从对角线集合里选 n-3 条，两两不交）
//   再用「割耳朵」累加三角形得分，取最小值
// ------------------------------------------------------------
static bool crossSeg(int a, int b, int c, int d) {
    // a<b, c<d。共端点的两条弦（如 (0,3) 与 (1,3)）不算相交，必须先排掉，
    // 否则「恰好一个端点落在 (a,b) 内部」这条判据会把共端点误判成交叉。
    if (a == c || a == d || b == c || b == d) return false;
    // 弦相交 <=> 恰好一个端点在 (a,b) 内部
    return ((a < c && c < b) != (a < d && d < b));
}

static int bruteTriScore(const vector<int>& val) {
    int n = (int)val.size();
    if (n < 3) return 0;
    vector<pair<int, int>> diag;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            bool isEdge = (j == i + 1) || (i == 0 && j == n - 1);
            if (!isEdge) diag.push_back({i, j});
        }
    }
    int need = n - 3;
    int best = INT_MAX;
    vector<int> pick;
    function<void(int)> rec = [&](int start) {
        if ((int)pick.size() == need) {
            for (size_t x = 0; x < pick.size(); x++) {
                for (size_t y = x + 1; y < pick.size(); y++) {
                    if (crossSeg(diag[pick[x]].first, diag[pick[x]].second,
                                 diag[pick[y]].first, diag[pick[y]].second)) {
                        return; // 对角线相交，不是合法剖分
                    }
                }
            }
            set<pair<int, int>> es;
            for (int i = 0; i < n; i++) {
                int j = (i + 1) % n;
                es.insert({min(i, j), max(i, j)});
            }
            for (int id : pick) es.insert(diag[id]);
            vector<bool> alive(n, true);
            int score = 0;
            int cnt = n;
            while (cnt > 3) {
                vector<int> ring;
                for (int i = 0; i < n; i++) {
                    if (alive[i]) ring.push_back(i);
                }
                int sz = (int)ring.size();
                bool found = false;
                for (int t = 0; t < sz; t++) {
                    int pv = ring[(t + sz - 1) % sz];
                    int cu = ring[t];
                    int nx = ring[(t + 1) % sz];
                    if (es.find({min(pv, nx), max(pv, nx)}) != es.end()) {
                        score += val[pv] * val[cu] * val[nx];
                        alive[cu] = false;
                        found = true;
                        break;
                    }
                }
                if (!found) return;
                cnt--;
            }
            vector<int> rest;
            for (int i = 0; i < n; i++) {
                if (alive[i]) rest.push_back(i);
            }
            score += val[rest[0]] * val[rest[1]] * val[rest[2]];
            best = min(best, score);
            return;
        }
        for (int i = start; i < (int)diag.size(); i++) {
            pick.push_back(i);
            rec(i + 1);
            pick.pop_back();
        }
    };
    rec(0);
    return best;
}

static void testCode03() {
    using T = Code03_MinimumScoreTriangulationOfPolygon;

    // 1. 题面样例
    {
        vector<int> a{1, 2, 3};
        chk(T::minScoreTriangulation1(a) == 6, "Code03 样例1");
        chk(T::minScoreTriangulation2(a) == 6, "Code03 样例1 v2");
        vector<int> b{3, 7, 4, 5};
        chk(T::minScoreTriangulation1(b) == 144, "Code03 样例2");
        chk(T::minScoreTriangulation2(b) == 144, "Code03 样例2 v2");
        vector<int> c{1, 3, 1, 4, 1, 5};
        chk(T::minScoreTriangulation1(c) == 13, "Code03 样例3");
        chk(T::minScoreTriangulation2(c) == 13, "Code03 样例3 v2");
    }

    // 2. n = 3..7 与「枚举全部三角剖分」对拍
    for (int n = 3; n <= 7; n++) {
        for (int t = 0; t < 60; t++) {
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(1, 20);
            int r = bruteTriScore(a);
            chk(T::minScoreTriangulation1(a) == r, "Code03 brute v1 n=" + to_string(n));
            chk(T::minScoreTriangulation2(a) == r, "Code03 brute v2 n=" + to_string(n));
        }
    }

    // 3. 最大值边界：n = 50，values[i] = 100（LeetCode 上限，答案约 48*10^6，int 不溢出）
    {
        int n = 50;
        vector<int> a(n, 100);
        chk(T::minScoreTriangulation2(a) == T::minScoreTriangulation1(a), "Code03 big 全 100");
        chk(T::minScoreTriangulation2(a) == (n - 2) * 100 * 100 * 100, "Code03 big 全 100 分数");
        for (int t = 0; t < 5; t++) {
            vector<int> b(n);
            for (int i = 0; i < n; i++) b[i] = rnd(1, 100);
            chk(T::minScoreTriangulation1(b) == T::minScoreTriangulation2(b), "Code03 big random");
        }
    }
}

// ------------------------------------------------------------
// Code04 独立实现：枚举切割顺序的全部排列，按「当前这段长度」直接模拟累加
// ------------------------------------------------------------
static int bruteCutCost(int n, vector<int> cuts) {
    sort(cuts.begin(), cuts.end());
    int best = INT_MAX;
    do {
        set<int> bd{0, n};
        int cost = 0;
        for (int c : cuts) {
            auto it = bd.insert(c).first;
            auto hi = next(it);
            auto lo = prev(it);
            cost += *hi - *lo;
        }
        best = min(best, cost);
    } while (next_permutation(cuts.begin(), cuts.end()));
    return best;
}

static void testCode04() {
    using T = Code04_MinimumCostToCutAStick;

    // 1. 题面样例
    {
        vector<int> c1{1, 3, 4, 5};
        chk(T::minCost1(7, c1) == 16, "Code04 样例1");
        chk(T::minCost2(7, c1) == 16, "Code04 样例1 v2");
        vector<int> c2{5, 6, 1, 4, 2};
        chk(T::minCost1(9, c2) == 22, "Code04 样例2");
        chk(T::minCost2(9, c2) == 22, "Code04 样例2 v2");
    }

    // 2. 小数据与「枚举全部切割顺序」对拍（m <= 7，7! = 5040）
    for (int t = 0; t < 200; t++) {
        int m = rnd(1, 7);
        int n = rnd(m + 1, 25);
        // 从 1..n-1 里挑 m 个不同位置
        vector<int> pool;
        for (int i = 1; i < n; i++) pool.push_back(i);
        shuffle(pool.begin(), pool.end(), rng);
        vector<int> cuts(pool.begin(), pool.begin() + m);
        int r = bruteCutCost(n, cuts);
        chk(T::minCost1(n, cuts) == r, "Code04 brute v1");
        chk(T::minCost2(n, cuts) == r, "Code04 brute v2");
    }

    // 3. 单切点 / 切点全相邻
    {
        vector<int> c1{2};
        chk(T::minCost2(5, c1) == 5, "Code04 单切点");
        vector<int> c2{1, 2, 3};
        chk(T::minCost1(4, c2) == bruteCutCost(4, c2), "Code04 相邻切点 v1");
        chk(T::minCost2(4, c2) == bruteCutCost(4, c2), "Code04 相邻切点 v2");
    }

    // 4. 最大数据边界：n = 10^6，m = 100 个切点（答案上界 100*10^6 = 10^8，int 不溢出）
    for (int t = 0; t < 5; t++) {
        int n = 1000000;
        int m = 100;
        vector<int> pool;
        for (int i = 1; i <= 1000000; i += 9999) pool.push_back(i);
        shuffle(pool.begin(), pool.end(), rng);
        vector<int> cuts(pool.begin(), pool.begin() + m);
        chk(T::minCost1(n, cuts) == T::minCost2(n, cuts), "Code04 big v1 vs v2");
    }
    {
        // 等距 100 个切点，理论最优 = 每刀都切成等长段时总成本可估算；
        // 这里只做 v1/v2 一致性与上界检查
        int n = 1000000;
        vector<int> cuts;
        for (int i = 1; i <= 100; i++) cuts.push_back(i * 9999);
        int a1 = T::minCost1(n, cuts);
        int a2 = T::minCost2(n, cuts);
        chk(a1 == a2, "Code04 big 等距 v1 vs v2");
        chk(a2 <= 100 * n, "Code04 big 上界");
    }
}

// ------------------------------------------------------------
// Code05 独立实现：枚举全部戳破顺序，按当前剩余气球直接模拟
// ------------------------------------------------------------
static int bruteBurst(const vector<int>& nums) {
    int n = (int)nums.size();
    if (n == 0) return 0;
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    int best = 0;
    do {
        vector<int> alive(n);
        iota(alive.begin(), alive.end(), 0);
        long long score = 0;
        for (int t : perm) {
            int p = (int)(find(alive.begin(), alive.end(), t) - alive.begin());
            int L = (p == 0) ? 1 : nums[alive[p - 1]];
            int R = (p + 1 == (int)alive.size()) ? 1 : nums[alive[p + 1]];
            score += (long long)L * nums[t] * R;
            alive.erase(alive.begin() + p);
        }
        best = max(best, (int)score);
    } while (next_permutation(perm.begin(), perm.end()));
    return best;
}

static void testCode05() {
    using T = Code05_BurstBalloons;

    // 1. 题面样例
    {
        vector<int> a{3, 1, 5, 8};
        chk(T::maxCoins1(a) == 167, "Code05 样例1");
        chk(T::maxCoins2(a) == 167, "Code05 样例1 v2");
        vector<int> b{1, 5};
        chk(T::maxCoins1(b) == 10, "Code05 样例2");
        chk(T::maxCoins2(b) == 10, "Code05 样例2 v2");
    }

    // 2. 长度 1~6 随机，与「枚举全部戳破顺序」对拍（6! = 720）
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 6);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 20);
        int r = bruteBurst(a);
        chk(T::maxCoins1(a) == r, "Code05 brute v1");
        chk(T::maxCoins2(a) == r, "Code05 brute v2");
    }

    // 3. 全 0 / 单气球
    {
        vector<int> a{0, 0, 0};
        chk(T::maxCoins2(a) == 0, "Code05 全 0");
        vector<int> b{7};
        chk(T::maxCoins1(b) == 7, "Code05 单气球 v1");
        chk(T::maxCoins2(b) == 7, "Code05 单气球 v2");
    }

    // 4. 最大数据边界：n = 300，nums[i] = 100（答案 300*10^6 = 3*10^8，int 不溢出）
    {
        int n = 300;
        vector<int> a(n, 100);
        int r1 = T::maxCoins1(a);
        int r2 = T::maxCoins2(a);
        chk(r1 == r2, "Code05 big 全 100 v1 vs v2");
        chk(r2 > 0, "Code05 big 全 100 正数");
        for (int t = 0; t < 3; t++) {
            vector<int> b(n);
            for (int i = 0; i < n; i++) b[i] = rnd(1, 100);
            chk(T::maxCoins1(b) == T::maxCoins2(b), "Code05 big random v1 vs v2");
        }
    }
}

// ------------------------------------------------------------
// Code06 独立实现 A：枚举全部加括号方式，把每种方式的具体布尔值真的算出来
// Code06 独立实现 B：自底向上的区间 dp，long long 版本（换一种写法交叉验证）
// ------------------------------------------------------------
static void allValues(const string& s, int l, int r, vector<int>& out) {
    if (l == r) {
        out.push_back(s[l] - '0');
        return;
    }
    for (int k = l + 1; k < r; k += 2) {
        vector<int> L, R;
        allValues(s, l, k - 1, L);
        allValues(s, k + 1, r, R);
        for (int x : L) {
            for (int y : R) {
                if (s[k] == '&') out.push_back(x & y);
                else if (s[k] == '|') out.push_back(x | y);
                else out.push_back(x ^ y);
            }
        }
    }
}

static int bruteCountEval(const string& s, int want) {
    vector<int> all;
    allValues(s, 0, (int)s.size() - 1, all);
    int cnt = 0;
    for (int v : all) {
        if (v == want) cnt++;
    }
    return cnt;
}

static long long refCountEvalIter(const string& s, int want) {
    int n = (int)s.size();
    vector<vector<array<long long, 2>>> dp(n, vector<array<long long, 2>>(n, array<long long, 2>{0, 0}));
    for (int i = 0; i < n; i += 2) {
        dp[i][i][s[i] - '0'] = 1;
    }
    for (int len = 3; len <= n; len += 2) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            for (int k = l + 1; k < r; k += 2) {
                array<long long, 2> L = dp[l][k - 1];
                array<long long, 2> R = dp[k + 1][r];
                if (s[k] == '&') {
                    dp[l][r][0] += L[0] * R[0] + L[0] * R[1] + L[1] * R[0];
                    dp[l][r][1] += L[1] * R[1];
                } else if (s[k] == '|') {
                    dp[l][r][0] += L[0] * R[0];
                    dp[l][r][1] += L[0] * R[1] + L[1] * R[0] + L[1] * R[1];
                } else {
                    dp[l][r][0] += L[0] * R[0] + L[1] * R[1];
                    dp[l][r][1] += L[0] * R[1] + L[1] * R[0];
                }
            }
        }
    }
    return dp[0][n - 1][want];
}

static void testCode06() {
    using T = Code06_BooleanEvaluation;
    const string ops = "&|^";

    // 1. 题面样例
    chk(T::countEval("1^0|0|1", 0) == 2, "Code06 样例1");
    chk(T::countEval("0&0&0&1^1|0", 1) == 10, "Code06 样例2");
    chk(T::countEval("1", 1) == 1, "Code06 单操作数 真");
    chk(T::countEval("0", 1) == 0, "Code06 单操作数 假");

    // 2. 操作数 2~6 个，随机表达式，与「枚举全部加括号方式」对拍
    for (int t = 0; t < 500; t++) {
        int m = rnd(2, 6);       // 操作数个数
        string s;
        for (int i = 0; i < m; i++) {
            if (i) s.push_back(ops[rnd(0, 2)]);
            s.push_back((char)('0' + rnd(0, 1)));
        }
        for (int want = 0; want <= 1; want++) {
            int r = bruteCountEval(s, want);
            chk(T::countEval(s, want) == r, "Code06 brute s=" + s + " want=" + to_string(want));
        }
    }

    // 3. 全部长度 1~7 的表达式穷举（操作数 1~4 个）
    for (int m = 1; m <= 4; m++) {
        int len = 2 * m - 1;
        long long total = 1;
        for (int i = 0; i < m; i++) total *= 2;                 // 操作数
        for (int i = 0; i < m - 1; i++) total *= 3;             // 运算符
        for (long long code = 0; code < total; code++) {
            long long x = code;
            string s;
            for (int i = 0; i < m; i++) {
                if (i) {
                    s.push_back(ops[(int)(x % 3)]);
                    x /= 3;
                }
                s.push_back((char)('0' + (int)(x % 2)));
                x /= 2;
            }
            chk((int)s.size() == len, "Code06 生成长度");
            for (int want = 0; want <= 1; want++) {
                chk(T::countEval(s, want) == bruteCountEval(s, want), "Code06 穷举 s=" + s);
                chk(T::countEval(s, want) == (int)refCountEvalIter(s, want), "Code06 穷举 iter s=" + s);
            }
        }
    }

    // 4. 最大数据边界：长度 19（9 个运算符），与 long long 自底向上实现对拍
    for (int t = 0; t < 300; t++) {
        string s;
        for (int i = 0; i < 10; i++) {
            if (i) s.push_back(ops[rnd(0, 2)]);
            s.push_back((char)('0' + rnd(0, 1)));
        }
        for (int want = 0; want <= 1; want++) {
            long long r = refCountEvalIter(s, want);
            chk(r <= INT_MAX, "Code06 big 不溢出 int");
            chk(T::countEval(s, want) == (int)r, "Code06 big s=" + s);
        }
    }
    // 极端：全 1 用 & 连接，10 个操作数、9 个运算符。
    // 每一种加括号方式（Catalan(9) = 4862 种）结果都是 true，所以方案数就是卡特兰数。
    {
        string s;
        for (int i = 0; i < 10; i++) {
            if (i) s.push_back('&');
            s.push_back('1');
        }
        long long cat = 1; // Catalan(9) = C(18,9)/10
        for (int i = 1; i <= 9; i++) cat = cat * (9 + i) / i;
        cat /= 10;
        chk(cat == 4862, "Code06 卡特兰数自检");
        chk(T::countEval(s, 1) == (int)cat, "Code06 全 1 与 = 卡特兰数");
        chk(T::countEval(s, 0) == 0, "Code06 全 1 与 无假方案");
    }
}

int main() {
    testCode01();
    cout << "Code01 ok\n";
    testCode02();
    cout << "Code02 ok\n";
    testCode03();
    cout << "Code03 ok\n";
    testCode04();
    cout << "Code04 ok\n";
    testCode05();
    cout << "Code05 ok\n";
    testCode06();
    cout << "Code06 ok\n";
    cout << "checks = " << checks << "\n";
    cout << "all pass\n";
    return 0;
}