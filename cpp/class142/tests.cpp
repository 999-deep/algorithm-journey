// ============================================================
// 第 142 集 测试：负环与差分约束（7 个实现文件）
//   1) Code01_DifferenceConstraints1 / 2 ：两版互相对拍 + 独立 Bellman-Ford 判可行
//                                          + 小数据在盒子里全枚举暴力
//   2) Code02_KsFarm                     ：与 Bellman-Ford 判矛盾对拍 + 小数据暴力
//   3) Code03_LayoutCow                  ：与 Bellman-Ford 对拍 + 全枚举位置暴力
//                                          + 洛谷样例 27
//   4) Code04_Measurer1 / 2              ：两种二分互相对拍 + 手算样例 1.9 / -1
//   5) Code05_Balance                    ：3^n 全枚举重量暴力 + 洛谷样例 1 4 1
//   6) 最大数据边界：n = m = 5000（Code01/02）、n = 1000（Code03/04）、n = 50（Code05）
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_DifferenceConstraints1.cpp"
#include "Code01_DifferenceConstraints2.cpp"
#include "Code02_KsFarm.cpp"
#include "Code03_LayoutCow.cpp"
#include "Code04_Measurer1.cpp"
#include "Code04_Measurer2.cpp"
#include "Code05_Balance.cpp"

static std::mt19937 rng(20261211u);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static int checks = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
}

// ------------------------------------------------------------
// 独立参考实现：Bellman-Ford（和 spfa 完全不同的算法）
// 边记为 u -> v 权 w，表示约束 d[v] <= d[u] + w
// ------------------------------------------------------------
typedef array<int, 3> Edge;   // u, v, w

// 所有点初始距离 0，等价于 0 号连通超级源点；有负环返回 false（无解）
static bool refFeasible(int nodes, const vector<Edge>& es) {
    vector<long long> d(nodes, 0);
    for (int it = 0; it < nodes; it++) {
        bool upd = false;
        for (const Edge& e : es) {
            if (d[e[1]] > d[e[0]] + (long long) e[2]) {
                d[e[1]] = d[e[0]] + (long long) e[2];
                upd = true;
            }
        }
        if (!upd) return true;
    }
    return false;
}

static const long long BIG = (long long) 1e18;

// 从 s 出发的最短路，不可达返回 BIG
static vector<long long> refDist(int nodes, const vector<Edge>& es, int s) {
    vector<long long> d(nodes, BIG);
    d[s] = 0;
    for (int it = 0; it < nodes - 1; it++) {
        bool upd = false;
        for (const Edge& e : es) {
            if (d[e[0]] == BIG) continue;
            if (d[e[1]] > d[e[0]] + (long long) e[2]) {
                d[e[1]] = d[e[0]] + (long long) e[2];
                upd = true;
            }
        }
        if (!upd) break;
    }
    return d;
}

// ================= 1. Code01 模板题：两版 + 参考 + 暴力 =================

// cons 里每个是 (u, v, w)，含义 Xu - Xv <= w
struct Run1 {
    bool no;
    vector<int> dist;   // 1..n
};

static Run1 runCode01_1(int n, const vector<Edge>& cons) {
    using T = Code01_DifferenceConstraints1;
    Run1 r;
    T::n = n;
    T::m = (int) cons.size();
    T::prepare();
    for (int i = 1; i <= n; i++) T::addEdge(0, i, 0);
    for (const Edge& c : cons) T::addEdge(c[1], c[0], c[2]);  // 形式1：v -> u 权 w
    r.no = T::spfa(0);
    r.dist.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) r.dist[i] = T::dist[i];
    return r;
}

static Run1 runCode01_2(int n, const vector<Edge>& cons) {
    using T = Code01_DifferenceConstraints2;
    Run1 r;
    T::n = n;
    T::m = (int) cons.size();
    T::prepare();
    for (int i = 1; i <= n; i++) T::addEdge(0, i, 0);
    for (const Edge& c : cons) T::addEdge(c[0], c[1], -c[2]);  // 形式2：u -> v 权 -w
    r.no = T::spfa(0);
    r.dist.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) r.dist[i] = T::dist[i];
    return r;
}

// 解是否满足所有不等式
static bool sat01(int n, const vector<Edge>& cons, const vector<int>& x) {
    (void)n;   // n 由约束里显式给出，这里只为对称保留参数
    for (const Edge& c : cons) {
        long long lhs = (long long) x[c[0]] - x[c[1]];
        if (lhs > c[2]) return false;
    }
    return true;
}

