// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  对拍 / 边界测试
//   Code01 地图分析              多源 BFS      vs 逐格暴力曼哈顿
//   Code02 贴纸拼词              BFS 状态图    vs 记忆化 DP（独立 next 实现）
//   Code03 移除障碍物            0-1 BFS       vs 堆 Dijkstra
//   Code04 最小代价有效路径      0-1 BFS       vs 堆 Dijkstra
//   Code05 接雨水 II             小根堆剥边界  vs 极小极大不动点松弛
//   Code06 单词接龙 II           分层 BFS+DFS  vs 距离 BFS+枚举最短路
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_AsFarFromLandAsPossible.cpp"
#include "Code02_StickersToSpellWord.cpp"
#include "Code03_MinimumObstacleRemovalToReachCorner.cpp"
#include "Code04_MinimumCostToMakeAtLeastOneValidPath.cpp"
#include "Code05_TrappingRainWaterII.cpp"
#include "Code06_WordLadderII.cpp"

static int failed = 0;

static void check(bool cond, const string& msg) {
    if (!cond) {
        cout << "FAIL: " << msg << "\n";
        failed++;
    }
}

static mt19937 rng(20261211u);

static int randInt(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

// ------------------------------------------------------------
// 题目 1：暴力求每个海洋格子到最近陆地的曼哈顿距离
// ------------------------------------------------------------
static int brute01(const vector<vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int land = 0, sea = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            (g[i][j] == 1 ? land : sea)++;
    if (land == 0 || sea == 0) return -1;
    int best = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == 1) continue;
            int d = INT_MAX;
            for (int a = 0; a < n; a++)
                for (int b = 0; b < m; b++)
                    if (g[a][b] == 1) d = min(d, abs(i - a) + abs(j - b));
            best = max(best, d);
        }
    }
    return best;
}

