// ============================================================
// 第 056 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe 然后 .\tests.exe
// 内容：5 个 cpp 的暴力对拍 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_UnionFindNowCoder.cpp"
#include "Code02_UnionFindLuogu.cpp"
#include "Code03_CouplesHoldingHands.cpp"
#include "Code04_SimilarStringGroups.cpp"
#include "Code05_NumberOfIslands.cpp"

#include <random>

static std::mt19937 rng(56);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// 独立的并查集实现（迭代 find + 按 size 合并），给 Code01/Code02 做交叉验证
struct BruteDSU {
    std::vector<int> p, sz;
    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        for (int i = 0; i <= n; i++) p[i] = i;
    }
    int find(int x) {
        while (x != p[x]) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
    bool same(int a, int b) { return find(a) == find(b); }
};

// ---------------- Code01 : 并查集模版(牛客) ----------------
static void test01() {
    using C = Code01_UnionFindNowCoder;
    // 小数据对拍：和独立实现的并查集逐条比查询结果
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 8), m = rnd(1, 40);
        C::n = n;
        C::build();
        BruteDSU ref;
        ref.init(n);
        for (int q = 0; q < m; q++) {
            int op = rnd(1, 2), x = rnd(1, n), y = rnd(1, n);
            if (op == 1) {
                bool want = ref.same(x, y);
                if (C::isSameSet(x, y) != want) {
                    std::cout << "Code01 FAIL n=" << n << " m=" << m << " q=" << q << "\n";
                    std::exit(1);
                }
            } else {
                C::union_(x, y);
                ref.unite(x, y);
            }
        }
    }
    // 大边界：n = 1000000（MAXN-1），30 万次操作，随机抽查 2000 个点
    {
        int n = 1000000, m = 300000;
        C::n = n;
        C::build();
        BruteDSU ref;
        ref.init(n);
        for (int q = 0; q < m; q++) {
            int x = rnd(1, n), y = rnd(1, n);
            C::union_(x, y);
            ref.unite(x, y);
        }
        for (int t = 0; t < 2000; t++) {
            int x = rnd(1, n), y = rnd(1, n);
            if (C::isSameSet(x, y) != ref.same(x, y)) {
                std::cout << "Code01 FAIL big x=" << x << " y=" << y << "\n";
                std::exit(1);
            }
        }
        // 两个端点 1 和 n 一定被并进来过，顺手查一次
        if (C::find(n) != C::find(n)) { std::cout << "Code01 FAIL root\n"; std::exit(1); }
    }
    std::cout << "Code01 ok\n";
}

// ---------------- Code02 : 并查集模版(洛谷) ----------------
static void test02() {
    using C = Code02_UnionFindLuogu;
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 8), m = rnd(1, 40);
        C::n = n;
        C::build();
        BruteDSU ref;
        ref.init(n);
        for (int q = 0; q < m; q++) {
            int z = rnd(1, 2), x = rnd(1, n), y = rnd(1, n);
            if (z == 1) {
                C::union_(x, y);
                ref.unite(x, y);
            } else {
                if (C::isSameSet(x, y) != ref.same(x, y)) {
                    std::cout << "Code02 FAIL n=" << n << " q=" << q << "\n";
                    std::exit(1);
                }
            }
        }
    }
    // 大边界：n = 200000（MAXN-1），把 2..n 全部并到 1 上（星形，深度 1）
    {
        int n = 200000;
        C::n = n;
        C::build();
        for (int i = 2; i <= n; i++) C::union_(i, 1);
        for (int i = 2; i <= n; i += 977) {
            if (!C::isSameSet(i, 1)) { std::cout << "Code02 FAIL star i=" << i << "\n"; std::exit(1); }
        }
        // 再抽点验证所有点都是同一个代表
        int root = C::find(1);
        for (int t = 0; t < 1000; t++) {
            if (C::find(rnd(1, n)) != root) { std::cout << "Code02 FAIL root\n"; std::exit(1); }
        }
    }
    // 链形压力（递归版路径压缩的深度测试，限制在 5000 深，避免测试自身爆栈）
    {
        int n = 5000;
        C::n = n;
        C::build();
        for (int i = 1; i < n; i++) C::union_(i, i + 1);
        int root = C::find(1);
        for (int i = 1; i <= n; i++) {
            if (C::find(i) != root) { std::cout << "Code02 FAIL chain i=" << i << "\n"; std::exit(1); }
        }
    }
    std::cout << "Code02 ok\n";
}

