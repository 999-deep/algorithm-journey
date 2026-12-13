// ============================================================
// 第 074 集 对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   ->  打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_PartitionedKnapsack.cpp"
#include "Code02_MaximumValueOfKcoinsFromPiles.cpp"
#include "Code03_UnboundedKnapsack.cpp"
#include "Code04_RegularExpressionMatching.cpp"
#include "Code05_WildcardMatching.cpp"
#include "Code06_BuyingHayMinimumCost.cpp"

static mt19937 rng(20241211u);

static int rnd(int lo, int hi) { return lo + (int)(rng() % (unsigned)(hi - lo + 1)); }

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL: " << what << '\n';
        exit(1);
    }
}

// ------------------------------------------------------------------
// Code01：分组背包
// ------------------------------------------------------------------
static void setAndSort01(const vector<array<int, 3>>& items) {
    int n = (int)items.size();
    Code01_PartitionedKnapsack::n = n;
    for (int i = 1; i <= n; i++) {
        Code01_PartitionedKnapsack::arr[i][0] = items[i - 1][0];
        Code01_PartitionedKnapsack::arr[i][1] = items[i - 1][1];
        Code01_PartitionedKnapsack::arr[i][2] = items[i - 1][2];
    }
    vector<int> order(n);
    iota(order.begin(), order.end(), 1);
    stable_sort(order.begin(), order.end(), [](int a, int b) {
        return Code01_PartitionedKnapsack::arr[a][2] < Code01_PartitionedKnapsack::arr[b][2];
    });
    vector<array<int, 3>> tmp(n + 1);
    for (int i = 1; i <= n; i++) {
        for (int d = 0; d < 3; d++) tmp[i][d] = Code01_PartitionedKnapsack::arr[order[i - 1]][d];
    }
    for (int i = 1; i <= n; i++) {
        for (int d = 0; d < 3; d++) Code01_PartitionedKnapsack::arr[i][d] = tmp[i][d];
    }
}

// 暴力：按组枚举，每组选 0 件或 1 件
static int brute01(const vector<array<int, 3>>& items, int cap) {
    map<int, vector<pair<int, int>>> g;
    for (const auto& it : items) g[it[2]].push_back({it[0], it[1]});
    vector<vector<pair<int, int>>> gs;
    for (auto& kv : g) gs.push_back(kv.second);
    function<int(int, int)> dfs = [&](int idx, int c) -> int {
        if (idx == (int)gs.size()) return 0;
        int best = dfs(idx + 1, c);
        for (const auto& p : gs[idx]) {
            if (p.first <= c) best = max(best, p.second + dfs(idx + 1, c - p.first));
        }
        return best;
    };
    return dfs(0, cap);
}

static void test01() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 8);
        int cap = rnd(0, 15);
        int groups = rnd(1, 3);
        vector<array<int, 3>> items(n);
        for (int i = 0; i < n; i++) {
            // 题目保证体积是正数。若体积为 0，空间压缩版 compute2 在同一组内会
        // 通过 dp[j-0] == dp[j] 重复叠加同组物品，语义被破坏（见 md 易错点）
        items[i][0] = rnd(1, 6);
            items[i][1] = rnd(0, 20);
            items[i][2] = rnd(1, groups);
        }
        setAndSort01(items);
        Code01_PartitionedKnapsack::m = cap;
        int a = Code01_PartitionedKnapsack::compute1();
        int b = Code01_PartitionedKnapsack::compute2();
        int c = brute01(items, cap);
        check(a == b && b == c, "Code01 iter=" + to_string(iter));
    }
    // 边界：n=1000, m=1000
    {
        int n = 1000, cap = 1000;
        vector<array<int, 3>> items(n);
        for (int i = 0; i < n; i++) {
            items[i][0] = rnd(1, 60);
            items[i][1] = rnd(1, 100);
            items[i][2] = i % 50 + 1;
        }
        setAndSort01(items);
        Code01_PartitionedKnapsack::m = cap;
        check(Code01_PartitionedKnapsack::compute1() == Code01_PartitionedKnapsack::compute2(),
              "Code01 boundary n=1000 m=1000");
    }
    // 边界：全部同组（只有一个组，最多挑 1 件）
    {
        int n = 1000, cap = 1000;
        vector<array<int, 3>> items(n);
        for (int i = 0; i < n; i++) {
            items[i][0] = rnd(1, 60);
            items[i][1] = rnd(1, 100);
            items[i][2] = 7;
        }
        setAndSort01(items);
        Code01_PartitionedKnapsack::m = cap;
        int a = Code01_PartitionedKnapsack::compute1();
        int b = Code01_PartitionedKnapsack::compute2();
        int best = 0;
        for (int i = 0; i < n; i++) if (items[i][0] <= cap) best = max(best, items[i][1]);
        check(a == b && a == best, "Code01 one-group boundary");
    }
}

