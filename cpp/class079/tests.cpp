// ============================================================
// 079【必备】树型dp-下  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests -Wl,--stack=268435456 && ./tests
// 说明：本文件把 6 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       所以每个实现文件只需要编译一次、测试也只写一份。
//       本集的树可能退化成 1e5 层的链，递归解法需要大栈，所以链接时加了
//       -Wl,--stack=268435456（256MB），不加在深链用例上会栈溢出。
// ============================================================
#define NO_MAIN
#include "Code01_MinimumFuelCost.cpp"
#include "Code02_LongestPathWithDifferentAdjacent.cpp"
#include "Code03_HeightRemovalQueries.cpp"
#include "Code04_MinimumScoreAfterRemovals.cpp"
#include "Code05_CourseSelection1.cpp"
#include "Code05_CourseSelection2.cpp"

#include <random>

static mt19937_64 rng(20261211ULL);

static long long rnd(long long lo, long long hi) { // [lo, hi]
    return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1));
}

// ============================================================
// 题目1：到达首都的最少油耗
// 物理模拟：自底向上把人数汇总到父亲，每条边要 ceil(人数 / seats) 辆车
// ============================================================
static long long bruteFuel(int n, const vector<pair<int, int>>& edges, int seats) {
    vector<vector<int>> g(n);
    for (auto& e : edges) {
        g[e.first].push_back(e.second);
        g[e.second].push_back(e.first);
    }
    vector<int> par(n, -1), order;
    order.reserve(n);
    order.push_back(0);
    par[0] = -2;
    for (size_t idx = 0; idx < order.size(); idx++) {
        int u = order[idx];
        for (int v : g[u]) {
            if (v != par[u]) {
                par[v] = u;
                order.push_back(v);
            }
        }
    }
    vector<long long> cnt(n, 1);
    long long ans = 0;
    for (int idx = n - 1; idx >= 1; idx--) {
        int u = order[idx];
        ans += (cnt[u] + seats - 1) / seats;
        cnt[par[u]] += cnt[u];
    }
    return ans;
}

static void testFuel() {
    for (int it = 0; it < 400; it++) {
        int n = (int)rnd(1, 12);
        int seats = (int)rnd(1, 5);
        vector<pair<int, int>> edges;
        vector<vector<int>> roads;
        for (int i = 1; i < n; i++) {
            int p = (int)rnd(0, i - 1);
            edges.push_back({p, i});
            roads.push_back({p, i});
        }
        long long got = Code01_MinimumFuelCost::minimumFuelCost(roads, seats);
        long long exp = bruteFuel(n, edges, seats);
        if (got != exp) {
            printf("FUEL FAIL n=%d seats=%d got=%lld exp=%lld\n", n, seats, got, exp);
            exit(1);
        }
    }
    // 边界1：10 万节点的链，每人一辆车（seats=1），过边次数 1+2+...+(n-1)
    {
        int n = 100000;
        vector<vector<int>> roads;
        roads.reserve(n - 1);
        for (int i = 1; i < n; i++) roads.push_back({i - 1, i});
        long long got = Code01_MinimumFuelCost::minimumFuelCost(roads, 1);
        long long exp = 1LL * n * (n - 1) / 2;
        if (got != exp) {
            printf("FUEL CHAIN FAIL got=%lld exp=%lld\n", got, exp);
            exit(1);
        }
    }
    // 边界2：10 万节点的菊花，车位够大，每个叶子各开一辆车进城 = n-1
    {
        int n = 100000;
        vector<vector<int>> roads;
        roads.reserve(n - 1);
        for (int i = 1; i < n; i++) roads.push_back({0, i});
        long long got = Code01_MinimumFuelCost::minimumFuelCost(roads, 100000);
        long long exp = n - 1;
        if (got != exp) {
            printf("FUEL STAR FAIL got=%lld exp=%lld\n", got, exp);
            exit(1);
        }
    }
    printf("fuel ok\n");
}

