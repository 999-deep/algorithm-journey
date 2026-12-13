// ============================================================
// 第 137 集【扩展】线性基-下  测试
//   1) Code01 装备购买：随机小数据 2^n 全枚举（按秩判线性无关）对拍 + 边界
//   2) Code02 P哥的桶：随机小数据 2^k 全枚举最大异或和对拍 + 5*10^4 桶边界
//   3) Code03 幸运数字：随机小树「路径数字 2^k 全枚举」对拍，
//      递归版 / 迭代版互相对拍，20000 层深链边界
//   4) Code04 路径最大异或和：随机小图 (点,异或值) 状态全搜索对拍，
//      递归版 / 迭代版互相对拍，50000 点 100000 边边界
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
//      （递归版 dfs 深链最深 5*10^4 层，Windows 必须给大栈）
// ============================================================
#define NO_MAIN
#include "Code01_BuyEquipment.cpp"
#include "Code02_BucketMaximumXor.cpp"
#include "Code03_LuckyNumber1.cpp"
#include "Code03_LuckyNumber2.cpp"
#include "Code04_MaximumXorOfPath1.cpp"
#include "Code04_MaximumXorOfPath2.cpp"

static std::mt19937_64 rng(2026137ull);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static long long rndLong(long long lo, long long hi) {
    std::uniform_int_distribution<long long> d(lo, hi);
    return d(rng);
}

// 随机 60 位以内的非负数
static long long rnd60() {
    return (long long) (rng() & 0xFFFFFFFFFFFFFull);
}

static int checks = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
}

// ============================================================
// 1. Code01 装备购买：暴力枚举所有子集，用「实向量组的秩」判定
// ============================================================
static int rankOfVecs(vector<vector<double>> v, int m) {
    int rows = (int) v.size();
    vector<char> used(rows, 0);
    int r = 0;
    for (int c = 0; c < m && r < rows; c++) {
        int p = -1;
        for (int i = 0; i < rows; i++) {
            if (!used[i] && fabs(v[i][c]) > 1e-9) {
                p = i;
                break;
            }
        }
        if (p < 0) {
            continue;
        }
        used[p] = 1;
        r++;
        for (int i = 0; i < rows; i++) {
            if (i == p || used[i]) {
                continue;
            }
            double f = v[i][c] / v[p][c];
            for (int k = c; k < m; k++) {
                v[i][k] -= f * v[p][k];
            }
        }
    }
    return r;
}

// 暴力：最多买几件 + 同数量下最少花费
static void bruteEquipment(int n, int m, const vector<vector<int>>& val, const vector<int>& price,
                           int& bestCnt, int& bestCost) {
    bestCnt = 0;
    bestCost = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<vector<double>> vs;
        int cost = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                vs.push_back(vector<double>(m));
                for (int j = 0; j < m; j++) {
                    vs.back()[j] = val[i][j];
                }
                cost += price[i];
            }
        }
        int k = __builtin_popcount((unsigned) mask);
        if (rankOfVecs(vs, m) != k) {
            continue;   // 这一组里有「不必要的物品」
        }
        if (k > bestCnt || (k == bestCnt && cost < bestCost)) {
            bestCnt = k;
            bestCost = cost;
        }
    }
}

static void runEquipment(int n, int m, const vector<vector<int>>& val, const vector<int>& price) {
    using B = Code01_BuyEquipment;
    B::n = n;
    B::m = m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            B::mat[i][j] = val[i - 1][j - 1];
        }
        B::mat[i][m + 1] = price[i - 1];
    }
    // 原 compute() 不清空 basis（java 里整道题只调用一次），测试要复用就手动清
    fill(B::basis, B::basis + B::MAXN, 0);
    B::compute();
}

