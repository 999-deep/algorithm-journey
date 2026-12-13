// ============================================================
// 第 057 集【必备】并查集-下  ·  tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_MostStonesRemovedWithSameRowOrColumn.cpp"
#include "Code02_FindAllPeopleWithSecret.cpp"
#include "Code03_NumberOfGoodPaths.cpp"
#include "Code04_MinimizeMalwareSpreadII.cpp"

#include <random>

// ------------------------------------------------------------
// 暴力1：石头按「同行/同列」建图，答案 = n - 连通块数
// ------------------------------------------------------------
static int bruteStones(const vector<vector<int>>& stones) {
    int n = (int)stones.size();
    if (n == 0) return 0;
    vector<int> f(n);
    for (int i = 0; i < n; i++) f[i] = i;
    function<int(int)> fnd = [&](int x) { return f[x] == x ? x : f[x] = fnd(f[x]); };
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                f[fnd(i)] = fnd(j);
            }
        }
    }
    int comps = 0;
    for (int i = 0; i < n; i++) comps += (fnd(i) == i);
    return n - comps;
}

// ------------------------------------------------------------
// 暴力2：按时间分组，组内反复传播到不动点
// ------------------------------------------------------------
static vector<int> bruteSecret(int n, vector<array<int, 3>> ms, int first) {
    vector<char> know(n, 0);
    know[0] = 1;
    know[first] = 1;
    sort(ms.begin(), ms.end(), [](const array<int, 3>& a, const array<int, 3>& b) { return a[2] < b[2]; });
    int m = (int)ms.size();
    for (int l = 0, r; l < m;) {
        r = l;
        while (r + 1 < m && ms[l][2] == ms[r + 1][2]) r++;
        bool changed = true;
        while (changed) {
            changed = false;
            for (int i = l; i <= r; i++) {
                int a = ms[i][0], b = ms[i][1];
                if (know[a] || know[b]) {
                    if (!know[a]) { know[a] = 1; changed = true; }
                    if (!know[b]) { know[b] = 1; changed = true; }
                }
            }
        }
        l = r + 1;
    }
    vector<int> ans;
    for (int i = 0; i < n; i++) if (know[i]) ans.push_back(i);
    return ans;
}

// ------------------------------------------------------------
// 暴力3：树上从 u 出发只走 vals <= vals[u] 的点，
//        数 v >= u 且 vals[v] == vals[u] 的 v
// ------------------------------------------------------------
static int bruteGood(const vector<int>& vals, const vector<array<int, 2>>& edges) {
    int n = (int)vals.size();
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    int ans = 0;
    vector<char> vis(n);
    for (int u = 0; u < n; u++) {
        fill(vis.begin(), vis.end(), 0);
        vector<int> stk{u};
        vis[u] = 1;
        while (!stk.empty()) {
            int x = stk.back();
            stk.pop_back();
            if (vals[x] == vals[u] && x >= u) ans++;
            for (int y : adj[x]) {
                if (!vis[y] && vals[y] <= vals[u]) {
                    vis[y] = 1;
                    stk.push_back(y);
                }
            }
        }
    }
    return ans;
}