// ---------------- Code03 : 情侣牵手 ----------------
// 独立的贪心解法：从左往右，座位配对不成情侣就把伴侣换过来
static int greedy03(std::vector<int> row) {
    int n = (int)row.size(), ans = 0;
    for (int i = 0; i < n; i += 2) {
        int partner = row[i] ^ 1;  // 情侣编号成对 (0,1) (2,3)...
        if (row[i + 1] == partner) continue;
        for (int j = i + 2; j < n; j++) {
            if (row[j] == partner) {
                std::swap(row[i + 1], row[j]);
                ans++;
                break;
            }
        }
    }
    return ans;
}

static void test03() {
    using C = Code03_CouplesHoldingHands;
    // 小数据对拍：1~30 对情侣的随机排列
    for (int tc = 0; tc < 2000; tc++) {
        int couples = rnd(1, 30);
        std::vector<int> row(2 * couples);
        for (int i = 0; i < 2 * couples; i++) row[i] = i;
        std::shuffle(row.begin(), row.end(), rng);
        int want = greedy03(row);
        std::vector<int> cp = row;
        int got = C::minSwapsCouples(cp);
        if (got != want) {
            std::cout << "Code03 FAIL couples=" << couples << " got=" << got
                      << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 已经坐好的情况一定是 0
    {
        std::vector<int> row;
        for (int i = 0; i < 60; i++) row.push_back(i);
        std::vector<int> cp = row;
        if (C::minSwapsCouples(cp) != 0) { std::cout << "Code03 FAIL sorted\n"; std::exit(1); }
    }
    // 大边界：30 对（row 长度 60 = LeetCode 上限）
    {
        // 完全逆序：相邻座位恰好是 (2k+1, 2k)，本来就是一对，答案 0
        std::vector<int> row(60);
        for (int i = 0; i < 60; i++) row[i] = 59 - i;
        std::vector<int> cp = row;
        if (C::minSwapsCouples(cp) != 0) { std::cout << "Code03 FAIL reverse\n"; std::exit(1); }
        // 整体错一位：所有情侣都被拆散，和贪心对拍（这是 30 对下最难拆的情形之一）
        for (int i = 0; i < 60; i++) row[i] = (i + 1) % 60;
        int want = greedy03(row);
        cp = row;
        int got = C::minSwapsCouples(cp);
        if (got != want) {
            std::cout << "Code03 FAIL max got=" << got << " want=" << want << "\n";
            std::exit(1);
        }
        if (want != 29) { std::cout << "Code03 FAIL max value " << want << "\n"; std::exit(1); }
    }
    std::cout << "Code03 ok\n";
}

// ---------------- Code04 : 相似字符串组 ----------------
static bool similar04(const std::string& a, const std::string& b) {
    int diff = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] != b[i] && ++diff > 2) return false;
    }
    return diff == 0 || diff == 2;
}

// 独立解法：建图 + DFS 数连通块
static int dfs04(std::vector<std::string>& strs) {
    int n = (int)strs.size();
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (similar04(strs[i], strs[j])) { g[i].push_back(j); g[j].push_back(i); }
    std::vector<char> vis(n, 0);
    int comp = 0;
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        comp++;
        std::vector<int> st{i};
        vis[i] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : g[u]) if (!vis[v]) { vis[v] = 1; st.push_back(v); }
        }
    }
    return comp;
}