// 小盒子全枚举：Xi 在 [-B, B] 里，找到一组解即认为可行
static bool bruteFeasible01(int n, const vector<Edge>& cons, int B) {
    vector<int> x(n + 1, 0);
    function<bool(int)> dfs = [&](int idx) -> bool {
        if (idx > n) return sat01(n, cons, x);
        for (int v = -B; v <= B; v++) {
            x[idx] = v;
            if (dfs(idx + 1)) return true;
        }
        return false;
    };
    return dfs(1);
}

static void testCode01Rounds() {
    for (int round = 0; round < 3000; round++) {
        int n = rndInt(1, 4);
        int m = rndInt(1, 6);
        bool big = (round % 5 == 0);
        int lim = big ? 6 : 3;
        vector<Edge> cons;
        for (int i = 0; i < m; i++) {
            int u = rndInt(1, n), v = rndInt(1, n), w = rndInt(-lim, lim);
            cons.push_back({u, v, w});
        }
        // 参考：翻译成 d[v] <= d[u] + w 后判负环；0 号点是超级源点
        vector<Edge> es;
        for (int i = 1; i <= n; i++) es.push_back({0, i, 0});
        for (const Edge& c : cons) es.push_back({c[1], c[0], c[2]});
        bool refOk = refFeasible(n + 1, es);

        Run1 r1 = runCode01_1(n, cons);
        Run1 r2 = runCode01_2(n, cons);

        check(r1.no == !refOk, "Code01_1 可行性 vs Bellman-Ford");
        check(r2.no == !refOk, "Code01_2 可行性 vs Bellman-Ford");
        check(r1.no == r2.no, "Code01_1 与 Code01_2 结论一致");

        if (!r1.no) {
            check(sat01(n, cons, r1.dist), "Code01_1 输出的解满足全部不等式");
            check(sat01(n, cons, r2.dist), "Code01_2 输出的解满足全部不等式");
        }
        // 小数据再加一层「盒子里全枚举」的暴力
        if (n <= 3 && lim <= 3) {
            bool bf = bruteFeasible01(n, cons, 12);
            check(bf == refOk, "Code01 盒子里全枚举 vs Bellman-Ford 可行性");
        }
    }
}

// ================= 2. Code02 小k的农场 =================

// rel: (type, u, v, c)，type 3 时 c 无用
static bool runCode02(int n, const vector<array<int, 4>>& rel) {
    using T = Code02_KsFarm;
    T::n = n;
    T::m = (int) rel.size();
    T::prepare();
    for (int i = 1; i <= n; i++) T::addEdge(0, i, 0);
    for (const auto& r : rel) {
        if (r[0] == 1) {
            T::addEdge(r[1], r[2], -r[3]);
        } else if (r[0] == 2) {
            T::addEdge(r[2], r[1], r[3]);
        } else {
            T::addEdge(r[1], r[2], 0);
            T::addEdge(r[2], r[1], 0);
        }
    }
    return T::spfa(0);   // true 表示有矛盾
}

static bool sat02(int n, const vector<array<int, 4>>& rel, const vector<int>& x) {
    (void)n;
    for (const auto& r : rel) {
        int u = r[1], v = r[2], c = r[3];
        if (r[0] == 1) {
            if ((long long) x[u] - x[v] < c) return false;   // a 比 b 至少多 c
        } else if (r[0] == 2) {
            if ((long long) x[u] - x[v] > c) return false;   // a 比 b 至多 多 c
        } else {
            if (x[u] != x[v]) return false;
        }
    }
    return true;
}

static bool bruteFeasible02(int n, const vector<array<int, 4>>& rel, int B) {
    vector<int> x(n + 1, 0);
    function<bool(int)> dfs = [&](int idx) -> bool {
        if (idx > n) return sat02(n, rel, x);
        for (int v = -B; v <= B; v++) {
            x[idx] = v;
            if (dfs(idx + 1)) return true;
        }
        return false;
    };
    return dfs(1);
}