// ------------------------------------------------------------------
// Code02：从栈中取 K 个硬币
// ------------------------------------------------------------------
static int brute02(const vector<vector<int>>& piles, int k) {
    const int NEG = INT_MIN / 4;
    function<int(int, int)> dfs = [&](int i, int rest) -> int {
        if (i == (int)piles.size()) return rest == 0 ? 0 : NEG;
        int best = NEG;
        int sum = 0;
        for (int t = 0; t <= min((int)piles[i].size(), rest); t++) {
            if (t > 0) sum += piles[i][t - 1];
            int sub = dfs(i + 1, rest - t);
            if (sub > NEG / 2) best = max(best, sum + sub);
        }
        return best;
    };
    return dfs(0, k);
}

static void test02() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 5);
        vector<vector<int>> piles(n);
        int total = 0;
        for (int i = 0; i < n; i++) {
            int len = rnd(1, 4);
            piles[i].resize(len);
            for (int j = 0; j < len; j++) {
                piles[i][j] = rnd(1, 20);
                total++;
            }
        }
        int k = rnd(0, total);
        int a = Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins1(piles, k);
        int b = Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins2(piles, k);
        int c = brute02(piles, k);
        check(a == b && b == c, "Code02 iter=" + to_string(iter) + " k=" + to_string(k));
    }
    // 边界：总硬币 2000，k=2000；面值全 1 -> 答案必为 2000
    {
        vector<vector<int>> piles(2, vector<int>(1000, 1));
        int a = Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins1(piles, 2000);
        int b = Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins2(piles, 2000);
        check(a == b && a == 2000, "Code02 boundary 2000 coins");
    }
    // 边界：1000 个栈，每栈 2 枚
    {
        vector<vector<int>> piles(1000, vector<int>(2));
        for (int i = 0; i < 1000; i++) {
            piles[i][0] = rnd(1, 100000);
            piles[i][1] = rnd(1, 100000);
        }
        int a = Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins1(piles, 1500);
        int b = Code02_MaximumValueOfKcoinsFromPiles::maxValueOfCoins2(piles, 1500);
        check(a == b, "Code02 boundary 1000 piles");
    }
}

// ------------------------------------------------------------------
// Code03：完全背包
// ------------------------------------------------------------------
static long long brute03(int idx, int rem) {
    if (idx == 0) return 0;
    long long best = brute03(idx - 1, rem);
    if (rem >= Code03_UnboundedKnapsack::cost[idx]) {
        best = max(best, (long long)Code03_UnboundedKnapsack::val[idx] + brute03(idx, rem - Code03_UnboundedKnapsack::cost[idx]));
    }
    return best;
}

