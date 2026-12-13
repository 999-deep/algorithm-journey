// ============================================================
// 第 058 集 tests.cpp  ·  洪水填充
// 用法：g++ -std=c++17 -O2 -Wall -Wl,--stack,67108864 tests.cpp -o tests.exe
//       .\tests.exe
//       ★ 在 PowerShell 里参数带逗号会被当成数组分隔符，必须加引号：
//         g++ -std=c++17 -O2 -Wall '-Wl,--stack,67108864' tests.cpp -o tests.exe
//       必须打印 all pass
// 说明：本集 4 个 cpp 全是 LeetCode 模式（没有 main），单独编译只能到 .o：
//       g++ -std=c++17 -O2 -Wall -c Code01_NumberOfIslands.cpp
//       ★ Windows/MinGW 默认栈只有 2MB，而洪水填充是递归实现：
//         - 岛屿数量 300*300 的蛇形单岛，dfs 深度约 4.5 万层
//         - 最大人工岛 500*500 的蛇形单岛，dfs 深度约 12.5 万层
//         不加 -Wl,--stack 会直接爆栈（进程异常退出，不是答案错）。
//         Java 的默认栈比 MinGW 大，所以原版在 LeetCode 上没事。
//         因此这里必须带上 -Wl,--stack,67108864（64MB）再跑边界用例。
// 内容：
//   Code01 岛屿数量        —— BFS 独立实现对拍 + 300*300 全陆地/棋盘/蛇形/全水
//   Code02 被围绕的区域    —— 迭代版 BFS 独立实现对拍（比整张棋盘）+ 200*200 边界
//   Code03 最大人工岛      —— 朴素枚举翻格子 + BFS 求最大面积对拍 + 500*500 边界
//   Code04 打砖块          —— 正向模拟（每次重算稳定集合）对拍 + 200*200/1000 次消除
// ============================================================
#define NO_MAIN
#include "Code01_NumberOfIslands.cpp"
#include "Code02_SurroundedRegions.cpp"
#include "Code03_MakingLargeIsland.cpp"
#include "Code04_BricksFallingWhenHit.cpp"

#include <random>
#include <deque>

static std::mt19937 rng(58);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

[[noreturn]] static void fail(const char* tag, const std::string& msg) {
    std::cout << tag << " FAIL " << msg << "\n";
    std::exit(1);
}

// ============================================================
// Code01 岛屿数量
// ============================================================
// 独立实现：BFS 洪水填充（迭代，不用递归）
static int bfsCount01(const std::vector<std::vector<char>>& b) {
    int n = (int)b.size(), m = (int)b[0].size();
    std::vector<std::vector<char>> g = b;
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    int cnt = 0;
    std::deque<std::pair<int, int>> q;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] != '1') continue;
            cnt++;
            g[i][j] = '0';
            q.clear();
            q.push_back({i, j});
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop_front();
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

static void test01() {
    using C = Code01_NumberOfIslands;
    // ---- 小数据随机对拍 ----
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(1, 9), m = rnd(1, 9);
        std::vector<std::vector<char>> g(n, std::vector<char>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1) ? '1' : '0';
        int want = bfsCount01(g);
        auto cp = g;
        int got = C::numIslands(cp);
        if (got != want) fail("Code01", "random n=" + std::to_string(n) + " m=" + std::to_string(m)
                                       + " got=" + std::to_string(got) + " want=" + std::to_string(want));
    }
    // ---- 单格两种情形 ----
    {
        auto g = std::vector<std::vector<char>>{{'1'}};
        if (C::numIslands(g) != 1) fail("Code01", "1x1 land");
        auto g2 = std::vector<std::vector<char>>{{'0'}};
        if (C::numIslands(g2) != 0) fail("Code01", "1x1 water");
    }
    // ---- 大边界 1：300*300 全陆地 -> 1（dfs 深度最深的一类）
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300, '1'));
        if (C::numIslands(g) != 1) fail("Code01", "300x300 all land");
    }
    // ---- 大边界 2：300*300 全水 -> 0
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300, '0'));
        if (C::numIslands(g) != 0) fail("Code01", "300x300 all water");
    }
    // ---- 大边界 3：300*300 棋盘 -> 45000 个单点岛
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300));
        for (int i = 0; i < 300; i++)
            for (int j = 0; j < 300; j++) g[i][j] = ((i + j) % 2 == 0) ? '1' : '0';
        int got = C::numIslands(g);
        if (got != 45000) fail("Code01", "chess 300x300 got=" + std::to_string(got) + " want=45000");
    }
    // ---- 大边界 4：300*300 蛇形单岛（偶数行全陆地，奇数行只留一格接口，左右交替）
    //      这是递归 dfs 深度最坏的形状，约 150*300 = 4.5 万层
    {
        std::vector<std::vector<char>> g(300, std::vector<char>(300, '0'));
        for (int i = 0; i < 300; i += 2)
            for (int j = 0; j < 300; j++) g[i][j] = '1';
        for (int i = 1; i < 300; i += 2) {
            int j = ((i / 2) % 2 == 0) ? 299 : 0;   // 交替在右端/左端接上下一行
            g[i][j] = '1';
        }
        int want = bfsCount01(g);
        auto cp = g;
        int got = C::numIslands(cp);
        if (want != 1) fail("Code01", "snake built wrong want=" + std::to_string(want));
        if (got != 1) fail("Code01", "snake got=" + std::to_string(got) + " want=1");
    }
    std::cout << "Code01 ok\n";
}