static void testEquipment() {
    for (int it = 0; it < 400; it++) {
        int n = rndInt(1, 7);
        int m = rndInt(1, 3);
        vector<vector<int>> val(n, vector<int>(m));
        vector<int> price(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                val[i][j] = rndInt(0, 4);
            }
            price[i] = rndInt(1, 9);
        }
        int bc, bcost;
        bruteEquipment(n, m, val, price, bc, bcost);
        runEquipment(n, m, val, price);
        check(Code01_BuyEquipment::cnt == bc,
              "装备购买 件数 it=" + to_string(it) + " got=" + to_string(Code01_BuyEquipment::cnt) +
                  " want=" + to_string(bc));
        check(Code01_BuyEquipment::cost == bcost,
              "装备购买 花费 it=" + to_string(it) + " got=" + to_string(Code01_BuyEquipment::cost) +
                  " want=" + to_string(bcost));
    }

    // 边界：n = m = 500，属性值 0..1000，价格全 1（此时只能买满秩，花费 == 秩）
    {
        int n = 500, m = 500;
        vector<vector<int>> val(n, vector<int>(m));
        vector<int> price(n, 1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                val[i][j] = (i == j) ? 1 : rndInt(0, 3);   // 保证满秩 500
            }
        }
        runEquipment(n, m, val, price);
        check(Code01_BuyEquipment::cnt == 500, "装备购买 边界满秩=500");
        check(Code01_BuyEquipment::cost == 500, "装备购买 边界花费=500");

        // 全零矩阵：一件都买不了
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                val[i][j] = 0;
            }
        }
        runEquipment(n, m, val, price);
        check(Code01_BuyEquipment::cnt == 0 && Code01_BuyEquipment::cost == 0, "装备购买 全零=0 0");
    }

    // 同价（含相等价格）大量出现，验证比较器改成严格弱序后仍拿到最少花费
    {
        int n = 60, m = 2;
        vector<vector<int>> val(n, vector<int>(m));
        vector<int> price(n);
        for (int i = 0; i < n; i++) {
            val[i][0] = rndInt(0, 10);
            val[i][1] = rndInt(0, 10);
            price[i] = 5;   // 全部同价
        }
        // n = 60 时 2^60 无法枚举，这里只验证「秩上限」和「同价时花费 = 单价 * 件数」
        runEquipment(n, m, val, price);
        // 同价时：花费 == 5 * 秩，且秩 <= 2
        check(Code01_BuyEquipment::cnt <= 2, "装备购买 同价 秩上限=m");
        check(Code01_BuyEquipment::cost == 5 * Code01_BuyEquipment::cnt, "装备购买 同价 花费一致");
    }
}

// ============================================================
// 2. Code02 P哥的桶：区间内数字 2^k 全枚举
// ============================================================
static int bruteXorSubset(const vector<int>& a) {
    int n = (int) a.size();
    int best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int x = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                x ^= a[i];
            }
        }
        best = max(best, x);
    }
    return best;
}

// 独立实现：不做线段树，全部数字直接建一棵线性基
static int plainMaxXor(const vector<int>& nums) {
    vector<int> b(31, 0);
    for (int x : nums) {
        for (int i = 30; i >= 0; i--) {
            if ((x >> i) & 1) {
                if (b[i] == 0) {
                    b[i] = x;
                    break;
                }
                x ^= b[i];
            }
        }
    }
    int ans = 0;
    for (int i = 30; i >= 0; i--) {
        ans = max(ans, ans ^ b[i]);
    }
    return ans;
}

static void clearTreeBasis() {
    using B = Code02_BucketMaximumXor;
    fill(&B::treeBasis[0][0], &B::treeBasis[0][0] + (long long) (B::MAXN << 2) * (B::BIT + 1), 0);
}