static void test03() {
    for (int iter = 0; iter < 2000; iter++) {
        int items = rnd(1, 4);
        int cap = rnd(0, 24);
        for (int i = 1; i <= items; i++) {
            Code03_UnboundedKnapsack::cost[i] = rnd(1, 8);
            Code03_UnboundedKnapsack::val[i] = rnd(0, 20);
        }
        Code03_UnboundedKnapsack::m = items;
        Code03_UnboundedKnapsack::t = cap;
        long long a = Code03_UnboundedKnapsack::compute1();
        long long b = Code03_UnboundedKnapsack::compute2();
        long long c = brute03(items, cap);
        check(a == b && b == c, "Code03 iter=" + to_string(iter));
    }
    // 边界：t = 1e7，单件货物 cost=3 val=7
    {
        Code03_UnboundedKnapsack::m = 1;
        Code03_UnboundedKnapsack::cost[1] = 3;
        Code03_UnboundedKnapsack::val[1] = 7;
        Code03_UnboundedKnapsack::t = 10000000;
        long long got = Code03_UnboundedKnapsack::compute2();
        long long want = 7LL * (10000000 / 3);
        check(got == want, "Code03 boundary t=1e7 single item");
    }
    // 边界：m = 10000 种货物，t = 1000，compute1 与 compute2 交叉验证
    {
        int items = 10000, cap = 1000;
        for (int i = 1; i <= items; i++) {
            Code03_UnboundedKnapsack::cost[i] = rnd(1, 1000);
            Code03_UnboundedKnapsack::val[i] = rnd(1, 1000);
        }
        Code03_UnboundedKnapsack::m = items;
        Code03_UnboundedKnapsack::t = cap;
        check(Code03_UnboundedKnapsack::compute1() == Code03_UnboundedKnapsack::compute2(),
              "Code03 boundary m=10000 t=1000");
    }
    // 边界：t = 1e6、200 种货物（2e8 次内层循环），只跑空间压缩版，验证 long long 不溢出
    {
        int items = 200;
        for (int i = 1; i <= items; i++) {
            Code03_UnboundedKnapsack::cost[i] = rnd(1, 1000);
            Code03_UnboundedKnapsack::val[i] = rnd(1, 1000);
        }
        Code03_UnboundedKnapsack::m = items;
        Code03_UnboundedKnapsack::t = 1000000;
        long long got = Code03_UnboundedKnapsack::compute2();
        // 价值上限：容量 / 最小体积 * 最大价值，这里只要求非负且不超过该上界
        check(got >= 0 && got <= 1000000LL * 1000, "Code03 large t no overflow");
    }
}

// ------------------------------------------------------------------
// Code04：正则表达式匹配
// ------------------------------------------------------------------
static void genReps(char c, int k, const string& cur, vector<string>& out) {
    if ((int)cur.size() == k) {
        out.push_back(cur);
        return;
    }
    if (c == '.') {
        genReps(c, k, cur + 'a', out);
        genReps(c, k, cur + 'b', out);
    } else {
        genReps(c, k, cur + c, out);
    }
}

// 独立的语义暴力：把 p 展开成所有可能的字符串，看 s 在不在集合里
static void expand4(const string& p, int j, const string& cur, int maxLen, vector<string>& out) {
    if ((int)cur.size() > maxLen) return;
    if (j == (int)p.size()) {
        out.push_back(cur);
        return;
    }
    bool star = (j + 1 < (int)p.size() && p[j + 1] == '*');
    char c = p[j];
    if (!star) {
        if (c == '.') {
            expand4(p, j + 1, cur + 'a', maxLen, out);
            expand4(p, j + 1, cur + 'b', maxLen, out);
        } else {
            expand4(p, j + 1, cur + c, maxLen, out);
        }
    } else {
        for (int k = 0; k <= maxLen; k++) {
            vector<string> reps;
            genReps(c, k, "", reps);
            for (const string& r : reps) expand4(p, j + 2, cur + r, maxLen, out);
        }
    }
}

static bool brute04(const string& s, const string& p) {
    vector<string> all;
    expand4(p, 0, "", (int)s.size(), all);
    return find(all.begin(), all.end(), s) != all.end();
}

static string genPat4() {
    string p;
    int len = rnd(0, 3);
    for (int i = 0; i < len; i++) {
        char c = (rng() % 2) ? '.' : (char)('a' + rng() % 2);
        p += c;
        if (rng() % 2) p += '*';  // 只有字符后面才加 *，天然不会以 * 开头、不会出现 **
    }
    return p;
}