// ============================================================
// Code02 被围绕的区域
// ============================================================
// 独立实现：从四条边出发的迭代 BFS 泛洪，语义与题面一致
static void bfs02(std::vector<std::vector<char>>& b) {
    int n = (int)b.size(), m = (int)b[0].size();
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    std::deque<std::pair<int, int>> q;
    auto seed = [&](int i, int j) {
        if (i >= 0 && i < n && j >= 0 && j < m && b[i][j] == 'O') {
            b[i][j] = 'F';
            q.push_back({i, j});
        }
    };
    for (int j = 0; j < m; j++) { seed(0, j); seed(n - 1, j); }
    for (int i = 0; i < n; i++) { seed(i, 0); seed(i, m - 1); }
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop_front();
        for (int d = 0; d < 4; d++) seed(x + dx[d], y + dy[d]);
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (b[i][j] == 'O') b[i][j] = 'X';
            else if (b[i][j] == 'F') b[i][j] = 'O';
        }
}

static void test02() {
    using C = Code02_SurroundedRegions;
    // ---- 小数据随机对拍（比整张棋盘） ----
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(1, 9), m = rnd(1, 9);
        std::vector<std::vector<char>> g(n, std::vector<char>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1) ? 'O' : 'X';
        auto want = g;
        bfs02(want);
        auto cp = g;
        C::solve(cp);
        if (cp != want) fail("Code02", "random n=" + std::to_string(n) + " m=" + std::to_string(m));
    }
    // ---- 1x1 ----
    {
        auto g = std::vector<std::vector<char>>{{'O'}};
        C::solve(g);
        if (g[0][0] != 'O') fail("Code02", "1x1 O must stay (touches border)");
    }
    // ---- 大边界 1：200*200 全 O 全部贴边界 -> 一个都不变 ----
    {
        std::vector<std::vector<char>> g(200, std::vector<char>(200, 'O'));
        C::solve(g);
        for (int i = 0; i < 200; i++)
            for (int j = 0; j < 200; j++)
                if (g[i][j] != 'O') fail("Code02", "200x200 all O changed");
    }
    // ---- 大边界 2：200*200 一圈 X，内部 198*198 全 O -> 内部全部变 X ----
    {
        std::vector<std::vector<char>> g(200, std::vector<char>(200, 'O'));
        for (int j = 0; j < 200; j++) { g[0][j] = 'X'; g[199][j] = 'X'; }
        for (int i = 0; i < 200; i++) { g[i][0] = 'X'; g[i][199] = 'X'; }
        C::solve(g);
        for (int i = 1; i < 199; i++)
            for (int j = 1; j < 199; j++)
                if (g[i][j] != 'X') fail("Code02", "200x200 inner O not filled");
        for (int j = 0; j < 200; j++)
            if (g[0][j] != 'X' || g[199][j] != 'X') fail("Code02", "200x200 border broken");
    }
    // ---- 大边界 3：200*200 随机 + 整盘 BFS 对拍（dfs 深度也会拉到几万层） ----
    for (int tc = 0; tc < 5; tc++) {
        std::vector<std::vector<char>> g(200, std::vector<char>(200));
        for (int i = 0; i < 200; i++)
            for (int j = 0; j < 200; j++) g[i][j] = rnd(0, 9) ? 'O' : 'X';
        // 保证棋盘上有一大片连通 O，压 dfs 的深度
        for (int i = 0; i < 200; i++)
            for (int j = 0; j < 200; j++)
                if (rnd(0, 3)) g[i][j] = 'O';
        auto want = g;
        bfs02(want);
        auto cp = g;
        C::solve(cp);
        if (cp != want) fail("Code02", "200x200 random tc=" + std::to_string(tc));
    }
    std::cout << "Code02 ok\n";
}