static void testBucket() {
    // 小数据：桶数 <= 10，每桶 <= 2 个数，区间长度 <= 6 → 最多 12 个数，2^12 全枚举
    for (int it = 0; it < 200; it++) {
        int m = rndInt(1, 10);
        clearTreeBasis();
        vector<vector<int>> bk(m + 1);
        int ops = rndInt(1, 12);
        for (int t = 0; t < ops; t++) {
            if (rndInt(0, 1) == 0) {
                int k = rndInt(1, m);
                int v = rndInt(0, (1 << 20) - 1);
                bk[k].push_back(v);
                Code02_BucketMaximumXor::add(k, v, 1, m, 1);
            } else {
                int l = rndInt(1, m);
                int r = rndInt(1, m);
                if (l > r) {
                    swap(l, r);
                }
                // 控制区间长度，保证暴力的 2^k 可算
                if (r - l + 1 > 6) {
                    r = min(m, l + 5);
                }
                vector<int> nums;
                for (int k = l; k <= r; k++) {
                    for (int x : bk[k]) {
                        nums.push_back(x);
                    }
                }
                int want = bruteXorSubset(nums);
                int got = Code02_BucketMaximumXor::query(l, r, m);
                check(got == want,
                      "桶 区间最大异或 it=" + to_string(it) + " [" + to_string(l) + "," + to_string(r) +
                          "] got=" + to_string(got) + " want=" + to_string(want));
            }
        }
    }

    // 边界：5*10^4 个桶，随机 2000 次操作（含 2^31-1 的值），
    // 最后用「独立的一棵线性基」交叉验证全区间查询
    {
        int m = 50000;
        clearTreeBasis();
        vector<int> all;
        all.reserve(4000);
        for (int t = 0; t < 2000; t++) {
            if (rndInt(0, 1) == 0) {
                int k = rndInt(1, m);
                int v;
                if (rndInt(0, 9) == 0) {
                    v = 0x7FFFFFFF;   // 2^31 - 1，题目上限
                } else {
                    v = rndInt(0, 0x7FFFFFFF);
                }
                all.push_back(v);
                Code02_BucketMaximumXor::add(k, v, 1, m, 1);
            } else {
                int l = rndInt(1, m), r = rndInt(1, m);
                if (l > r) {
                    swap(l, r);
                }
                int got = Code02_BucketMaximumXor::query(l, r, m);
                check(got >= 0, "桶 边界 结果非负");
            }
        }
        int got = Code02_BucketMaximumXor::query(1, m, m);
        int want = plainMaxXor(all);
        check(got == want, "桶 边界 全区间 got=" + to_string(got) + " want=" + to_string(want));
    }

    // 边界：全部桶都塞 2^31-1，最大异或和只能是它自己
    {
        int m = 300;
        clearTreeBasis();
        for (int k = 1; k <= m; k++) {
            Code02_BucketMaximumXor::add(k, 0x7FFFFFFF, 1, m, 1);
        }
        check(Code02_BucketMaximumXor::query(1, m, m) == 0x7FFFFFFF, "桶 全 2^31-1");
        check(Code02_BucketMaximumXor::query(77, 300, m) == 0x7FFFFFFF, "桶 子区间 2^31-1");
    }
}

// ============================================================
// 3. Code03 幸运数字
// ============================================================
// a 到 b 的路径上的点权（含两端）
static vector<long long> treePathVals(int n, const vector<vector<int>>& adj,
                                     const vector<long long>& val, int a, int b) {
    vector<int> par(n + 1, 0);
    vector<char> vis(n + 1, 0);
    queue<int> q;
    q.push(a);
    vis[a] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = 1;
                par[v] = u;
                q.push(v);
            }
        }
    }
    vector<long long> res;
    int cur = b;
    res.push_back(val[cur]);
    while (cur != a) {
        cur = par[cur];
        res.push_back(val[cur]);
    }
    return res;
}

static long long brutePathMaxXor(const vector<long long>& vals) {
    int n = (int) vals.size();
    long long best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        long long x = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                x ^= vals[i];
            }
        }
        best = max(best, x);
    }
    return best;
}

struct TreeCase {
    int n = 0;
    vector<vector<int>> adj;
    vector<long long> val;
};

