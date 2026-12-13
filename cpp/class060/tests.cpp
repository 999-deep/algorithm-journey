// ============================================================
// 第 060 集【必备】拓扑排序的扩展技巧  ·  tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe ; ./tests.exe
// 内容：4 个 cpp 的暴力对拍 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_FoodLines.cpp"
#include "Code02_LoudAndRich.cpp"
#include "Code03_ParallelCoursesIII.cpp"
#include "Code04_MaximumEmployeesToBeInvitedToAMeeting.cpp"

#include <random>

static mt19937 rng(60);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// ============================================================
// Code01 : 最大食物链计数（洛谷 P4017）
// 独立暴力：从每个入度 0 的点出发，递归枚举每一条路径，
//          走到出度 0 的点（顶级捕食者）就计 1 条链。
// ============================================================
static long long b01dfs(int u, const vector<vector<int>>& adj) {
    if (adj[u].empty()) return 1;          // 没有后继 = 顶级捕食者，一条链到此结束
    long long s = 0;
    for (int v : adj[u]) s += b01dfs(v, adj);
    return s;
}

static void test01() {
    const int MOD = 80112002;
    // ---- 小数据对拍 ----
    for (int tc = 0; tc < 2000; tc++) {
        int n = rnd(2, 7);
        vector<vector<int>> adj(n + 1);
        vector<int> indeg(n + 1, 0);
        vector<vector<int>> edges;
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (rnd(0, 100) < 40) {
                    adj[i].push_back(j);
                    indeg[j]++;
                    edges.push_back({i, j});
                }
            }
        }
        // 暴力
        long long want = 0;
        for (int i = 1; i <= n; i++) {
            if (indeg[i] == 0) want += b01dfs(i, adj);
        }
        want %= MOD;
        // 被测实现
        Code01_FoodLines::n = n;
        Code01_FoodLines::m = (int)edges.size();
        Code01_FoodLines::build(n);
        for (auto& e : edges) {
            Code01_FoodLines::addEdge(e[0], e[1]);
            Code01_FoodLines::indegree[e[1]]++;
        }
        int got = Code01_FoodLines::ways();
        if (got != (int)want) {
            cout << "Code01 FAIL tc=" << tc << " n=" << n << " got=" << got
                 << " want=" << want << "\n";
            for (auto& e : edges) cout << "  " << e[0] << "->" << e[1] << "\n";
            exit(1);
        }
    }
    cout << "Code01 小数据对拍 ok\n";

    // ---- 边界 1：n = 5000 的「爬楼梯」链，答案 = 走 1 步或 2 步的方案数 ----
    // 边 i->i+1、i->i+2，唯一源点 1，唯一汇点 n，路径数满足 f[d] = f[d-1] + f[d-2]
    {
        int n = 5000;
        Code01_FoodLines::n = n;
        Code01_FoodLines::build(n);
        for (int i = 1; i <= n; i++) {
            if (i + 1 <= n) { Code01_FoodLines::addEdge(i, i + 1); Code01_FoodLines::indegree[i + 1]++; }
            if (i + 2 <= n) { Code01_FoodLines::addEdge(i, i + 2); Code01_FoodLines::indegree[i + 2]++; }
        }
        vector<int> f(n, 0);
        f[0] = 1;
        if (n - 1 >= 1) f[1] = 1;
        for (int d = 2; d <= n - 1; d++) f[d] = (f[d - 1] + f[d - 2]) % MOD;
        int want = f[n - 1];
        int got = Code01_FoodLines::ways();
        if (got != want) {
            cout << "Code01 FAIL fib n=" << n << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "Code01 边界 n=5000 取模 ok\n";

    // ---- 边界 2：m 顶到 MAXM-1 = 500000 条边 ----
    // 500 个源点(1..500) 各自连到 1000 个汇点(501..1500)，答案 = 500 * 1000
    {
        int n = 1500;
        Code01_FoodLines::n = n;
        Code01_FoodLines::build(n);
        int m = 0;
        for (int u = 1; u <= 500; u++) {
            for (int v = 501; v <= 1500; v++) {
                Code01_FoodLines::addEdge(u, v);
                Code01_FoodLines::indegree[v]++;
                m++;
            }
        }
        if (m != 500000) { cout << "Code01 FAIL build m=" << m << "\n"; exit(1); }
        int got = Code01_FoodLines::ways();
        int want = 500 * 1000;
        if (got != want) {
            cout << "Code01 FAIL maxm got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "Code01 边界 m=500000 ok\n";

    // ---- 边界 3：答案必须取模（20 层 × 3 点，完全二分连边，答案 = 3^20） ----
    {
        int layers = 20, w = 3, n = layers * w;
        Code01_FoodLines::n = n;
        Code01_FoodLines::build(n);
        for (int t = 0; t + 1 < layers; t++) {
            for (int a = 0; a < w; a++) {
                for (int b = 0; b < w; b++) {
                    int u = t * w + a + 1, v = (t + 1) * w + b + 1;
                    Code01_FoodLines::addEdge(u, v);
                    Code01_FoodLines::indegree[v]++;
                }
            }
        }
        long long want = 1;
        for (int i = 0; i < layers; i++) want = want * 3 % MOD;
        int got = Code01_FoodLines::ways();
        if (got != (int)want) {
            cout << "Code01 FAIL mod got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "Code01 边界 3^20 取模 ok\n";
    cout << "Code01 ok\n";
}

// ============================================================
// Code02 : 喧闹和富有（LeetCode 851）
// 独立暴力：对每个 x，沿反向边求出所有「比 x 有钱或等于 x」的人，
//          取 quiet 最小者。
// ============================================================
static vector<int> brute02(const vector<vector<int>>& richer, const vector<int>& quiet) {
    int n = (int)quiet.size();
    vector<vector<int>> rev(n);          // rev[b] = 所有直接比 b 有钱的人
    for (auto& r : richer) rev[r[1]].push_back(r[0]);
    vector<int> ans(n);
    for (int x = 0; x < n; x++) {
        vector<char> vis(n, 0);
        vector<int> st;
        st.push_back(x);
        vis[x] = 1;
        int best = x;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (quiet[u] < quiet[best]) best = u;
            for (int v : rev[u]) {
                if (!vis[v]) { vis[v] = 1; st.push_back(v); }
            }
        }
        ans[x] = best;
    }
    return ans;
}

static void test02() {
    // ---- 小数据对拍 ----
    for (int tc = 0; tc < 1000; tc++) {
        int n = rnd(1, 7);
        vector<int> quiet(n);
        for (int i = 0; i < n; i++) quiet[i] = i;
        shuffle(quiet.begin(), quiet.end(), rng);   // 安静值互不相同
        vector<vector<int>> richer;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (rnd(0, 100) < 45) richer.push_back({i, j});
            }
        }
        vector<int> want = brute02(richer, quiet);
        vector<vector<int>> cp = richer;
        vector<int> q = quiet;
        vector<int> got = Code02_LoudAndRich::loudAndRich(cp, q);
        if (got != want) {
            cout << "Code02 FAIL tc=" << tc << " n=" << n << "\n  got :";
            for (int v : got) cout << ' ' << v;
            cout << "\n  want:";
            for (int v : want) cout << ' ' << v;
            cout << "\n";
            exit(1);
        }
    }
    cout << "Code02 小数据对拍 ok\n";

    // ---- 边界 n = 500 的纯链：0 比 1 有钱，1 比 2 有钱 ... ----
    {
        int n = 500;
        vector<vector<int>> richer;
        for (int i = 0; i + 1 < n; i++) richer.push_back({i, i + 1});
        vector<int> quiet(n);
        for (int i = 0; i < n; i++) quiet[i] = i;
        shuffle(quiet.begin(), quiet.end(), rng);
        vector<int> want = brute02(richer, quiet);
        vector<vector<int>> cp = richer;
        vector<int> q = quiet;
        vector<int> got = Code02_LoudAndRich::loudAndRich(cp, q);
        if (got != want) { cout << "Code02 FAIL chain500\n"; exit(1); }
        // 不变量：链首 0 的钱最多，所有人里只有它自己，答案必是 0
        if (got[0] != 0) { cout << "Code02 FAIL head\n"; exit(1); }
    }
    cout << "Code02 边界 n=500 ok\n";

    // ---- 边界 n = 500 的完全 DAG（0 最有钱）----
    {
        int n = 500;
        vector<vector<int>> richer;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) richer.push_back({i, j});
        vector<int> quiet(n);
        for (int i = 0; i < n; i++) quiet[i] = i;
        shuffle(quiet.begin(), quiet.end(), rng);
        vector<int> want = brute02(richer, quiet);
        vector<vector<int>> cp = richer;
        vector<int> q = quiet;
        vector<int> got = Code02_LoudAndRich::loudAndRich(cp, q);
        if (got != want) { cout << "Code02 FAIL dense\n"; exit(1); }
        // 独立不变量：这是完整前缀图，i 的候选集恰好是 0..i，
        // 所以 answer[i] 必须是前缀里最安静的那个人
        int mn = 0;
        for (int i = 0; i < n; i++) {
            if (quiet[i] < quiet[mn]) mn = i;
            if (got[i] != mn) { cout << "Code02 FAIL dense-prefix\n"; exit(1); }
        }
    }
    cout << "Code02 边界 完全图 ok\n";
    cout << "Code02 ok\n";
}

// ============================================================
// Code03 : 并行课程 III（LeetCode 2050）
// 独立暴力：答案 = 所有「先修链」的 time 之和的最大值。
//          递归枚举每一条链，沿路累加 time 取最大。
// ============================================================
static long long b03dfs(int u, const vector<vector<int>>& adj, const vector<int>& tm, long long s) {
    long long cur = s + tm[u - 1];
    long long best = cur;
    for (int v : adj[u]) best = max(best, b03dfs(v, adj, tm, cur));
    return best;
}

static void test03() {
    // ---- 小数据对拍 ----
    for (int tc = 0; tc < 2000; tc++) {
        int n = rnd(1, 7);
        vector<int> tm(n);
        for (int i = 0; i < n; i++) tm[i] = rnd(1, 12);
        vector<vector<int>> relations;
        vector<vector<int>> adj(n + 1);
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (rnd(0, 100) < 35) {
                    relations.push_back({i, j});
                    adj[i].push_back(j);
                }
            }
        }
        long long want = 0;
        for (int u = 1; u <= n; u++) want = max(want, b03dfs(u, adj, tm, 0));
        vector<vector<int>> cp = relations;
        vector<int> t = tm;
        int got = Code03_ParallelCoursesIII::minimumTime(n, cp, t);
        if (got != (int)want) {
            cout << "Code03 FAIL tc=" << tc << " n=" << n << " got=" << got
                 << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "Code03 小数据对拍 ok\n";

    // ---- 边界 1：n = 1，无先修 ----
    {
        vector<vector<int>> rel;
        vector<int> tm = {7};
        if (Code03_ParallelCoursesIII::minimumTime(1, rel, tm) != 7) {
            cout << "Code03 FAIL n=1\n"; exit(1);
        }
    }

    // ---- 边界 2：n = 50000 单链，每门课 10000 个月 -> 5e8（int 内）----
    {
        int n = 50000;
        vector<vector<int>> rel;
        rel.reserve(n - 1);
        for (int i = 1; i < n; i++) rel.push_back({i, i + 1});
        vector<int> tm(n, 10000);
        int got = Code03_ParallelCoursesIII::minimumTime(n, rel, tm);
        long long want = (long long)n * 10000;
        if (got != want) {
            cout << "Code03 FAIL chain50000 got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "Code03 边界 50000 长链 ok\n";

    // ---- 边界 3：n = 50000 三层扇形，验证「取 max 而不是求和」----
    //   1 -> 2..25000 -> 25001..50000 (完全按层连)
    {
        int n = 50000;
        vector<vector<int>> rel;
        for (int v = 2; v <= 25000; v++) rel.push_back({1, v});
        for (int u = 2; u <= 25000; u++)
            for (int v = 25001; v <= 50000; v += 25000) rel.push_back({u, v});
        // 实际只连一遍：u -> 25001 和 u -> 25002 类比，数据量控制在 5e4 内
        vector<int> tm(n, 1);
        tm[0] = 5;                    // 第 1 门课 5 个月
        int got = Code03_ParallelCoursesIII::minimumTime(n, rel, tm);
        // 最长链：1(5) -> 2(1) -> 25001(1) = 7
        if (got != 7) { cout << "Code03 FAIL fan got=" << got << "\n"; exit(1); }
    }
    cout << "Code03 边界 扇形取 max ok\n";
    cout << "Code03 ok\n";
}

// ============================================================
// Code04 : 参加会议的最多员工数（LeetCode 2127）
// 独立暴力：枚举所有子集 + 圆桌全排列，逐一检查
//          「每个被邀请的人，其喜欢的人必须坐在他的相邻位置」。
// ============================================================
static int brute04(const vector<int>& fav) {
    int n = (int)fav.size();
    int best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> people;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) people.push_back(i);
        int k = (int)people.size();
        if (k <= best) continue;
        vector<int> idx(k);
        iota(idx.begin(), idx.end(), 0);
        bool ok = false;
        do {
            // 位置表：pos[人] = 座位号
            static int pos[16];
            for (int i = 0; i < k; i++) pos[people[idx[i]]] = i;
            bool good = true;
            for (int i = 0; i < k && good; i++) {
                int who = people[idx[i]];
                int f = fav[who];
                if (f >= 16) { good = false; break; }
                int d = (pos[f] - i + k) % k;
                if (d != 1 && d != k - 1) good = false;   // 喜欢的人不在邻座
                if (!(mask >> f & 1)) good = false;       // 喜欢的人没被邀请
            }
            if (good) { ok = true; break; }
        } while (next_permutation(idx.begin(), idx.end()));
        if (ok) best = k;
    }
    return best;
}

static void test04() {
    // ---- 小数据对拍（n <= 6，子集 + 全排列可承受）----
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(2, 6);
        vector<int> fav(n);
        for (int i = 0; i < n; i++) {
            int v;
            do { v = rnd(0, n - 1); } while (v == i);
            fav[i] = v;
        }
        int want = brute04(fav);
        vector<int> cp = fav;
        int got = Code04_MaximumEmployeesToBeInvitedToAMeeting::maximumInvitations(cp);
        if (got != want) {
            cout << "Code04 FAIL tc=" << tc << " n=" << n << " got=" << got
                 << " want=" << want << "\n  fav:";
            for (int v : fav) cout << ' ' << v;
            cout << "\n";
            exit(1);
        }
    }
    cout << "Code04 小数据对拍 ok\n";

    // ---- 边界 1：一个 100000 人的大环 ----
    {
        int n = 100000;
        vector<int> fav(n);
        for (int i = 0; i < n; i++) fav[i] = (i + 1) % n;
        int got = Code04_MaximumEmployeesToBeInvitedToAMeeting::maximumInvitations(fav);
        if (got != n) { cout << "Code04 FAIL bigring got=" << got << "\n"; exit(1); }
    }
    cout << "Code04 边界 10 万人大环 ok\n";

    // ---- 边界 2：50000 个互不相干的二人环 ----
    {
        int n = 100000;
        vector<int> fav(n);
        for (int i = 0; i < n; i += 2) { fav[i] = i + 1; fav[i + 1] = i; }
        int got = Code04_MaximumEmployeesToBeInvitedToAMeeting::maximumInvitations(fav);
        if (got != n) { cout << "Code04 FAIL pairs got=" << got << "\n"; exit(1); }
    }
    cout << "Code04 边界 5 万个二人环 ok\n";

    // ---- 边界 3：二人环 + 99998 个点的长尾全部挂在一端 ----
    {
        int n = 100000;
        vector<int> fav(n);
        fav[0] = 1;
        fav[1] = 0;
        fav[2] = 1;                       // 尾巴第一节点指向 1
        for (int i = 3; i < n; i++) fav[i] = i - 1;   // 2 <- 3 <- 4 <- ...
        int got = Code04_MaximumEmployeesToBeInvitedToAMeeting::maximumInvitations(fav);
        if (got != n) { cout << "Code04 FAIL tail got=" << got << "\n"; exit(1); }
    }
    cout << "Code04 边界 二人环+长尾 ok\n";

    // ---- 边界 4：大环与小环同时存在，答案取两者较大 ----
    {
        // 0..4 组成 5 环；5-6,7-8 两组二人环；大环 5 > 小环总和 4
        vector<int> fav = {1, 2, 3, 4, 0, 6, 5, 8, 7};
        int got = Code04_MaximumEmployeesToBeInvitedToAMeeting::maximumInvitations(fav);
        if (got != 5) { cout << "Code04 FAIL mix got=" << got << " want=5\n"; exit(1); }
        // 反过来：12 环 vs 六组二人环(12) —— 相等时两者都可
        vector<int> f2(18);
        for (int i = 0; i < 12; i++) f2[i] = (i + 1) % 12;
        for (int i = 12; i < 18; i += 2) { f2[i] = i + 1; f2[i + 1] = i; }
        int got2 = Code04_MaximumEmployeesToBeInvitedToAMeeting::maximumInvitations(f2);
        if (got2 != 12) { cout << "Code04 FAIL mix2 got=" << got2 << "\n"; exit(1); }
    }
    cout << "Code04 边界 大环/小环混合 ok\n";
    cout << "Code04 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    cout << "all pass\n";
    return 0;
}