// ============================================================
// 题目2：相邻字符不同的最长路径
// 暴力：枚举所有点对，沿父亲指针拼出路径，逐边检查字符
// ============================================================
static int bruteLongestPath(int n, const vector<int>& parent, const string& s) {
    vector<vector<int>> ch(n);
    for (int i = 1; i < n; i++) ch[parent[i]].push_back(i);
    vector<int> dep(n, 0), order;
    order.reserve(n);
    order.push_back(0);
    for (size_t idx = 0; idx < order.size(); idx++) {
        int u = order[idx];
        for (int v : ch[u]) {
            dep[v] = dep[u] + 1;
            order.push_back(v);
        }
    }
    int best = 1;
    for (int u = 0; u < n; u++) {
        for (int v = u; v < n; v++) {
            if (u == v) continue;
            vector<int> pu, pv;
            int a = u, b = v;
            while (dep[a] > dep[b]) { pu.push_back(a); a = parent[a]; }
            while (dep[b] > dep[a]) { pv.push_back(b); b = parent[b]; }
            while (a != b) {
                pu.push_back(a);
                pv.push_back(b);
                a = parent[a];
                b = parent[b];
            }
            pu.push_back(a);
            vector<int> path = pu;
            for (int i = (int)pv.size() - 1; i >= 0; i--) path.push_back(pv[i]);
            bool ok = true;
            for (size_t i = 1; i < path.size(); i++) {
                if (s[path[i]] == s[path[i - 1]]) { ok = false; break; }
            }
            if (ok) best = max(best, (int)path.size());
        }
    }
    return best;
}

static void testLongestPath() {
    for (int it = 0; it < 400; it++) {
        int n = (int)rnd(1, 12);
        vector<int> parent(n, -1);
        for (int i = 1; i < n; i++) parent[i] = (int)rnd(0, i - 1);
        string s;
        for (int i = 0; i < n; i++) s.push_back((char)('a' + rnd(0, 2)));
        int got = Code02_LongestPathWithDifferentAdjacent::longestPath(parent, s);
        int exp = bruteLongestPath(n, parent, s);
        if (got != exp) {
            printf("PATH FAIL n=%d got=%d exp=%d s=%s\n", n, got, exp, s.c_str());
            exit(1);
        }
    }
    // 边界：10 万节点的链，字符 a/b 交替，整条链都合法，答案是 100000
    {
        int n = 100000;
        vector<int> parent(n, -1);
        for (int i = 1; i < n; i++) parent[i] = i - 1;
        string s;
        for (int i = 0; i < n; i++) s.push_back(i % 2 == 0 ? 'a' : 'b');
        int got = Code02_LongestPathWithDifferentAdjacent::longestPath(parent, s);
        if (got != n) {
            printf("PATH CHAIN FAIL got=%d exp=%d\n", got, n);
            exit(1);
        }
    }
    // 边界：菊花上全是同一个字符，只能取两个点，长度 2；但根到任一叶子也不合法
    {
        int n = 100000;
        vector<int> parent(n, -1);
        for (int i = 1; i < n; i++) parent[i] = 0;
        string s(n, 'a');
        int got = Code02_LongestPathWithDifferentAdjacent::longestPath(parent, s);
        if (got != 1) {
            printf("PATH STAR FAIL got=%d exp=1\n", got);
            exit(1);
        }
    }
    printf("longest path ok\n");
}

// ============================================================
// 题目3：移除子树后的二叉树高度
// 暴力：每次查询从根 BFS，跳过被删子树，取最大深度
// ============================================================
struct BinTree {
    int n;
    vector<int> lc, rc, val; // 下标为节点编号（0..n-1）
};

static BinTree randomBinTree(int n) {
    BinTree t;
    t.n = n;
    t.lc.assign(n, -1);
    t.rc.assign(n, -1);
    vector<pair<int, int>> slots; // (父亲, 0左/1右)
    slots.push_back({0, 0});
    slots.push_back({0, 1});
    for (int i = 1; i < n; i++) {
        int k = (int)rnd(0, (long long)slots.size() - 1);
        auto [p, side] = slots[k];
        slots[k] = slots.back();
        slots.pop_back();
        if (side == 0) t.lc[p] = i; else t.rc[p] = i;
        slots.push_back({i, 0});
        slots.push_back({i, 1});
    }
    t.val.resize(n);
    for (int i = 0; i < n; i++) t.val[i] = i + 1;
    shuffle(t.val.begin(), t.val.end(), rng);
    return t;
}