static void testCode02Rounds() {
    for (int round = 0; round < 2000; round++) {
        int n = rndInt(1, 4);
        int m = rndInt(1, 6);
        vector<array<int, 4>> rel;
        for (int i = 0; i < m; i++) {
            int type = rndInt(1, 3);
            int u = rndInt(1, n), v = rndInt(1, n);
            int c = (type == 3) ? 0 : rndInt(1, 3);
            rel.push_back({type, u, v, c});
        }
        vector<Edge> es;
        for (int i = 1; i <= n; i++) es.push_back({0, i, 0});
        for (const auto& r : rel) {
            if (r[0] == 1) es.push_back({r[1], r[2], -r[3]});
            else if (r[0] == 2) es.push_back({r[2], r[1], r[3]});
            else { es.push_back({r[1], r[2], 0}); es.push_back({r[2], r[1], 0}); }
        }
        bool refOk = refFeasible(n + 1, es);
        bool no = runCode02(n, rel);
        check(no == !refOk, "Code02 结论 vs Bellman-Ford");
        if (n <= 3) {
            check(bruteFeasible02(n, rel, 10) == refOk, "Code02 盒子里全枚举 vs Bellman-Ford");
        }
    }
}

// ================= 3. Code03 布局奶牛 =================

static vector<Edge> build03(int n, const vector<Edge>& fr, const vector<Edge>& en) {
    vector<Edge> es;
    for (int i = 1; i <= n; i++) es.push_back({0, i, 0});
    for (const Edge& e : fr) es.push_back(e);              // u -> v 权 w
    for (const Edge& e : en) es.push_back({e[1], e[0], -e[2]});  // v -> u 权 -w
    for (int i = 1; i < n; i++) es.push_back({i + 1, i, 0});
    return es;
}

static int runCode03(int n, const vector<Edge>& fr, const vector<Edge>& en) {
    using T = Code03_LayoutCow;
    T::n = n;
    T::m1 = (int) fr.size();
    T::m2 = (int) en.size();
    T::prepare();
    for (int i = 1; i <= n; i++) T::addEdge(0, i, 0);
    for (const Edge& e : fr) T::addEdge(e[0], e[1], e[2]);
    for (const Edge& e : en) T::addEdge(e[1], e[0], -e[2]);
    for (int i = 1; i < n; i++) T::addEdge(i + 1, i, 0);
    int ans = T::spfa(0);
    if (ans == -1) return -1;
    return T::spfa(1);
}

// 全枚举位置：p1 = 0，p 单调不减，最大值超出 B 视为可以无穷远
// B 取 n * 最大边权 + 2：有界时 pn <= (n-1) * 最大边权，一定落在盒子里
static int bruteLayout(int n, const vector<Edge>& fr, const vector<Edge>& en) {
    int maxW = 1;
    for (const Edge& e : fr) maxW = max(maxW, e[2]);
    for (const Edge& e : en) maxW = max(maxW, e[2]);
    const int B = n * maxW + 2;
    vector<int> p(n + 1, 0);
    int best = -1;
    function<void(int)> dfs = [&](int idx) {
        if (idx > n) {
            for (const Edge& f : fr) if (p[f[1]] - p[f[0]] > f[2]) return;
            for (const Edge& e : en) if (p[e[1]] - p[e[0]] < e[2]) return;
            best = max(best, p[n]);
            return;
        }
        for (int x = p[idx - 1]; x <= B; x++) {
            p[idx] = x;
            dfs(idx + 1);
        }
    };
    p[1] = 0;
    dfs(2);
    if (best < 0) return -1;
    if (best == B) return -2;
    return best;
}

static void testCode03Rounds() {
    // 洛谷样例
    {
        vector<Edge> fr = {{1, 3, 10}, {2, 4, 20}};
        vector<Edge> en = {{2, 3, 3}};
        check(runCode03(4, fr, en) == 27, "Code03 洛谷样例 = 27");
        check(bruteLayout(4, fr, en) == 27, "Code03 洛谷样例暴力 = 27");
    }
    for (int round = 0; round < 1200; round++) {
        int n = rndInt(2, 4);
        int m1 = rndInt(0, 2), m2 = rndInt(0, 2);
        vector<Edge> fr, en;
        for (int i = 0; i < m1; i++) {
            int u = rndInt(1, n - 1), v = rndInt(u + 1, n), w = rndInt(1, 4);
            fr.push_back({u, v, w});
        }
        for (int i = 0; i < m2; i++) {
            int u = rndInt(1, n - 1), v = rndInt(u + 1, n), w = rndInt(1, 4);
            en.push_back({u, v, w});
        }
        vector<Edge> es = build03(n, fr, en);
        int expect;
        if (!refFeasible(n + 1, es)) {
            expect = -1;
        } else {
            vector<long long> d = refDist(n + 1, es, 1);
            expect = (d[n] >= BIG) ? -2 : (int) d[n];
        }
        int got = runCode03(n, fr, en);
        check(got == expect, "Code03 vs Bellman-Ford（" + to_string(n) + " 头牛）");
        check(got == bruteLayout(n, fr, en), "Code03 vs 全枚举位置暴力");
    }
}