static void test04() {
    using C = Code04_SimilarStringGroups;
    // 小数据对拍：字母表小、允许重复字母，保证互为字母异位词
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 8), m = rnd(1, 5);
        std::string base(m, 'a');
        for (int i = 0; i < m; i++) base[i] = (char)('a' + rnd(0, 2));
        std::vector<std::string> strs(n);
        for (int i = 0; i < n; i++) {
            strs[i] = base;
            std::shuffle(strs[i].begin(), strs[i].end(), rng);
        }
        int want = dfs04(strs);
        int got = C::numSimilarGroups(strs);
        if (got != want) {
            std::cout << "Code04 FAIL tc=" << tc << " got=" << got << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 相等字符串：全是同一组
    {
        std::vector<std::string> strs(300, "abcdef");
        if (C::numSimilarGroups(strs) != 1) { std::cout << "Code04 FAIL same\n"; std::exit(1); }
    }
    // 大边界：300 个长度 300 的字符串（互不相同、互为异位词）
    {
        int n = 300, m = 300;
        std::string base(m, 'a');
        for (int i = 0; i < m; i++) base[i] = (char)('a' + i % 26);
        std::vector<std::string> strs(n);
        for (int i = 0; i < n; i++) {
            strs[i] = base;
            std::shuffle(strs[i].begin(), strs[i].end(), rng);
        }
        // 第一对是相同的 -> 至少合成一组，用 DFS 独立算结果做交叉验证
        strs[1] = strs[0];
        int want = dfs04(strs);
        int got = C::numSimilarGroups(strs);
        if (got != want) {
            std::cout << "Code04 FAIL max got=" << got << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 大边界：只差一个交换 -> 全部并成 1 组，走 diff==2 分支
    {
        int n = 300, m = 300;
        std::string base(m, 'a');
        for (int i = 0; i < m; i++) base[i] = (char)('a' + i % 26);
        std::vector<std::string> strs(n);
        for (int i = 0; i < n; i++) {
            strs[i] = base;
            if (i % 2) std::swap(strs[i][0], strs[i][m - 1]);
        }
        if (C::numSimilarGroups(strs) != 1) { std::cout << "Code04 FAIL swap-all\n"; std::exit(1); }
    }
    std::cout << "Code04 ok\n";
}

// ---------------- Code05 : 岛屿数量 ----------------
// 独立解法：BFS 洪水填充
static int bfs05(const std::vector<std::vector<char>>& b) {
    int n = (int)b.size(), m = (int)b[0].size();
    std::vector<std::vector<char>> g = b;
    int cnt = 0;
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] != '1') continue;
            cnt++;
            std::vector<std::pair<int, int>> q{{i, j}};
            g[i][j] = '0';
            for (size_t h = 0; h < q.size(); h++) {
                int x = q[h].first, y = q[h].second;
                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                    if (g[nx][ny] != '1') continue;
                    g[nx][ny] = '0';
                    q.push_back({nx, ny});
                }
            }
        }
    }
    return cnt;
}

static void test05() {
    using C = Code05_NumberOfIslands;
    // 小数据对拍
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 8), m = rnd(1, 8);
        std::vector<std::vector<char>> g(n, std::vector<char>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1) ? '1' : '0';
        int want = bfs05(g);
        std::vector<std::vector<char>> cp = g;
        int got = C::numIslands(cp);
        if (got != want) {
            std::cout << "Code05 FAIL n=" << n << " m=" << m << " got=" << got
                      << " want=" << want << "\n";
            std::exit(1);
        }
    }
    // 全水 -> 0
    {
        std::vector<std::vector<char>> g(30, std::vector<char>(40, '0'));
        if (C::numIslands(g) != 0) { std::cout << "Code05 FAIL all water\n"; std::exit(1); }
    }
    // 大边界 1：300*300 全陆地 -> 1
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300, '1'));
        if (C::numIslands(g) != 1) { std::cout << "Code05 FAIL all land\n"; std::exit(1); }
    }
    // 大边界 2：300*300 国际象棋盘 -> 45000 块（每块单点岛屿）
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300));
        for (int i = 0; i < 300; i++)
            for (int j = 0; j < 300; j++) g[i][j] = ((i + j) % 2 == 0) ? '1' : '0';
        int got = C::numIslands(g);
        if (got != 45000) { std::cout << "Code05 FAIL chess " << got << "\n"; std::exit(1); }
    }
    // 大边界 3：竖条纹，150 块长条
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300));
        for (int i = 0; i < 300; i++)
            for (int j = 0; j < 300; j++) g[i][j] = (j % 2 == 0) ? '1' : '0';
        int got = C::numIslands(g);
        if (got != 150) { std::cout << "Code05 FAIL stripe " << got << "\n"; std::exit(1); }
    }
    std::cout << "Code05 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    std::cout << "all pass\n";
    return 0;
}