static void test01() {
    cout << "[Code01] 地图分析\n";
    for (int t = 0; t < 400; t++) {
        int n = randInt(1, 6), m = randInt(1, 6);
        vector<vector<int>> g(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                g[i][j] = (randInt(0, 2) == 0);   // 约 1/3 陆地
        int got = Code01_AsFarFromLandAsPossible::maxDistance(g);
        int exp = brute01(g);
        check(got == exp, "Code01 random n=" + to_string(n) + " m=" + to_string(m) +
                          " got=" + to_string(got) + " exp=" + to_string(exp));
    }
    // 边界：100 x 100，唯一陆地 (0,0)，最远海洋 (99,99)，距离 198
    {
        vector<vector<int>> g(100, vector<int>(100, 0));
        g[0][0] = 1;
        check(Code01_AsFarFromLandAsPossible::maxDistance(g) == 198, "Code01 100x100 单陆地");
    }
    // 边界：全陆地 / 全海洋 -> -1
    {
        vector<vector<int>> allLand(100, vector<int>(100, 1));
        vector<vector<int>> allSea(100, vector<int>(100, 0));
        check(Code01_AsFarFromLandAsPossible::maxDistance(allLand) == -1, "Code01 全陆地");
        check(Code01_AsFarFromLandAsPossible::maxDistance(allSea) == -1, "Code01 全海洋");
    }
    // 边界：100 x 100 棋盘，最大距离 1
    {
        vector<vector<int>> g(100, vector<int>(100));
        for (int i = 0; i < 100; i++)
            for (int j = 0; j < 100; j++)
                g[i][j] = (i + j) & 1;
        check(Code01_AsFarFromLandAsPossible::maxDistance(g) == 1, "Code01 棋盘");
    }
}

// ------------------------------------------------------------
// 题目 2：记忆化 DP 暴力（next 用「数个数相减」独立实现）
// ------------------------------------------------------------
static string subMinus(const string& t, const string& s) {
    int cnt[26] = { 0 };
    for (char c : t) cnt[c - 'a']++;
    for (char c : s) if (cnt[c - 'a'] > 0) cnt[c - 'a']--;
    string r;
    for (int i = 0; i < 26; i++) r.append(cnt[i], (char)('a' + i));
    return r;
}

static int brute02(vector<string> st, const string& target) {
    for (string& s : st) std::sort(s.begin(), s.end());
    unordered_map<string, int> memo;
    const int INF = 1000000;
    function<int(const string&)> f = [&](const string& t) -> int {
        if (t.empty()) return 0;
        auto it = memo.find(t);
        if (it != memo.end()) return it->second;
        memo[t] = INF;
        int best = INF;
        for (const string& s : st) {
            string nx = subMinus(t, s);
            if (nx.size() == t.size()) continue;   // 这张贴纸没推进，跳过
            int sub = f(nx);
            if (sub + 1 < best) best = sub + 1;
        }
        memo[t] = best;
        return best;
    };
    int r = f(target);
    return r >= INF ? -1 : r;
}

static void test02() {
    cout << "[Code02] 贴纸拼词\n";
    // 官方样例
    {
        vector<string> st = { "with", "example", "science" };
        check(Code02_StickersToSpellWord::minStickers(st, "thehat") == 3, "Code02 样例 thehat");
        vector<string> st2 = { "notice", "possible" };
        check(Code02_StickersToSpellWord::minStickers(st2, "basicbasic") == -1, "Code02 样例 basicbasic");
    }
    for (int t = 0; t < 400; t++) {
        int k = randInt(1, 4);
        vector<string> st(k);
        for (int i = 0; i < k; i++) {
            int len = randInt(1, 3);
            string s;
            for (int j = 0; j < len; j++) s.push_back((char)('a' + randInt(0, 2)));
            st[i] = s;
        }
        int len = randInt(1, 6);
        string target;
        for (int j = 0; j < len; j++) target.push_back((char)('a' + randInt(0, 2)));
        int got = Code02_StickersToSpellWord::minStickers(st, target);
        int exp = brute02(st, target);
        check(got == exp, "Code02 random target=" + target + " got=" + to_string(got) +
                          " exp=" + to_string(exp));
    }
    // 边界：15 个字符全不同、每张贴纸只有 1 个字母 -> 15 张
    {
        vector<string> st;
        for (int i = 0; i < 15; i++) st.push_back(string(1, (char)('a' + i)));
        check(Code02_StickersToSpellWord::minStickers(st, "abcdefghijklmno") == 15, "Code02 15 张");
    }
    // 边界：一张贴纸刚好覆盖整个 target
    {
        vector<string> st = { "abcabc" };
        check(Code02_StickersToSpellWord::minStickers(st, "aabbcc") == 1, "Code02 一张覆盖");
    }
}

// ------------------------------------------------------------
// 题目 3：堆 Dijkstra 暴力
// ------------------------------------------------------------
static int brute03(const vector<vector<int>>& g) {
    int m = (int)g.size(), n = (int)g[0].size();
    int mv[5] = { -1, 0, 1, 0, -1 };
    vector<vector<int>> d(m, vector<int>(n, INT_MAX));
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
            greater<tuple<int, int, int>>> pq;
    d[0][0] = 0;
    pq.push({ 0, 0, 0 });
    while (!pq.empty()) {
        tuple<int, int, int> t = pq.top();
        pq.pop();
        int dd = get<0>(t), x = get<1>(t), y = get<2>(t);
        if (dd != d[x][y]) continue;
        for (int i = 0; i < 4; i++) {
            int nx = x + mv[i], ny = y + mv[i + 1];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            int nd = dd + g[nx][ny];
            if (nd < d[nx][ny]) {
                d[nx][ny] = nd;
                pq.push({ nd, nx, ny });
            }
        }
    }
    return d[m - 1][n - 1];
}

static void test03() {
    cout << "[Code03] 移除障碍物\n";
    // 官方样例
    {
        vector<vector<int>> g = { { 0, 1, 1 }, { 1, 1, 0 }, { 1, 1, 0 } };
        check(Code03_MinimumObstacleRemovalToReachCorner::minimumObstacles(g) == 2, "Code03 样例1");
    }
    {
        vector<vector<int>> g = { { 0, 1, 0, 0, 0 }, { 0, 1, 0, 1, 0 }, { 0, 0, 0, 1, 0 } };
        check(Code03_MinimumObstacleRemovalToReachCorner::minimumObstacles(g) == 0, "Code03 样例2");
    }
    for (int t = 0; t < 400; t++) {
        int m = randInt(1, 5), n = randInt(1, 6);
        vector<vector<int>> g(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                g[i][j] = randInt(0, 1);
        g[0][0] = 0;
        int got = Code03_MinimumObstacleRemovalToReachCorner::minimumObstacles(g);
        int exp = brute03(g);
        check(got == exp, "Code03 random " + to_string(m) + "x" + to_string(n) +
                          " got=" + to_string(got) + " exp=" + to_string(exp));
    }
    // 边界：100 x 100 全障碍 -> 进入 198 个格子，每个代价 1
    {
        vector<vector<int>> g(100, vector<int>(100, 1));
        g[0][0] = 0;
        check(Code03_MinimumObstacleRemovalToReachCorner::minimumObstacles(g) == 198, "Code03 100x100 全障碍");
    }
    // 边界：100 x 100 全空 -> 0
    {
        vector<vector<int>> g(100, vector<int>(100, 0));
        check(Code03_MinimumObstacleRemovalToReachCorner::minimumObstacles(g) == 0, "Code03 100x100 全空");
    }
}

// ------------------------------------------------------------
// 题目 4：堆 Dijkstra 暴力
// ------------------------------------------------------------
static int brute04(const vector<vector<int>>& g) {
    int m = (int)g.size(), n = (int)g[0].size();
    int mv[5][2] = { { 0, 0 }, { 0, 1 }, { 0, -1 }, { 1, 0 }, { -1, 0 } };
    vector<vector<int>> d(m, vector<int>(n, INT_MAX));
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
            greater<tuple<int, int, int>>> pq;
    d[0][0] = 0;
    pq.push({ 0, 0, 0 });
    while (!pq.empty()) {
        tuple<int, int, int> t = pq.top();
        pq.pop();
        int dd = get<0>(t), x = get<1>(t), y = get<2>(t);
        if (dd != d[x][y]) continue;
        for (int i = 1; i <= 4; i++) {
            int nx = x + mv[i][0], ny = y + mv[i][1];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            int w = (g[x][y] != i) ? 1 : 0;
            if (dd + w < d[nx][ny]) {
                d[nx][ny] = dd + w;
                pq.push({ dd + w, nx, ny });
            }
        }
    }
    return d[m - 1][n - 1];
}

static void test04() {
    cout << "[Code04] 最小代价有效路径\n";
    {
        vector<vector<int>> g = { { 1, 1, 1, 1 }, { 2, 2, 2, 2 }, { 1, 1, 1, 1 }, { 2, 2, 2, 2 } };
        check(Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g) == 3, "Code04 样例1");
    }
    {
        vector<vector<int>> g = { { 1, 1, 3 }, { 3, 2, 2 }, { 1, 1, 4 } };
        check(Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g) == 0, "Code04 样例2");
    }
    {
        vector<vector<int>> g = { { 1, 2 }, { 4, 3 } };
        check(Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g) == 1, "Code04 样例3");
    }
    for (int t = 0; t < 400; t++) {
        int m = randInt(1, 5), n = randInt(1, 6);
        vector<vector<int>> g(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                g[i][j] = randInt(1, 4);
        int got = Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g);
        int exp = brute04(g);
        check(got == exp, "Code04 random " + to_string(m) + "x" + to_string(n) +
                          " got=" + to_string(got) + " exp=" + to_string(exp));
    }
    // 边界：100 x 100 全 1（都指右）-> 走到最右还要改 99 次向下
    {
        vector<vector<int>> g(100, vector<int>(100, 1));
        check(Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g) == 99, "Code04 100x100 全右");
    }
    // 边界：100 x 100 全 3（都指下）-> 99
    {
        vector<vector<int>> g(100, vector<int>(100, 3));
        check(Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g) == 99, "Code04 100x100 全下");
    }
    // 边界：1 x 100 全 1（一路向右）-> 0
    {
        vector<vector<int>> g(1, vector<int>(100, 1));
        check(Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(g) == 0, "Code04 1x100 全右");
    }
}