static void test04() {
    for (int iter = 0; iter < 4000; iter++) {
        int n = rnd(0, 3);
        string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % 2);
        string p = genPat4();
        bool b1 = Code04_RegularExpressionMatching::isMatch1(s, p);
        bool b2 = Code04_RegularExpressionMatching::isMatch2(s, p);
        bool b3 = Code04_RegularExpressionMatching::isMatch3(s, p);
        bool bf = brute04(s, p);
        check(b1 == bf && b2 == bf && b3 == bf,
              "Code04 s=" + s + " p=" + p);
    }
    // 边界：长串，记忆化 vs 严格 dp
    {
        string s;
        for (int i = 0; i < 500; i++) s += (char)('a' + rng() % 2);
        string p;
        for (int i = 0; i < 200; i++) {
            p += '.';
            if (i % 3) p += '*';
        }
        check(Code04_RegularExpressionMatching::isMatch2(s, p) == Code04_RegularExpressionMatching::isMatch3(s, p),
              "Code04 long string");
        check(Code04_RegularExpressionMatching::isMatch3("", "a*") == true, "Code04 empty s");
        check(Code04_RegularExpressionMatching::isMatch3("a", ".*") == true, "Code04 .*");
        check(Code04_RegularExpressionMatching::isMatch3("ab", ".*c") == false, "Code04 .*c");
    }
}

// ------------------------------------------------------------------
// Code05：通配符匹配（独立实现：经典双指针贪心）
// ------------------------------------------------------------------
static bool greedy05(const string& s, const string& p) {
    int i = 0, j = 0, star = -1, match = 0;
    while (i < (int)s.size()) {
        if (j < (int)p.size() && (p[j] == '?' || p[j] == s[i])) {
            i++;
            j++;
        } else if (j < (int)p.size() && p[j] == '*') {
            star = j++;
            match = i;
        } else if (star != -1) {
            j = star + 1;
            i = ++match;
        } else {
            return false;
        }
    }
    while (j < (int)p.size() && p[j] == '*') j++;
    return j == (int)p.size();
}

static string genPat5() {
    const char cs[] = {'a', 'b', '?', '*'};
    string p;
    int len = rnd(0, 4);
    for (int i = 0; i < len; i++) p += cs[rng() % 4];
    return p;
}

static void test05() {
    for (int iter = 0; iter < 4000; iter++) {
        int n = rnd(0, 4);
        string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % 2);
        string p = genPat5();
        bool b1 = Code05_WildcardMatching::isMatch1(s, p);
        bool b2 = Code05_WildcardMatching::isMatch2(s, p);
        bool b3 = Code05_WildcardMatching::isMatch3(s, p);
        bool bf = greedy05(s, p);
        check(b1 == bf && b2 == bf && b3 == bf, "Code05 s=" + s + " p=" + p);
    }
    // 边界：长串（LeetCode s <= 2000）
    {
        string s;
        for (int i = 0; i < 2000; i++) s += (char)('a' + rng() % 2);
        string p;
        for (int i = 0; i < 300; i++) {
            p += (rng() % 2) ? '?' : (char)('a' + rng() % 2);
            if (i % 2) p += '*';
        }
        check(Code05_WildcardMatching::isMatch2(s, p) == Code05_WildcardMatching::isMatch3(s, p),
              "Code05 long string");
        check(Code05_WildcardMatching::isMatch3(s, p) == greedy05(s, p), "Code05 long vs greedy");
        check(Code05_WildcardMatching::isMatch3("", "***") == true, "Code05 empty s");
        check(Code05_WildcardMatching::isMatch3("abc", "*") == true, "Code05 star all");
        check(Code05_WildcardMatching::isMatch3("abc", "a?c") == true, "Code05 ? middle");
    }
}