// ============================================================
// Code03 最大人工岛
// ============================================================
// 独立实现：朴素枚举每个 0 翻成 1，再用 BFS 求最大连通块面积
static int maxAreaBfs03(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    std::vector<std::vector<char>> vis(n, std::vector<char>(m, 0));
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    int best = 0;
    std::deque<std::pair<int, int>> q;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] != 1 || vis[i][j]) continue;
            int area = 0;
            vis[i][j] = 1;
            q.clear();
            q.push_back({i, j});
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop_front();
                area++;
                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                    if (g[nx][ny] != 1 || vis[nx][ny]) continue;
                    vis[nx][ny] = 1;
                    q.push_back({nx, ny});
                }
            }
            best = std::max(best, area);
        }
    }
    return best;
}

static int brute03(std::vector<std::vector<int>> g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int best = maxAreaBfs03(g);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] != 0) continue;
            g[i][j] = 1;
            best = std::max(best, maxAreaBfs03(g));
            g[i][j] = 0;
        }
    }
    return best;
}

static void test03() {
    using C = Code03_MakingLargeIsland;
    // ---- 小数据随机对拍 ----
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 8), m = rnd(1, 8);
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1);
        int want = brute03(g);
        auto cp = g;
        int got = C::largestIsland(cp);
        if (got != want) fail("Code03", "random n=" + std::to_string(n) + " m=" + std::to_string(m)
                                       + " got=" + std::to_string(got) + " want=" + std::to_string(want));
    }
    // ---- 1x1：0 -> 1，1 -> 1 ----
    {
        auto g = std::vector<std::vector<int>>{{0}};
        if (C::largestIsland(g) != 1) fail("Code03", "1x1 zero");
        auto g2 = std::vector<std::vector<int>>{{1}};
        if (C::largestIsland(g2) != 1) fail("Code03", "1x1 one");
    }
    // ---- 大边界 1：500*500 全 1 -> 250000（没有 0 可翻） ----
    {
        std::vector<std::vector<int>> g(500, std::vector<int>(500, 1));
        int got = C::largestIsland(g);
        if (got != 250000) fail("Code03", "500x500 all 1 got=" + std::to_string(got));
    }
    // ---- 大边界 2：500*500 全 0 -> 翻一格 = 1 ----
    {
        std::vector<std::vector<int>> g(500, std::vector<int>(500, 0));
        int got = C::largestIsland(g);
        if (got != 1) fail("Code03", "500x500 all 0 got=" + std::to_string(got));
    }
    // ---- 大边界 3：500*500 棋盘 -> 翻 0 带出 4 个孤岛 = 5 ----
    {
        std::vector<std::vector<int>> g(500, std::vector<int>(500));
        for (int i = 0; i < 500; i++)
            for (int j = 0; j < 500; j++) g[i][j] = ((i + j) % 2 == 0) ? 1 : 0;
        int got = C::largestIsland(g);
        if (got != 5) fail("Code03", "chess 500x500 got=" + std::to_string(got));
    }
    // ---- 大边界 4：500*500 竖着两半，中间一整列 0 -> 翻一格连通两半
    //      左半 249 列 = 124500，右半 250 列 = 125000，加翻出来的这 1 格 = 249501 ----
    {
        std::vector<std::vector<int>> g(500, std::vector<int>(500, 1));
        for (int i = 0; i < 500; i++) g[i][249] = 0;
        int got = C::largestIsland(g);
        if (got != 249501) fail("Code03", "two halves got=" + std::to_string(got) + " want=249501");
    }
    // ---- 大边界 5：500*500 偶数行整行陆地、奇数行全 0 -> 翻一格接上两行 = 1001 ----
    {
        std::vector<std::vector<int>> g(500, std::vector<int>(500, 0));
        for (int i = 0; i < 500; i += 2)
            for (int j = 0; j < 500; j++) g[i][j] = 1;
        int got = C::largestIsland(g);
        if (got != 1001) fail("Code03", "rows got=" + std::to_string(got));
    }
    // ---- 大边界 6：100*100 随机 + 朴素对拍（dfs 深度也够） ----
    for (int tc = 0; tc < 3; tc++) {
        std::vector<std::vector<int>> g(100, std::vector<int>(100));
        for (int i = 0; i < 100; i++)
            for (int j = 0; j < 100; j++) g[i][j] = rnd(0, 2) ? 1 : 0;
        int want = brute03(g);
        auto cp = g;
        int got = C::largestIsland(cp);
        if (got != want) fail("Code03", "100x100 tc=" + std::to_string(tc)
                                        + " got=" + std::to_string(got) + " want=" + std::to_string(want));
    }
    std::cout << "Code03 ok\n";
}