static int bruteHeight(const BinTree& t, int ban) {
    vector<int> dep(t.n, -1);
    vector<int> q;
    q.push_back(0);
    dep[0] = 0;
    int h = 0;
    for (size_t idx = 0; idx < q.size(); idx++) {
        int u = q[idx];
        h = max(h, dep[u]);
        int cs[2] = {t.lc[u], t.rc[u]};
        for (int c : cs) {
            if (c != -1 && c != ban) {
                dep[c] = dep[u] + 1;
                q.push_back(c);
            }
        }
    }
    return h;
}

static void testHeightRemoval() {
    for (int it = 0; it < 300; it++) {
        int n = (int)rnd(2, 14);
        BinTree t = randomBinTree(n);
        vector<Code03_HeightRemovalQueries::TreeNode> pool(n);
        for (int i = 0; i < n; i++) {
            pool[i].val = t.val[i];
            pool[i].left = t.lc[i] == -1 ? nullptr : &pool[t.lc[i]];
            pool[i].right = t.rc[i] == -1 ? nullptr : &pool[t.rc[i]];
        }
        // 查询值 = 节点值，随机挑若干个非根节点
        vector<int> queries, banNodes;
        int qn = (int)rnd(1, n - 1);
        for (int i = 0; i < qn; i++) {
            int node = (int)rnd(1, n - 1);
            queries.push_back(t.val[node]);
            banNodes.push_back(node);
        }
        vector<int> got = Code03_HeightRemovalQueries::treeQueries(&pool[0], queries);
        for (int i = 0; i < qn; i++) {
            int exp = bruteHeight(t, banNodes[i]);
            if (got[i] != exp) {
                printf("HEIGHT FAIL n=%d node=%d got=%d exp=%d\n", n, banNodes[i], got[i], exp);
                exit(1);
            }
        }
    }
    // 边界1：10 万节点的随机二叉树，跑 5 个查询，与暴力 BFS 对拍
    {
        int n = 100000;
        BinTree t = randomBinTree(n);
        vector<Code03_HeightRemovalQueries::TreeNode> pool(n);
        for (int i = 0; i < n; i++) {
            pool[i].val = t.val[i];
            pool[i].left = t.lc[i] == -1 ? nullptr : &pool[t.lc[i]];
            pool[i].right = t.rc[i] == -1 ? nullptr : &pool[t.rc[i]];
        }
        vector<int> queries, banNodes;
        for (int i = 0; i < 5; i++) {
            int node = (int)rnd(1, n - 1);
            queries.push_back(t.val[node]);
            banNodes.push_back(node);
        }
        vector<int> got = Code03_HeightRemovalQueries::treeQueries(&pool[0], queries);
        for (int i = 0; i < 5; i++) {
            int exp = bruteHeight(t, banNodes[i]);
            if (got[i] != exp) {
                printf("HEIGHT BIG FAIL node=%d got=%d exp=%d\n", banNodes[i], got[i], exp);
                exit(1);
            }
        }
    }
    // 边界2：10 万节点的链（只有左孩子），删掉深度 d 的子树后高度应为 d-1
    {
        int n = 100000;
        BinTree t;
        t.n = n;
        t.lc.assign(n, -1);
        t.rc.assign(n, -1);
        t.val.resize(n);
        for (int i = 0; i < n; i++) {
            t.val[i] = i + 1;
            if (i + 1 < n) t.lc[i] = i + 1;
        }
        vector<Code03_HeightRemovalQueries::TreeNode> pool(n);
        for (int i = 0; i < n; i++) {
            pool[i].val = t.val[i];
            pool[i].left = t.lc[i] == -1 ? nullptr : &pool[t.lc[i]];
            pool[i].right = nullptr;
        }
        vector<int> queries, depths;
        for (int i = 0; i < 4; i++) {
            int d = (int)rnd(1, n - 1);
            queries.push_back(t.val[d]);
            depths.push_back(d);
        }
        vector<int> got = Code03_HeightRemovalQueries::treeQueries(&pool[0], queries);
        for (int i = 0; i < 4; i++) {
            int exp = depths[i] - 1;
            if (got[i] != exp) {
                printf("HEIGHT CHAIN FAIL d=%d got=%d exp=%d\n", depths[i], got[i], exp);
                exit(1);
            }
        }
    }
    printf("height removal ok\n");
}