// ================= 4. Code04 倍杀测量者 =================

struct Vow { int type, u, v, k; };
struct Score { int u, w; };

static double runMeasurer1(int n, const vector<Vow>& vows, const vector<Score>& scores) {
    using T = Code04_Measurer1;
    T::n = n;
    T::m1 = (int) vows.size();
    T::m2 = (int) scores.size();
    for (size_t i = 0; i < vows.size(); i++) {
        T::vow[i + 1][0] = vows[i].type;
        T::vow[i + 1][1] = vows[i].u;
        T::vow[i + 1][2] = vows[i].v;
        T::vow[i + 1][3] = vows[i].k;
    }
    for (size_t i = 0; i < scores.size(); i++) {
        T::score[i + 1][0] = scores[i].u;
        T::score[i + 1][1] = scores[i].w;
    }
    return T::compute();
}

static double runMeasurer2(int n, const vector<Vow>& vows, const vector<Score>& scores) {
    using T = Code04_Measurer2;
    T::n = n;
    T::m1 = (int) vows.size();
    T::m2 = (int) scores.size();
    for (size_t i = 0; i < vows.size(); i++) {
        T::vow[i + 1][0] = vows[i].type;
        T::vow[i + 1][1] = vows[i].u;
        T::vow[i + 1][2] = vows[i].v;
        T::vow[i + 1][3] = vows[i].k;
    }
    for (size_t i = 0; i < scores.size(); i++) {
        T::score[i + 1][0] = scores[i].u;
        T::score[i + 1][1] = scores[i].w;
    }
    return T::compute();
}

static void testCode04() {
    // 手算样例：1 号 10 分、2 号 100 分，誓言「1 没 2 倍杀 2」
    // 穿女装条件 10 < 100*(2-ans) => ans < 1.9，最大 ans = 1.9
    {
        vector<Vow> vows = {{1, 1, 2, 2}};
        vector<Score> scores = {{1, 10}, {2, 100}};
        double a = runMeasurer1(2, vows, scores);
        double b = runMeasurer2(2, vows, scores);
        check(fabs(a - 1.9) < 1e-3, "Code04 手算样例 Measurer1 = 1.9");
        check(fabs(b - 1.9) < 1e-3, "Code04 手算样例 Measurer2 = 1.9");
    }
    // 已经没人穿女装：1 号 100 分、2 号 10 分，1 已经 10 倍杀 2 >= 2
    {
        vector<Vow> vows = {{1, 1, 2, 2}};
        vector<Score> scores = {{1, 100}, {2, 10}};
        check(runMeasurer1(2, vows, scores) == 0, "Code04 无人穿女装返回 0（主函数打印 -1）");
    }
    // 两种二分写法互相盯：随机小数据
    for (int round = 0; round < 150; round++) {
        int n = rndInt(2, 6);
        int m1 = rndInt(1, 4), m2 = rndInt(1, 3);
        vector<Vow> vows;
        for (int i = 0; i < m1; i++) {
            int u = rndInt(1, n), v = rndInt(1, n);
            vows.push_back({rndInt(1, 2), u, v, rndInt(1, 4)});
        }
        vector<Score> scores;
        for (int i = 0; i < m2; i++) {
            scores.push_back({rndInt(1, n), rndInt(1, 1000)});
        }
        double a = runMeasurer1(n, vows, scores);
        double b = runMeasurer2(n, vows, scores);
        check(fabs(a - b) < 2e-3, "Code04 两种二分写法结果一致");
    }
}

// ================= 5. Code05 天平 =================

static array<int, 3> runCode05(int n, int a, int b, const vector<string>& mat) {
    using T = Code05_Balance;
    T::n = n;
    T::a = a;
    T::b = b;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            T::s[i][j] = mat[i - 1][j - 1];
        }
    }
    T::compute();
    return {T::ans1, T::ans2, T::ans3};
}