// ============================================================
// Code04 打砖块
// ============================================================
// 独立实现：正向模拟。每敲一次就重算一遍「稳定」集合，
// 不稳定（连不到顶部）的 1 全部掉光、从网格里抹掉，掉落的个数就是本次答案。
//
// ★ 随机数据的合法性：题面只定义「敲掉之后掉落」，一开始就悬空（连不到顶部
//   也不挨着稳定砖）的砖，题面并没有定义它们算不算「掉落」，原作者的算法也
//   默认输入里没有这种浮空砖。所以随机造完格子后先把初始就不稳定的 1 抹成 0，
//   保证测试落在题目真正定义的输入域里。
static void makeStable04(std::vector<std::vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    std::vector<std::vector<char>> stable(n, std::vector<char>(m, 0));
    std::deque<std::pair<int, int>> q;
    for (int j = 0; j < m; j++) {
        if (g[0][j] == 1) { stable[0][j] = 1; q.push_back({0, j}); }
    }
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop_front();
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (g[nx][ny] != 1 || stable[nx][ny]) continue;
            stable[nx][ny] = 1;
            q.push_back({nx, ny});
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (g[i][j] == 1 && !stable[i][j]) g[i][j] = 0;
}

static std::vector<int> brute04(std::vector<std::vector<int>> g, const std::vector<std::vector<int>>& h) {
    int n = (int)g.size(), m = (int)g[0].size();
    std::vector<int> ans(h.size(), 0);
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    std::deque<std::pair<int, int>> q;
    for (size_t t = 0; t < h.size(); t++) {
        int r = h[t][0], c = h[t][1];
        if (g[r][c] != 1) {          // 敲的是空格，什么都不掉
            ans[t] = 0;
            continue;
        }
        g[r][c] = 0;
        // 从第一行泛洪，标出所有稳定砖
        std::vector<std::vector<char>> stable(n, std::vector<char>(m, 0));
        q.clear();
        for (int j = 0; j < m; j++) {
            if (g[0][j] == 1) { stable[0][j] = 1; q.push_back({0, j}); }
        }
        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop_front();
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                if (g[nx][ny] != 1 || stable[nx][ny]) continue;
                stable[nx][ny] = 1;
                q.push_back({nx, ny});
            }
        }
        int drop = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (g[i][j] == 1 && !stable[i][j]) { g[i][j] = 0; drop++; }
        ans[t] = drop;
    }
    return ans;
}

static std::string vecStr(const std::vector<int>& v) {
    std::string s = "[";
    for (size_t i = 0; i < v.size(); i++) { if (i) s += ","; s += std::to_string(v[i]); }
    return s + "]";
}