// ============================================================
// 题目4：从树中删除边的最小分数
// 暴力：枚举两条边，并查集求三个连通块的异或值
// ============================================================
static int bruteScore(const vector<int>& nums, const vector<vector<int>>& edges, int ban1, int ban2) {
    int n = (int)nums.size();
    vector<int> p(n);
    for (int i = 0; i < n; i++) p[i] = i;
    function<int(int)> find = [&](int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    };
    for (int i = 0; i < (int)edges.size(); i++) {
        if (i == ban1 || i == ban2) continue;
        int a = find(edges[i][0]), b = find(edges[i][1]);
        if (a != b) p[a] = b;
    }
    vector<int> xs;
    vector<int> id(n, -1);
    for (int i = 0; i < n; i++) {
        int r = find(i);
        if (id[r] == -1) { id[r] = (int)xs.size(); xs.push_back(0); }
        xs[id[r]] ^= nums[i];
    }
    int mx = *max_element(xs.begin(), xs.end());
    int mn = *min_element(xs.begin(), xs.end());
    return mx - mn;
}

static int bruteMinScore(const vector<int>& nums, const vector<vector<int>>& edges) {
    int m = (int)edges.size();
    int ans = INT_MAX;
    for (int i = 0; i < m; i++)
        for (int j = i + 1; j < m; j++)
            ans = min(ans, bruteScore(nums, edges, i, j));
    return ans;
}

// 链专用独立解法：去掉两条边就是三段连续区间，用前缀异或枚举
static int pathMinScore(const vector<int>& nums) {
    int n = (int)nums.size();
    vector<int> px(n + 1, 0);
    for (int i = 0; i < n; i++) px[i + 1] = px[i] ^ nums[i];
    int ans = INT_MAX;
    for (int p = 1; p < n; p++)
        for (int q = p + 1; q < n; q++) {
            int a = px[p];
            int b = px[q] ^ px[p];
            int c = px[n] ^ px[q];
            ans = min(ans, max(max(a, b), c) - min(min(a, b), c));
        }
    return ans;
}

static void testMinScore() {
    for (int it = 0; it < 200; it++) {
        int n = (int)rnd(3, 10);
        vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = (int)rnd(0, 15);
        vector<vector<int>> edges;
        for (int i = 1; i < n; i++) edges.push_back({(int)rnd(0, i - 1), i});
        int got = Code04_MinimumScoreAfterRemovals::minimumScore(nums, edges);
        int exp = bruteMinScore(nums, edges);
        if (got != exp) {
            printf("SCORE FAIL n=%d got=%d exp=%d\n", n, got, exp);
            exit(1);
        }
    }
    // 边界：1000 节点的链，用前缀异或的独立解法对拍
    for (int n : {150, 1000}) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) nums[i] = (int)rnd(0, 1023);
        vector<vector<int>> edges;
        for (int i = 1; i < n; i++) edges.push_back({i - 1, i});
        int got = Code04_MinimumScoreAfterRemovals::minimumScore(nums, edges);
        int exp = pathMinScore(nums);
        if (got != exp) {
            printf("SCORE PATH FAIL n=%d got=%d exp=%d\n", n, got, exp);
            exit(1);
        }
    }
    printf("minimum score ok\n");
}

// ============================================================
// 题目5：选课（树上 01 背包）
// 暴力：枚举 1..n 的子集，要求「选了 i 就一定选它的先修课」，取最大和
// ============================================================
static int bruteCourse(int n, int m, const vector<int>& pre, const vector<int>& score) {
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount((unsigned)mask) != m) continue;
        bool ok = true;
        for (int i = 1; i <= n && ok; i++) {
            if (mask >> (i - 1) & 1) {
                if (pre[i] != 0 && !((mask >> (pre[i] - 1)) & 1)) ok = false;
            }
        }
        if (!ok) continue;
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            if (mask >> (i - 1) & 1) sum += score[i];
        }
        best = max(best, sum);
    }
    return best;
}