// ------------------------------------------------------------------
// Code06：购买足量干草
// ------------------------------------------------------------------
static int brute06(int idx, int need) {
    const int INF = INT_MAX;
    if (need <= 0) return 0;
    if (idx == 0) return INF;
    int best = brute06(idx - 1, need);
    int sub = brute06(idx, need - Code06_BuyingHayMinimumCost::val[idx]);
    if (sub < INF) best = min(best, Code06_BuyingHayMinimumCost::cost[idx] + sub);
    return best;
}

static void set06(int n, int h) {
    Code06_BuyingHayMinimumCost::n = n;
    Code06_BuyingHayMinimumCost::h = h;
}

static void test06() {
    for (int iter = 0; iter < 1500; iter++) {
        int n = rnd(1, 4);
        int h = rnd(1, 30);
        int maxv = 0;
        for (int i = 1; i <= n; i++) {
            Code06_BuyingHayMinimumCost::val[i] = rnd(1, 6);
            Code06_BuyingHayMinimumCost::cost[i] = rnd(1, 20);
            maxv = max(maxv, Code06_BuyingHayMinimumCost::val[i]);
        }
        set06(n, h);
        Code06_BuyingHayMinimumCost::maxv = maxv;
        Code06_BuyingHayMinimumCost::m = h + maxv;
        int a = Code06_BuyingHayMinimumCost::compute1();
        int b = Code06_BuyingHayMinimumCost::compute2();
        int c = brute06(n, h);
        check(a == b && b == c, "Code06 iter=" + to_string(iter));
    }
    // 边界：h = 50000，100 个公司，val=cost=1 -> 答案 50000
    {
        int n = 100, h = 50000;
        for (int i = 1; i <= n; i++) {
            Code06_BuyingHayMinimumCost::val[i] = 1;
            Code06_BuyingHayMinimumCost::cost[i] = 1;
        }
        set06(n, h);
        Code06_BuyingHayMinimumCost::maxv = 1;
        Code06_BuyingHayMinimumCost::m = h + 1;
        check(Code06_BuyingHayMinimumCost::compute2() == 50000, "Code06 h=50000 val=cost=1");
    }
    // 边界：h = 50000，val = cost = 5000 -> 买 10 次，答案 50000
    {
        int n = 100, h = 50000;
        for (int i = 1; i <= n; i++) {
            Code06_BuyingHayMinimumCost::val[i] = 5000;
            Code06_BuyingHayMinimumCost::cost[i] = 5000;
        }
        set06(n, h);
        Code06_BuyingHayMinimumCost::maxv = 5000;
        Code06_BuyingHayMinimumCost::m = h + 5000;
        check(Code06_BuyingHayMinimumCost::compute2() == 50000, "Code06 h=50000 val=cost=5000");
    }
    // 边界：随机大数据，compute1 与 compute2 交叉验证
    {
        int n = 100, h = 50000, maxv = 0;
        for (int i = 1; i <= n; i++) {
            Code06_BuyingHayMinimumCost::val[i] = rnd(1, 5000);
            Code06_BuyingHayMinimumCost::cost[i] = rnd(1, 5000);
            maxv = max(maxv, Code06_BuyingHayMinimumCost::val[i]);
        }
        set06(n, h);
        Code06_BuyingHayMinimumCost::maxv = maxv;
        Code06_BuyingHayMinimumCost::m = h + maxv;
        int a = Code06_BuyingHayMinimumCost::compute1();
        int b = Code06_BuyingHayMinimumCost::compute2();
        check(a == b && a < INT_MAX, "Code06 boundary random big");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    test01();
    cout << "Code01 PartitionedKnapsack ok\n";
    test02();
    cout << "Code02 MaximumValueOfKcoinsFromPiles ok\n";
    test03();
    cout << "Code03 UnboundedKnapsack ok\n";
    test04();
    cout << "Code04 RegularExpressionMatching ok\n";
    test05();
    cout << "Code05 WildcardMatching ok\n";
    test06();
    cout << "Code06 BuyingHayMinimumCost ok\n";

    cout << "all pass\n";
    return 0;
}