// 随机树：先随机一个父亲，再把标号打乱
static TreeCase randomTree(int n, long long maxVal) {
    TreeCase tc;
    tc.n = n;
    tc.adj.assign(n + 1, {});
    tc.val.assign(n + 1, 0);
    vector<int> perm(n);
    for (int i = 0; i < n; i++) {
        perm[i] = i + 1;
    }
    shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i < n; i++) {
        int p = rndInt(0, i - 1);
        int u = perm[i], v = perm[p];
        tc.adj[u].push_back(v);
        tc.adj[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) {
        tc.val[i] = maxVal <= 63 ? rndLong(0, maxVal) : (rnd60() & maxVal);
    }
    return tc;
}

// 题目允许的值域是 < 2^60
static const long long MASK60 = 0xFFFFFFFFFFFFFFFull;

static void buildLucky(TreeCase& tc, int a, int b, long long& v1, long long& v2) {
    using B1 = Code03_LuckyNumber1;
    using B2 = Code03_LuckyNumber2;
    B1::prepare(tc.n);
    B2::prepare(tc.n);
    for (int i = 1; i <= tc.n; i++) {
        B1::arr[i] = tc.val[i];
        B2::arr[i] = tc.val[i];
    }
    for (int i = 1; i <= tc.n; i++) {
        for (int v : tc.adj[i]) {
            if (i < v) {
                B1::addEdge(i, v);
                B1::addEdge(v, i);
                B2::addEdge(i, v);
                B2::addEdge(v, i);
            }
        }
    }
    B1::dfs(1, 0);
    B2::dfs(1);
    v1 = B1::query(a, b);
    v2 = B2::query(a, b);
}

static void testLucky() {
    // 小树：两版都必须等于 2^路径长度 全枚举
    for (int it = 0; it < 150; it++) {
        int n = rndInt(1, 10);
        TreeCase tc = randomTree(n, 63);
        for (int t = 0; t < 6; t++) {
            int a = rndInt(1, n), b = rndInt(1, n);
            long long want = brutePathMaxXor(treePathVals(n, tc.adj, tc.val, a, b));
            long long v1, v2;
            buildLucky(tc, a, b, v1, v2);
            check(v1 == want, "幸运数字 递归 it=" + to_string(it) + " " + to_string(a) + "-" + to_string(b) +
                                  " got=" + to_string(v1) + " want=" + to_string(want));
            check(v2 == want, "幸运数字 迭代 it=" + to_string(it) + " " + to_string(a) + "-" + to_string(b) +
                                  " got=" + to_string(v2) + " want=" + to_string(want));
        }
    }

    // 中树 + 60 位点权：两版互相对拍
    for (int it = 0; it < 30; it++) {
        int n = rndInt(2, 300);
        TreeCase tc = randomTree(n, MASK60);
        for (int t = 0; t < 20; t++) {
            int a = rndInt(1, n), b = rndInt(1, n);
            long long v1, v2;
            buildLucky(tc, a, b, v1, v2);
            check(v1 == v2, "幸运数字 两版一致 it=" + to_string(it) + " " + to_string(a) + "-" + to_string(b));
        }
    }

    // 边界：n = 20000 的一条链（dfs 深度 20000），点权 60 位
    {
        int n = 20000;
        TreeCase tc;
        tc.n = n;
        tc.adj.assign(n + 1, {});
        tc.val.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            tc.val[i] = rnd60();
        }
        for (int i = 1; i < n; i++) {
            tc.adj[i].push_back(i + 1);
            tc.adj[i + 1].push_back(i);
        }
        // 1 到 n 的整条链就是全集
        long long v1, v2;
        buildLucky(tc, 1, n, v1, v2);
        check(v1 == v2, "幸运数字 深链 20000 两版一致");
        // 独立交叉验证：整条链的数字直接用独立线性基求最大异或
        vector<long long> vals(tc.val.begin() + 1, tc.val.end());
        // 独立的 long long 线性基
        long long b[61] = {0};
        for (long long x : vals) {
            for (int i = 60; i >= 0; i--) {
                if ((x >> i) & 1) {
                    if (b[i] == 0) {
                        b[i] = x;
                        break;
                    }
                    x ^= b[i];
                }
            }
        }
        long long ans = 0;
        for (int i = 60; i >= 0; i--) {
            ans = max(ans, ans ^ b[i]);
        }
        (void) 0;
        check(v1 == ans, "幸运数字 深链 20000 独立验证 got=" + to_string(v1) + " want=" + to_string(ans));

        // 链上随机 30 组查询，两版一致
        for (int t = 0; t < 30; t++) {
            int a = rndInt(1, n), bb = rndInt(1, n);
            long long x1, x2;
            buildLucky(tc, a, bb, x1, x2);
            check(x1 == x2, "幸运数字 深链随机查询 两版一致");
        }
    }
}