static int runCS1(int n, int m, const vector<int>& pre, const vector<int>& score) {
    Code05_CourseSelection1::n = n;
    Code05_CourseSelection1::m = m + 1;
    Code05_CourseSelection1::build(n);
    Code05_CourseSelection1::nums[0] = 0;
    for (int i = 1; i <= n; i++) {
        Code05_CourseSelection1::graph[pre[i]].push_back(i);
        Code05_CourseSelection1::nums[i] = score[i];
    }
    return Code05_CourseSelection1::compute();
}

static int runCS2(int n, int m, const vector<int>& pre, const vector<int>& score) {
    Code05_CourseSelection2::n = n;
    Code05_CourseSelection2::m = m;
    Code05_CourseSelection2::build(n, m);
    Code05_CourseSelection2::nums[0] = 0;
    for (int i = 1; i <= n; i++) {
        Code05_CourseSelection2::addEdge(pre[i], i);
        Code05_CourseSelection2::nums[i] = score[i];
    }
    return Code05_CourseSelection2::compute();
}

static void testCourse() {
    // 小数据：暴力 vs 普通解法 vs 最优解
    for (int it = 0; it < 300; it++) {
        int n = (int)rnd(1, 9);
        int m = (int)rnd(0, n);
        vector<int> pre(n + 1, 0), score(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            pre[i] = (int)rnd(0, i - 1);
            score[i] = (int)rnd(0, 20);
        }
        int exp = bruteCourse(n, m, pre, score);
        int got1 = runCS1(n, m, pre, score);
        int got2 = runCS2(n, m, pre, score);
        if (got1 != exp || got2 != exp) {
            printf("COURSE FAIL n=%d m=%d got1=%d got2=%d exp=%d\n", n, m, got1, got2, exp);
            exit(1);
        }
    }
    // 边界1：300 节点链，选 m 个只能是从上往下的一段前缀，答案是前 m 个学分之和
    {
        int n = 300, m = 150;
        vector<int> pre(n + 1, 0), score(n + 1, 0);
        for (int i = 1; i <= n; i++) { pre[i] = i - 1; score[i] = (int)rnd(0, 20); }
        int exp = 0;
        for (int i = 1; i <= m; i++) exp += score[i];
        int got1 = runCS1(n, m, pre, score);
        int got2 = runCS2(n, m, pre, score);
        if (got1 != exp || got2 != exp) {
            printf("COURSE CHAIN FAIL got1=%d got2=%d exp=%d\n", got1, got2, exp);
            exit(1);
        }
    }
    // 边界2：300 节点菊花，选 m 个就是挑学分最大的 m 个儿子
    {
        int n = 300, m = 300;
        vector<int> pre(n + 1, 0), score(n + 1, 0);
        for (int i = 1; i <= n; i++) { pre[i] = 0; score[i] = (int)rnd(0, 20); }
        vector<int> tmp(score.begin() + 1, score.end());
        sort(tmp.rbegin(), tmp.rend());
        int exp = 0;
        for (int i = 0; i < m; i++) exp += tmp[i];
        int got1 = runCS1(n, m, pre, score);
        int got2 = runCS2(n, m, pre, score);
        if (got1 != exp || got2 != exp) {
            printf("COURSE STAR FAIL got1=%d got2=%d exp=%d\n", got1, got2, exp);
            exit(1);
        }
    }
    // 边界3：300 节点随机树，m = 300（全选），两个解法互相印证
    {
        int n = 300, m = 300;
        vector<int> pre(n + 1, 0), score(n + 1, 0);
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            pre[i] = (int)rnd(0, i - 1);
            score[i] = (int)rnd(0, 20);
            sum += score[i];
        }
        int got1 = runCS1(n, m, pre, score);
        int got2 = runCS2(n, m, pre, score);
        if (got1 != sum || got2 != sum) {
            printf("COURSE ALL FAIL got1=%d got2=%d exp=%d\n", got1, got2, sum);
            exit(1);
        }
    }
    printf("course selection ok\n");
}

int main() {
    testFuel();
    testLongestPath();
    testHeightRemoval();
    testMinScore();
    testCourse();
    printf("all pass\n");
    return 0;
}