// 3^n 全枚举重量，统计每对「一定左重 / 一定一样 / 一定右重」
static array<int, 3> bruteBalance(int n, int a, int b, const vector<string>& mat) {
    vector<int> w(n + 1, 1);
    vector<vector<int>> minD(n + 1, vector<int>(n + 1, 100));
    vector<vector<int>> maxD(n + 1, vector<int>(n + 1, -100));
    bool any = false;
    function<void(int)> dfs = [&](int idx) {
        if (idx > n) {
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= n; j++) {
                    char c = mat[i - 1][j - 1];
                    if (c == '+' && w[i] <= w[j]) return;
                    if (c == '-' && w[i] >= w[j]) return;
                    if (c == '=' && w[i] != w[j]) return;
                }
            }
            any = true;
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j < i; j++) {
                    if (i == a || i == b || j == a || j == b) continue;
                    int diff = w[a] + w[b] - w[i] - w[j];
                    minD[i][j] = min(minD[i][j], diff);
                    maxD[i][j] = max(maxD[i][j], diff);
                }
            }
            return;
        }
        for (int v = 1; v <= 3; v++) {
            w[idx] = v;
            dfs(idx + 1);
        }
    };
    dfs(1);
    array<int, 3> res = {0, 0, 0};
    if (!any) return res;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < i; j++) {
            if (i == a || i == b || j == a || j == b) continue;
            if (minD[i][j] > 0) res[0]++;
            else if (minD[i][j] == 0 && maxD[i][j] == 0) res[1]++;
            else if (maxD[i][j] < 0) res[2]++;
        }
    }
    return res;
}

static void testCode05() {
    // 洛谷样例
    {
        // 用 \? 转义，避免源码里出现 ??- 这种三字符组
        vector<string> mat = { "\?+\?\?\?\?", "-\?+\?\?\?", "\?-\?\?\?\?",
                               "\?\?\?\?+\?", "\?\?\?-?+", "\?\?\?\?-?" };
        array<int, 3> r = runCode05(6, 2, 5, mat);
        check(r[0] == 1 && r[1] == 4 && r[2] == 1, "Code05 洛谷样例 = 1 4 1");
        array<int, 3> br = bruteBalance(6, 2, 5, mat);
        check(br == r, "Code05 洛谷样例与暴力一致");
    }
    // 随机一致矩阵：先取一份真实重量，再随机把关系改成 '?'
    for (int round = 0; round < 300; round++) {
        int n = rndInt(3, 6);
        int a = rndInt(1, n), b = rndInt(1, n);
        while (b == a) b = rndInt(1, n);
        vector<int> w(n + 1);
        for (int i = 1; i <= n; i++) w[i] = rndInt(1, 3);
        vector<string> mat(n, string(n, '?'));
        for (int i = 1; i <= n; i++) {
            mat[i - 1][i - 1] = '=';
            for (int j = i + 1; j <= n; j++) {
                if (rndInt(0, 2) == 0) continue;   // 三成概率留 '?'
                // 关系矩阵必须对称：(i,j) 与 (j,i) 一起决定
                char cij = (w[i] > w[j]) ? '+' : (w[i] < w[j] ? '-' : '=');
                char cji = (cij == '+') ? '-' : (cij == '-' ? '+' : '=');
                mat[i - 1][j - 1] = cij;
                mat[j - 1][i - 1] = cji;
            }
        }
        array<int, 3> got = runCode05(n, a, b, mat);
        array<int, 3> want = bruteBalance(n, a, b, mat);
        if (!(got == want)) {
            cout << "case n=" << n << " a=" << a << " b=" << b << "\n";
            for (const string& row : mat) cout << row << "\n";
            cout << "got " << got[0] << " " << got[1] << " " << got[2]
                 << " want " << want[0] << " " << want[1] << " " << want[2] << "\n";
        }
        check(got == want, "Code05 vs 3^n 全枚举");
    }
}

// ================= 6. 最大数据边界 =================