// ============================================================
// 4. Code04 路径最大异或和
// ============================================================
// 暴力：(点, 当前异或值) 状态全搜索，边权必须 < 2^W
static long long bruteXorPath(int n, const vector<array<int, 3>>& edges, int W) {
    int S = 1 << W;
    vector<vector<char>> vis(n + 1, vector<char>(S, 0));
    queue<pair<int, int>> q;
    vis[1][0] = 1;
    q.push({1, 0});
    while (!q.empty()) {
        auto [u, x] = q.front();
        q.pop();
        for (auto& e : edges) {
            int a = e[0], b = e[1], w = e[2];
            int v = -1, y = -1;
            if (a == u) {
                v = b;
                y = x ^ w;
            } else if (b == u) {
                v = a;
                y = x ^ w;
            } else {
                continue;
            }
            if (!vis[v][y]) {
                vis[v][y] = 1;
                q.push({v, y});
            }
        }
    }
    long long best = 0;
    for (int x = 0; x < S; x++) {
        if (vis[n][x]) {
            best = max(best, (long long) x);
        }
    }
    return best;
}

static void buildXorPath(int n, const vector<array<int, 3>>& edges, long long& v1, long long& v2) {
    using B1 = Code04_MaximumXorOfPath1;
    using B2 = Code04_MaximumXorOfPath2;
    B1::prepare(n);
    B2::prepare(n);
    fill(B1::visited + 1, B1::visited + n + 1, false);
    fill(B2::visited + 1, B2::visited + n + 1, false);
    for (auto& e : edges) {
        B1::addEdge(e[0], e[1], e[2]);
        B1::addEdge(e[1], e[0], e[2]);
        B2::addEdge(e[0], e[1], e[2]);
        B2::addEdge(e[1], e[0], e[2]);
    }
    B1::dfs(1, 0, 0);
    B2::dfs(1);
    v1 = B1::query(B1::path[n]);
    v2 = B2::query(B2::path[n]);
}