// ------------------------------------------------------------
// 暴力4：枚举删掉哪个源头，BFS 数最终感染数
// ------------------------------------------------------------
static int bruteMalware(const vector<vector<int>>& graph, vector<int> initial) {
    int n = (int)graph.size();
    sort(initial.begin(), initial.end());
    int best = initial[0], bestCnt = INT_MAX;
    for (int cand : initial) {
        vector<char> vis(n, 0);
        vis[cand] = 1;   // 被删掉的点彻底移除，不再属于网络
        vector<int> q;
        for (int s : initial) {
            if (s != cand && !vis[s]) {
                vis[s] = 1;
                q.push_back(s);
            }
        }
        for (size_t h = 0; h < q.size(); h++) {
            int x = q[h];
            for (int y = 0; y < n; y++) {
                if (graph[x][y] == 1 && !vis[y]) {
                    vis[y] = 1;
                    q.push_back(y);
                }
            }
        }
        int cnt = 0;
        for (int i = 0; i < n; i++) if (vis[i]) cnt++;
        if (cnt < bestCnt) {
            bestCnt = cnt;
            best = cand;
        }
    }
    return best;
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    mt19937 rng(20261211);

    // ================= 题目1 随机对拍 =================
    for (int iter = 0; iter < 3000; iter++) {
        int C = (int)(rng() % 4) + 1;
        int cap = min(8, C * C);
        int n = (int)(rng() % cap) + 1;
        vector<vector<int>> stones(n, vector<int>(2));
        set<pair<int, int>> used;
        for (int i = 0; i < n; i++) {
            while (true) {
                int x = (int)(rng() % C), y = (int)(rng() % C);
                if (used.insert({x, y}).second) {
                    stones[i][0] = x;
                    stones[i][1] = y;
                    break;
                }
            }
        }
        int got = Code01_MostStonesRemovedWithSameRowOrColumn::removeStones(stones);
        int want = bruteStones(stones);
        if (got != want) {
            printf("Code01 FAIL iter=%d n=%d got=%d want=%d\n", iter, n, got, want);
            for (auto& s : stones) printf("  (%d,%d)\n", s[0], s[1]);
            return 1;
        }
    }
    // 边界：1000 块石头两两不同行不同列 -> 0
    {
        vector<vector<int>> stones(1000, vector<int>(2));
        for (int i = 0; i < 1000; i++) { stones[i][0] = i; stones[i][1] = i + 500; }
        int got = Code01_MostStonesRemovedWithSameRowOrColumn::removeStones(stones);
        if (got != 0) { printf("Code01 big-1 FAIL got=%d\n", got); return 1; }
    }
    // 边界：1000 块石头全在同一行 -> 999
    {
        vector<vector<int>> stones(1000, vector<int>(2));
        for (int i = 0; i < 1000; i++) { stones[i][0] = 7; stones[i][1] = i; }
        int got = Code01_MostStonesRemovedWithSameRowOrColumn::removeStones(stones);
        if (got != 999) { printf("Code01 big-2 FAIL got=%d\n", got); return 1; }
    }
    // 边界：1000 块石头随机落在 40x40 内，与暴力对拍
    {
        vector<vector<int>> stones;
        set<pair<int, int>> used;
        while ((int)stones.size() < 1000) {
            int x = (int)(rng() % 40), y = (int)(rng() % 40);
            if (used.insert({x, y}).second) stones.push_back({x, y});
        }
        int got = Code01_MostStonesRemovedWithSameRowOrColumn::removeStones(stones);
        int want = bruteStones(stones);
        if (got != want) { printf("Code01 big-3 FAIL got=%d want=%d\n", got, want); return 1; }
    }
    printf("Code01 pass\n");

    // ================= 题目2 随机对拍 =================
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)(rng() % 7) + 2;
        int m = (int)(rng() % 9) + 1;
        int first = (int)(rng() % n);
        vector<array<int, 3>> ms(m);
        for (int i = 0; i < m; i++) {
            int a = (int)(rng() % n), b = (int)(rng() % n);
            if (a == b) b = (b + 1) % n;
            ms[i] = {a, b, (int)(rng() % 3)};
        }
        vector<array<int, 3>> cp = ms;
        vector<int> got = Code02_FindAllPeopleWithSecret::findAllPeople(n, cp, first);
        vector<int> want = bruteSecret(n, ms, first);
        sort(got.begin(), got.end());
        if (got != want) {
            printf("Code02 FAIL iter=%d n=%d first=%d got/want:\n", iter, n, first);
            for (int v : got) printf("%d ", v);
            printf("| ");
            for (int v : want) printf("%d ", v);
            printf("\n");
            for (auto& e : ms) printf("  (%d,%d,%d)\n", e[0], e[1], e[2]);
            return 1;
        }
    }
    // 边界：n=100000 的长链，时刻递增，秘密一路传到底
    {
        const int n = 100000;
        vector<array<int, 3>> ms;
        ms.reserve(n);
        for (int k = 1; k + 1 < n; k++) {
            ms.push_back({k, k + 1, k});
        }
        vector<int> got = Code02_FindAllPeopleWithSecret::findAllPeople(n, ms, 1);
        if ((int)got.size() != n) { printf("Code02 big-1 FAIL size=%d\n", (int)got.size()); return 1; }
    }
    // 边界：只有 first 知道，秘密传不出去
    {
        const int n = 100000;
        vector<array<int, 3>> ms = {{2, 3, 1}, {4, 5, 1}, {3, 4, 2}};
        vector<int> got = Code02_FindAllPeopleWithSecret::findAllPeople(n, ms, 1);
        if (got != vector<int>({0, 1})) { printf("Code02 big-2 FAIL size=%d\n", (int)got.size()); return 1; }
    }
    // 边界：同一时刻的传递闭包（链式三人在同一时刻开会）
    {
        vector<array<int, 3>> ms = {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}};
        vector<int> got = Code02_FindAllPeopleWithSecret::findAllPeople(4, ms, 0);
        if (got != vector<int>({0, 1, 2, 3})) { printf("Code02 edge-1 FAIL\n"); return 1; }
    }
    printf("Code02 pass\n");

    // ================= 题目3 随机对拍 =================
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)(rng() % 9) + 1;
        vector<int> vals(n);
        for (int i = 0; i < n; i++) vals[i] = (int)(rng() % 3) + 1;
        vector<array<int, 2>> edges;
        for (int i = 1; i < n; i++) {
            int p = (int)(rng() % i);
            edges.push_back({p, i});
        }
        // 打乱边的顺序，验证「按 max(vals) 排序」与输入顺序无关
        shuffle(edges.begin(), edges.end(), rng);
        vector<int> v2 = vals;
        vector<array<int, 2>> e2 = edges;
        int got = Code03_NumberOfGoodPaths::numberOfGoodPaths(v2, e2);
        int want = bruteGood(vals, edges);
        if (got != want) {
            printf("Code03 FAIL iter=%d n=%d got=%d want=%d\n", iter, n, got, want);
            for (int v : vals) printf("%d ", v);
            printf("\n");
            for (auto& e : edges) printf("  (%d,%d)\n", e[0], e[1]);
            return 1;
        }
    }
    // 边界：n=30000 的链，权值全相等 -> n*(n+1)/2
    {
        const int n = 30000;
        vector<int> vals(n, 1);
        vector<array<int, 2>> edges;
        edges.reserve(n - 1);
        for (int i = 0; i + 1 < n; i++) edges.push_back({i, i + 1});
        int got = Code03_NumberOfGoodPaths::numberOfGoodPaths(vals, edges);
        long long want = 1LL * n * (n + 1) / 2;
        if (got != want) { printf("Code03 big-1 FAIL got=%d want=%lld\n", got, want); return 1; }
    }
    // 边界：n=30000 的链，权值严格递增 -> 只有单点路径
    {
        const int n = 30000;
        vector<int> vals(n);
        for (int i = 0; i < n; i++) vals[i] = i + 1;
        vector<array<int, 2>> edges;
        edges.reserve(n - 1);
        for (int i = 0; i + 1 < n; i++) edges.push_back({i, i + 1});
        int got = Code03_NumberOfGoodPaths::numberOfGoodPaths(vals, edges);
        if (got != n) { printf("Code03 big-2 FAIL got=%d want=%d\n", got, n); return 1; }
    }
    // 边界：n=30000 的菊花，中心权 1、叶子权 2 -> 单点 n 条 + 叶子两两 C(n-1,2)
    {
        const int n = 30000;
        vector<int> vals(n);
        vals[0] = 1;
        for (int i = 1; i < n; i++) vals[i] = 2;
        vector<array<int, 2>> edges;
        edges.reserve(n - 1);
        for (int i = 1; i < n; i++) edges.push_back({0, i});
        int got = Code03_NumberOfGoodPaths::numberOfGoodPaths(vals, edges);
        long long want = (long long)n + 1LL * (n - 1) * (n - 2) / 2;
        if (got != want) { printf("Code03 big-3 FAIL got=%d want=%lld\n", got, want); return 1; }
    }
    printf("Code03 pass\n");

    // ================= 题目4 随机对拍 =================
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)(rng() % 7) + 1;
        vector<vector<int>> graph(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (rng() % 100 < 35) {
                    graph[i][j] = graph[j][i] = 1;
                }
            }
        }
        vector<int> initial;
        for (int i = 0; i < n; i++) if (rng() % 3 == 0) initial.push_back(i);
        if (initial.empty()) initial.push_back((int)(rng() % n));
        vector<int> i1 = initial, i2 = initial;
        vector<vector<int>> g2 = graph;
        int got = Code04_MinimizeMalwareSpreadII::minMalwareSpread(g2, i1);
        int want = bruteMalware(graph, i2);
        if (got != want) {
            printf("Code04 FAIL iter=%d n=%d got=%d want=%d\n", iter, n, got, want);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) printf("%d", graph[i][j]);
                printf("\n");
            }
            printf("initial:");
            for (int v : initial) printf(" %d", v);
            printf("\n");
            return 1;
        }
    }
    // 边界：n=300 完全图，三个源头 -> 谁也救不了，返回最小源头
    {
        const int n = 300;
        vector<vector<int>> graph(n, vector<int>(n, 1));
        for (int i = 0; i < n; i++) graph[i][i] = 0;
        vector<int> initial = {0, 5, 10};
        int got = Code04_MinimizeMalwareSpreadII::minMalwareSpread(graph, initial);
        if (got != 0) { printf("Code04 big-1 FAIL got=%d\n", got); return 1; }
    }
    // 边界：n=300，1 连 2..299 的菊花，initial={0,1} -> 删 1 只感染 0，返回 1
    {
        const int n = 300;
        vector<vector<int>> graph(n, vector<int>(n, 0));
        for (int i = 2; i < n; i++) { graph[1][i] = graph[i][1] = 1; }
        vector<int> initial = {0, 1};
        int got = Code04_MinimizeMalwareSpreadII::minMalwareSpread(graph, initial);
        if (got != 1) { printf("Code04 big-2 FAIL got=%d\n", got); return 1; }
    }
    // 边界：只有一个源头，删它救不了任何点（它自己本来也不被统计），返回它本身
    {
        const int n = 300;
        vector<vector<int>> graph(n, vector<int>(n, 0));
        for (int i = 1; i < n; i++) graph[0][i] = graph[i][0] = 1;
        vector<int> initial = {0};
        int got = Code04_MinimizeMalwareSpreadII::minMalwareSpread(graph, initial);
        if (got != 0) { printf("Code04 big-3 FAIL got=%d\n", got); return 1; }
    }
    printf("Code04 pass\n");

    printf("all pass\n");
    return 0;
}