static void test04() {
    using C = Code04_BricksFallingWhenHit;
    // ---- 小数据随机对拍 ----
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 7), m = rnd(1, 7);
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 1);
        // 保证顶上长得出砖来，再把浮空的砖抹掉
        for (int j = 0; j < m; j++) if (rnd(0, 1)) g[0][j] = 1;
        makeStable04(g);
        int k = rnd(1, 8);
        std::vector<std::vector<int>> h(k, std::vector<int>(2));
        for (int t = 0; t < k; t++) { h[t][0] = rnd(0, n - 1); h[t][1] = rnd(0, m - 1); }
        auto want = brute04(g, h);
        auto cp = g;
        auto got = C::hitBricks(cp, h);
        if (got != want)
            fail("Code04", "random n=" + std::to_string(n) + " m=" + std::to_string(m)
                           + " got=" + vecStr(got) + " want=" + vecStr(want));
    }
    // ---- 全 0 网格：每次敲都是空格，答案全 0 ----
    {
        int n = 5, m = 6;
        std::vector<std::vector<int>> g(n, std::vector<int>(m, 0));
        std::vector<std::vector<int>> h{{0, 0}, {2, 3}, {4, 5}};
        auto got = C::hitBricks(g, h);
        if (got != std::vector<int>(3, 0)) fail("Code04", "all zero " + vecStr(got));
    }
    // ---- 只有一行：原版直接返回全 0（所有砖都直接连着顶部） ----
    {
        std::vector<std::vector<int>> g(1, std::vector<int>(6, 1));
        std::vector<std::vector<int>> h{{0, 0}, {0, 1}, {0, 5}};
        auto got = C::hitBricks(g, h);
        if (got != std::vector<int>(3, 0)) fail("Code04", "single row " + vecStr(got));
    }
    // ---- 经典样例：1 块吊在下面，敲掉上面的桥就掉 ----
    {
        std::vector<std::vector<int>> g{{1, 0, 1}, {1, 1, 1}};
        std::vector<std::vector<int>> h{{0, 0}, {0, 2}};
        auto want = brute04(g, h);
        auto got = C::hitBricks(g, h);
        if (got != want) fail("Code04", "sample got=" + vecStr(got) + " want=" + vecStr(want));
        if (want != std::vector<int>({0, 3})) fail("Code04", "sample expected {0,3} got=" + vecStr(want));
    }
    // ---- 大边界 1：200*200 全 1，1000 次敲击（沿底行左右横扫） ----
    {
        int n = 200, m = 200;
        std::vector<std::vector<int>> g(n, std::vector<int>(m, 1));
        std::vector<std::vector<int>> h(1000, std::vector<int>(2));
        for (int t = 0; t < 1000; t++) { h[t][0] = 199; h[t][1] = t % m; }
        auto want = brute04(g, h);
        auto cp = g;
        auto got = C::hitBricks(cp, h);
        if (got != want) fail("Code04", "200x200 sweep mismatch");
        // 底行的砖都被上面撑着，前 200 次敲击一块都不掉
        for (int t = 0; t < 200; t++)
            if (got[t] != 0) fail("Code04", "200x200 sweep t=" + std::to_string(t) + " got=" + std::to_string(got[t]));
    }
    // ---- 大边界 2：200*200 随机 + 1000 次随机敲击，正向模拟对拍 ----
    for (int tc = 0; tc < 3; tc++) {
        int n = 200, m = 200;
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 3) ? 1 : 0;
        makeStable04(g);
        std::vector<std::vector<int>> h(1000, std::vector<int>(2));
        for (int t = 0; t < 1000; t++) { h[t][0] = rnd(0, n - 1); h[t][1] = rnd(0, m - 1); }
        auto want = brute04(g, h);
        auto cp = g;
        auto got = C::hitBricks(cp, h);
        if (got != want) fail("Code04", "200x200 random tc=" + std::to_string(tc));
    }
    // ---- 大边界 3：200*200 只有第一行是砖，下面全空 -> 敲第一行不掉任何东西 ----
    {
        int n = 200, m = 200;
        std::vector<std::vector<int>> g(n, std::vector<int>(m, 0));
        for (int j = 0; j < m; j++) g[0][j] = 1;
        std::vector<std::vector<int>> h(1000, std::vector<int>(2));
        for (int t = 0; t < 1000; t++) { h[t][0] = 0; h[t][1] = t % m; }
        auto got = C::hitBricks(g, h);
        for (int t = 0; t < 1000; t++)
            if (got[t] != 0) fail("Code04", "top row only t=" + std::to_string(t));
    }
    std::cout << "Code04 ok\n";
}

int main() {
    std::cout << "seed = " << 58 << "\n";
    test01();
    test02();
    test03();
    test04();
    std::cout << "all pass\n";
    return 0;
}