static void testXorPath() {
    // 小图：随机连通图（先造生成树，再补边），边权 < 2^W，W <= 5
    for (int it = 0; it < 200; it++) {
        int n = rndInt(1, 6);
        int W = rndInt(2, 5);
        vector<array<int, 3>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rndInt(1, i - 1);
            edges.push_back({p, i, rndInt(0, (1 << W) - 1)});
        }
        int extra = rndInt(0, 4);
        for (int t = 0; t < extra && n >= 2; t++) {
            int u = rndInt(1, n), v = rndInt(1, n);
            if (u == v) {
                continue;
            }
            // 避免重边：两版对重边的处理一致，但暴力与算法的语义边界不想纠缠，
            // 这里只造简单图
            bool dup = false;
            for (auto& e : edges) {
                if ((e[0] == u && e[1] == v) || (e[0] == v && e[1] == u)) {
                    dup = true;
                }
            }
            if (dup) {
                continue;
            }
            edges.push_back({u, v, rndInt(0, (1 << W) - 1)});
        }
        long long want = bruteXorPath(n, edges, W);
        long long v1, v2;
        buildXorPath(n, edges, v1, v2);
        check(v1 == want, "路径异或 递归 it=" + to_string(it) + " got=" + to_string(v1) + " want=" + to_string(want));
        check(v2 == want, "路径异或 迭代 it=" + to_string(it) + " got=" + to_string(v2) + " want=" + to_string(want));
    }

    // 中图 + 10^18 级边权：两版互相对拍
    for (int it = 0; it < 20; it++) {
        int n = rndInt(2, 200);
        int m = rndInt(n - 1, 400);
        vector<array<int, 3>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rndInt(1, i - 1);
            edges.push_back({p, i, 0});
        }
        while ((int) edges.size() < m) {
            int u = rndInt(1, n), v = rndInt(1, n);
            if (u == v) {
                continue;
            }
            edges.push_back({u, v, 0});
        }
        // 权重单独生成：array<int,3> 存端点 + 边权，中图权重用 30 位即可；
        // 10^18 级边权在下面的 50000 / 100000 边界里单独用 long long 结构体验证
        for (auto& e : edges) {
            e[2] = rndInt(0, (1 << 30) - 1);
        }
        long long v1, v2;
        buildXorPath(n, edges, v1, v2);
        check(v1 == v2, "路径异或 两版一致 it=" + to_string(it));
    }

    // 边界：n = 50000，m = 100000（生成树 49999 条 + 50001 条额外边），
    // 边权最高 10^18，递归版 dfs 深度 50000
    {
        int n = 50000;
        struct E {
            int u, v;
            long long w;
        };
        vector<E> es;
        es.reserve(100000);
        for (int i = 2; i <= n; i++) {
            es.push_back({i - 1, i, rndLong(0, 1000000000000000000LL)});
        }
        for (int t = 0; t < 50001; t++) {
            int u = rndInt(1, n), v = rndInt(1, n);
            if (u == v) {
                continue;
            }
            es.push_back({u, v, rndLong(0, 1000000000000000000LL)});
        }
        using B1 = Code04_MaximumXorOfPath1;
        using B2 = Code04_MaximumXorOfPath2;
        B1::prepare(n);
        B2::prepare(n);
        fill(B1::visited + 1, B1::visited + n + 1, false);
        fill(B2::visited + 1, B2::visited + n + 1, false);
        for (auto& e : es) {
            B1::addEdge(e.u, e.v, e.w);
            B1::addEdge(e.v, e.u, e.w);
            B2::addEdge(e.u, e.v, e.w);
            B2::addEdge(e.v, e.u, e.w);
        }
        B1::dfs(1, 0, 0);
        B2::dfs(1);
        long long v1 = B1::query(B1::path[n]);
        long long v2 = B2::query(B2::path[n]);
        check(v1 == v2, "路径异或 50000/100000 两版一致 v1=" + to_string(v1) + " v2=" + to_string(v2));
        check(v1 >= 0, "路径异或 边界 非负");
    }

    // 边界：单点图（n = 1），答案是 0
    {
        int n = 1;
        vector<array<int, 3>> edges;
        long long v1, v2;
        buildXorPath(n, edges, v1, v2);
        check(v1 == 0 && v2 == 0, "路径异或 n=1 答案 0");
    }
}

int main() {
    cout << "class137 tests start\n";

    testEquipment();
    cout << "  [1/4] Code01 装备购买 ok (" << checks << " checks)\n";

    testBucket();
    cout << "  [2/4] Code02 P哥的桶 ok (" << checks << " checks)\n";

    testLucky();
    cout << "  [3/4] Code03 幸运数字 ok (" << checks << " checks)\n";

    testXorPath();
    cout << "  [4/4] Code04 路径最大异或和 ok (" << checks << " checks)\n";

    cout << "all pass (" << checks << " checks)\n";
    return 0;
}