static void testMaxData() {
    // ---- Code01：n = m = 5000，全部是 Xi - X1 <= 0 ----
    {
        int n = 5000, m = 5000;
        vector<Edge> cons;
        for (int i = 1; i <= m; i++) cons.push_back({i % n + 1, 1, 0});
        Run1 r1 = runCode01_1(n, cons);
        Run1 r2 = runCode01_2(n, cons);
        check(!r1.no && !r2.no, "Code01 最大数据有解");
        check(sat01(n, cons, r1.dist) && sat01(n, cons, r2.dist), "Code01 最大数据解合法");
    }
    // ---- Code01：n = m = 5000，必出负环 ----
    {
        int n = 5000, m = 5000;
        vector<Edge> cons;
        for (int i = 1; i < n; i++) cons.push_back({i, i + 1, -1});
        cons.push_back({n, 1, -1});
        while ((int) cons.size() < m) cons.push_back({1, 2, 1});
        Run1 r1 = runCode01_1(n, cons);
        Run1 r2 = runCode01_2(n, cons);
        check(r1.no && r2.no, "Code01 最大数据环上有负环 -> NO");
    }
    // ---- Code02：n = m = 5000，全 type2（必然 Yes）----
    {
        int n = 5000, m = 5000;
        vector<array<int, 4>> rel;
        for (int i = 1; i <= m; i++) rel.push_back({2, i % n + 1, 1, 0});
        check(!runCode02(n, rel), "Code02 最大数据（全 type2）-> Yes");
    }
    // ---- Code02：n = m = 5000，type1 与 type2 直接打架 ----
    {
        int n = 5000, m = 5000;
        vector<array<int, 4>> rel;
        rel.push_back({1, 1, 2, 5});   // X1 - X2 >= 5
        rel.push_back({2, 1, 2, 4});   // X1 - X2 <= 4
        while ((int) rel.size() < m) rel.push_back({3, 3, 4, 0});
        check(runCode02(n, rel), "Code02 最大数据（1 和 2 矛盾）-> No");
    }
    // ---- Code03：n = 1000，m1 = m2 = 1000 ----
    {
        int n = 1000;
        vector<Edge> fr, en;
        for (int i = 1; i <= 1000; i++) {
            int u = i % (n - 1) + 1;
            fr.push_back({u, u + 1, 3});
        }
        for (int i = 1; i <= 1000; i++) {
            int u = i % (n - 2) + 1;
            en.push_back({u, u + 2, 1});
        }
        vector<Edge> es = build03(n, fr, en);
        int expect;
        if (!refFeasible(n + 1, es)) {
            expect = -1;
        } else {
            vector<long long> d = refDist(n + 1, es, 1);
            expect = (d[n] >= BIG) ? -2 : (int) d[n];
        }
        check(runCode03(n, fr, en) == expect, "Code03 最大数据 vs Bellman-Ford");
    }
    // ---- Code04：n = m1 = m2 = 1000（原版 MAXM = 3001 会越界的那组）----
    {
        int n = 1000;
        vector<Vow> vows;
        for (int i = 1; i <= 1000; i++) {
            int u = i % n + 1, v = (i * 7) % n + 1;
            vows.push_back({1, u, v, 10});
        }
        vector<Score> scores;
        for (int i = 1; i <= 1000; i++) scores.push_back({i, 1000});
        double a = runMeasurer1(n, vows, scores);
        double b = runMeasurer2(n, vows, scores);
        check(a >= 0 && b >= 0, "Code04 最大数据不越界、能跑完");
        check(fabs(a - b) < 1e-2, "Code04 最大数据两版接近");
    }
    // ---- Code05：n = 50 全 '?' ----
    {
        int n = 50;
        vector<string> mat(n, string(n, '?'));
        for (int i = 0; i < n; i++) mat[i][i] = '=';
        array<int, 3> r = runCode05(n, 1, 2, mat);
        check(r[0] == 0 && r[1] == 0 && r[2] == 0, "Code05 n=50 全 '?' -> 0 0 0");
    }
    // ---- Code05：n = 50 全 '=' ----
    {
        int n = 50;
        vector<string> mat(n, string(n, '='));
        array<int, 3> r = runCode05(n, 1, 2, mat);
        int pairs = (n - 2) * (n - 3) / 2;
        check(r[0] == 0 && r[1] == pairs && r[2] == 0, "Code05 n=50 全 '=' -> 0 C(48,2) 0");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testCode01Rounds();
    testCode02Rounds();
    testCode03Rounds();
    testCode04();
    testCode05();
    testMaxData();

    cout << "all pass  (" << checks << " checks)\n";
    return 0;
}