// ------------------------------------------------------------
// 题目 5：极小极大不动点（每个格子的水线 = 到边界所有路径上最大高度的最小值）
// ------------------------------------------------------------
static int brute05(const vector<vector<int>>& h) {
    int n = (int)h.size(), m = (int)h[0].size();
    int mv[5] = { -1, 0, 1, 0, -1 };
    vector<vector<int>> lv(n, vector<int>(m, INT_MAX));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (i == 0 || i == n - 1 || j == 0 || j == m - 1)
                lv[i][j] = h[i][j];
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 1; i < n - 1; i++) {
            for (int j = 1; j < m - 1; j++) {
                int best = INT_MAX;
                for (int k = 0; k < 4; k++) {
                    int nb = lv[i + mv[k]][j + mv[k + 1]];
                    if (nb < best) best = nb;
                }
                if (best == INT_MAX) continue;
                int cand = max(h[i][j], best);
                if (cand < lv[i][j]) {
                    lv[i][j] = cand;
                    changed = true;
                }
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            ans += lv[i][j] - h[i][j];
    return ans;
}

static void test05() {
    cout << "[Code05] 接雨水 II\n";
    {
        vector<vector<int>> h = {
            { 1, 4, 3, 1, 3, 2 },
            { 3, 2, 1, 3, 2, 4 },
            { 2, 3, 3, 2, 3, 1 } };
        check(Code05_TrappingRainWaterII::trapRainWater(h) == 4, "Code05 样例1");
    }
    {
        vector<vector<int>> h = {
            { 3, 3, 3, 3, 3 },
            { 3, 2, 2, 2, 3 },
            { 3, 2, 1, 2, 3 },
            { 3, 2, 2, 2, 3 },
            { 3, 3, 3, 3, 3 } };
        check(Code05_TrappingRainWaterII::trapRainWater(h) == 10, "Code05 样例2");
    }
    for (int t = 0; t < 300; t++) {
        int n = randInt(1, 6), m = randInt(1, 6);
        vector<vector<int>> h(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                h[i][j] = randInt(0, 5);
        int got = Code05_TrappingRainWaterII::trapRainWater(h);
        int exp = brute05(h);
        check(got == exp, "Code05 random " + to_string(n) + "x" + to_string(m) +
                          " got=" + to_string(got) + " exp=" + to_string(exp));
    }
    // 边界：200 x 200 全等高 -> 0
    {
        vector<vector<int>> h(200, vector<int>(200, 7));
        check(Code05_TrappingRainWaterII::trapRainWater(h) == 0, "Code05 200x200 全等高");
    }
    // 边界：200 x 200 随机高度，与不动点实现交叉验证
    {
        vector<vector<int>> h(200, vector<int>(200));
        for (int i = 0; i < 200; i++)
            for (int j = 0; j < 200; j++)
                h[i][j] = randInt(0, 20000);
        int got = Code05_TrappingRainWaterII::trapRainWater(h);
        int exp = brute05(h);
        check(got == exp, "Code05 200x200 随机 got=" + to_string(got) + " exp=" + to_string(exp));
    }
}

// ------------------------------------------------------------
// 题目 6：BFS 求距离 + 枚举所有最短路
// ------------------------------------------------------------
static vector<vector<string>> brute06(const string& begin, const string& end, vector<string>& wl) {
    unordered_set<string> dict(wl.begin(), wl.end());
    vector<vector<string>> res;
    if (!dict.count(end)) return res;
    unordered_map<string, int> dist;
    queue<string> q;
    dist[begin] = 0;
    q.push(begin);
    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        if (cur == end) continue;
        string w = cur;
        for (int i = 0; i < (int)w.size(); i++) {
            char old = w[i];
            for (char ch = 'a'; ch <= 'z'; ch++) {
                if (ch == old) continue;
                w[i] = ch;
                if (dict.count(w) && !dist.count(w)) {
                    dist[w] = dist[cur] + 1;
                    q.push(w);
                }
            }
            w[i] = old;
        }
    }
    if (!dist.count(end)) return res;
    vector<string> p = { begin };
    function<void(const string&)> dfs = [&](const string& cur) {
        if (cur == end) {
            res.push_back(p);
            return;
        }
        string w = cur;
        for (int i = 0; i < (int)w.size(); i++) {
            char old = w[i];
            for (char ch = 'a'; ch <= 'z'; ch++) {
                if (ch == old) continue;
                w[i] = ch;
                auto it = dist.find(w);
                if (it != dist.end() && it->second == dist[cur] + 1) {
                    p.push_back(w);
                    dfs(w);
                    p.pop_back();
                }
            }
            w[i] = old;
        }
    };
    dfs(begin);
    return res;
}

static set<vector<string>> toSet(vector<vector<string>> v) {
    set<vector<string>> s;
    for (auto& p : v) s.insert(p);
    return s;
}

static void test06() {
    cout << "[Code06] 单词接龙 II\n";
    {
        vector<string> wl = { "hot", "dot", "dog", "lot", "log", "cog" };
        vector<vector<string>> got = Code06_WordLadderII::findLadders("hit", "cog", wl);
        set<vector<string>> exp = {
            { "hit", "hot", "dot", "dog", "cog" },
            { "hit", "hot", "lot", "log", "cog" } };
        check(toSet(got) == exp, "Code06 样例 hit->cog");
    }
    {
        vector<string> wl = { "hot", "dot", "dog", "lot", "log" };
        vector<vector<string>> got = Code06_WordLadderII::findLadders("hit", "cog", wl);
        check(got.empty(), "Code06 样例 无解");
    }
    for (int t = 0; t < 300; t++) {
        int L = randInt(2, 3);
        int alpha = 3;   // 'a'..'c'
        // 枚举所有长度 L、字母表前 alpha 个的单词
        vector<string> pool;
        function<void(string)> gen = [&](string cur) {
            if ((int)cur.size() == L) {
                pool.push_back(cur);
                return;
            }
            for (int c = 0; c < alpha; c++) gen(cur + (char)('a' + c));
        };
        gen("");
        shuffle(pool.begin(), pool.end(), rng);
        int k = randInt(2, min((int)pool.size(), 7));
        vector<string> wl(pool.begin(), pool.begin() + k);
        string begin = pool[randInt(0, (int)pool.size() - 1)];
        string end = (randInt(0, 1) == 0) ? wl[randInt(0, k - 1)]
                                          : pool[randInt(0, (int)pool.size() - 1)];
        // LeetCode 126 的题面保证 beginWord != endWord，这里不去测这个越界输入
        if (end == begin) continue;
        vector<vector<string>> got = Code06_WordLadderII::findLadders(begin, end, wl);
        vector<vector<string>> exp = brute06(begin, end, wl);
        bool same = (toSet(got) == toSet(exp));
        check(same, "Code06 random begin=" + begin + " end=" + end +
                    " gotPaths=" + to_string(got.size()) + " expPaths=" + to_string(exp.size()));
    }
    // 边界：7 位二进制超立方（128 个词），a->b 全翻转，最短路 7 步，共 7! = 5040 条
    {
        vector<string> wl;
        for (int mask = 1; mask < 128; mask++) {   // 不含全 a，begin 用全 a
            string w(7, 'a');
            for (int b = 0; b < 7; b++)
                if (mask >> b & 1) w[b] = 'b';
            wl.push_back(w);
        }
        string begin(7, 'a'), end(7, 'b');
        vector<vector<string>> got = Code06_WordLadderII::findLadders(begin, end, wl);
        check((int)got.size() == 5040, "Code06 超立方 5040 条，实得 " + to_string(got.size()));
        bool lenOk = true;
        for (auto& p : got)
            if ((int)p.size() != 8 || p.front() != begin || p.back() != end) lenOk = false;
        check(lenOk, "Code06 超立方 每条路径长度/端点");
        check(toSet(got).size() == got.size(), "Code06 超立方 无重复路径");
    }
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    if (failed == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed = " << failed << "\n";
    return 1;
}