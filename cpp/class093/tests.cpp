// ============================================================
// 第 093 集【必备】贪心经典题目专题5  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_JumpGameII.cpp"
#include "Code02_MinimumTaps.cpp"
#include "Code03_StringTransforms.cpp"
#include "Code04_CrossRiver.cpp"
#include "Code05_SuperWashingMachines.cpp"

static mt19937 rng(20261211u);

static int rnd(int bound) {  // [0, bound)
    return (int)(rng() % (unsigned)bound);
}

static void fail(const string& msg) {
    cout << "FAILED: " << msg << "\n";
    exit(1);
}

// ------------------------------------------------------------
// 1. 跳跃游戏 II 的暴力：正向 dp，O(n^2)
// ------------------------------------------------------------
static int bruteJump(const vector<int>& a) {
    int n = (int)a.size();
    const int INF = 1e9;
    vector<int> d(n, INF);
    d[0] = 0;
    for (int i = 0; i < n; i++) {
        if (d[i] == INF) continue;
        for (int j = i + 1; j <= min(n - 1, i + a[i]); j++) {
            d[j] = min(d[j], d[i] + 1);
        }
    }
    return d[n - 1] == INF ? -1 : d[n - 1];
}

static void testJump() {
    // 样例 / 小边界
    {
        vector<int> a = {2, 3, 1, 1, 4};
        if (Code01_JumpGameII::jump(a) != 2) fail("jump sample 2");
        vector<int> b = {2, 3, 0, 1, 4};
        if (Code01_JumpGameII::jump(b) != 2) fail("jump sample 2b");
        vector<int> c = {0};
        if (Code01_JumpGameII::jump(c) != 0) fail("jump n=1");
    }
    // 随机对拍：a[i] >= 1 保证一定可达
    for (int t = 0; t < 3000; t++) {
        int n = rnd(60) + 1;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(5) + 1;
        int x = Code01_JumpGameII::jump(a), y = bruteJump(a);
        if (x != y) fail("jump random, n=" + to_string(n) + " got " + to_string(x) + " want " + to_string(y));
    }
    // 随机对拍：允许 0，暴力判断可达后再比
    for (int t = 0; t < 1000; t++) {
        int n = rnd(30) + 1;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(6);
        int y = bruteJump(a);
        if (y < 0) continue;
        if (Code01_JumpGameII::jump(a) != y) fail("jump random with zero");
    }
    // 最大边界
    {
        vector<int> a(10000, 1);
        if (Code01_JumpGameII::jump(a) != 9999) fail("jump n=10000 all 1");
    }
    {
        vector<int> a(10000, 0);
        a[0] = 10000;
        if (Code01_JumpGameII::jump(a) != 1) fail("jump n=10000 one big jump");
    }
    cout << "[1] JumpGameII ok\n";
}

// ------------------------------------------------------------
// 2. 灌溉花园的暴力：枚举水龙头子集（n <= 7）
// ------------------------------------------------------------
static int bruteTaps(int n, const vector<int>& r) {
    int taps = n + 1;
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << taps); mask++) {
        int cnt = __builtin_popcount((unsigned)mask);
        if (cnt >= best) continue;
        vector<pair<int, int>> segs;
        for (int i = 0; i <= n; i++) {
            if (mask >> i & 1) segs.push_back({max(0, i - r[i]), min(n, i + r[i])});
        }
        sort(segs.begin(), segs.end());
        int pos = 0;
        bool ok = true;
        for (auto& s : segs) {
            if (s.first > pos) {
                ok = false;
                break;
            }
            pos = max(pos, s.second);
        }
        if (ok && pos >= n) best = cnt;
    }
    return best == INT_MAX ? -1 : best;
}

static void testTaps() {
    // 样例
    {
        vector<int> r = {3, 4, 1, 1, 0, 0};
        if (Code02_MinimumTaps::minTaps(5, r) != 1) fail("taps sample 1");
    }
    {
        vector<int> r = {0, 0, 0, 0};
        if (Code02_MinimumTaps::minTaps(3, r) != -1) fail("taps sample -1");
    }
    // 随机对拍
    for (int t = 0; t < 4000; t++) {
        int n = rnd(7) + 1;
        vector<int> r(n + 1);
        for (int i = 0; i <= n; i++) r[i] = rnd(4);
        int x = Code02_MinimumTaps::minTaps(n, r), y = bruteTaps(n, r);
        if (x != y) fail("taps random, n=" + to_string(n) + " got " + to_string(x) + " want " + to_string(y));
    }
    // 最大边界：n=10000，每个水龙头半径 1 -> 需要 5000 个（1,3,5,...）
    {
        int n = 10000;
        vector<int> r(n + 1, 1);
        if (Code02_MinimumTaps::minTaps(n, r) != 5000) fail("taps n=10000 r=1");
    }
    // 一个水龙头罩住整个花园
    {
        int n = 10000;
        vector<int> r(n + 1, 0);
        r[0] = n;
        if (Code02_MinimumTaps::minTaps(n, r) != 1) fail("taps n=10000 one tap");
    }
    // 全 0，只有点 0，覆盖不到 n
    {
        int n = 10000;
        vector<int> r(n + 1, 0);
        if (Code02_MinimumTaps::minTaps(n, r) != -1) fail("taps n=10000 all zero");
    }
    // n = 0（花园长度为 0）
    {
        vector<int> r = {0};
        if (Code02_MinimumTaps::minTaps(0, r) != 0) fail("taps n=0");
    }
    cout << "[2] MinimumTaps ok\n";
}

// ------------------------------------------------------------
// 3. 字符串转化的暴力：BFS 枚举所有可达串（字母表限制在 a/b/c）
// ------------------------------------------------------------
static bool bruteConvert(const string& s, const string& t) {
    set<string> seen;
    queue<string> q;
    seen.insert(s);
    q.push(s);
    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        if (cur == t) return true;
        // 字母表留一个空位（a/b/c/d），模拟题目里 26 个字母至少有一个可当中转
        bool present[4] = {false, false, false, false};
        for (char c : cur) present[c - 'a'] = true;
        for (int x = 0; x < 4; x++) {
            if (!present[x]) continue;
            for (int y = 0; y < 4; y++) {
                if (x == y) continue;
                string nxt = cur;
                for (char& c : nxt) {
                    if (c - 'a' == x) c = (char)('a' + y);
                }
                if (seen.insert(nxt).second) q.push(nxt);
            }
        }
    }
    return false;
}

static void testConvert() {
    // LeetCode 样例
    if (!Code03_StringTransforms::canConvert("aabcc", "ccdee")) fail("convert sample true");
    if (Code03_StringTransforms::canConvert("leetcode", "codeleet")) fail("convert sample false");
    if (!Code03_StringTransforms::canConvert("abc", "abc")) fail("convert identity");
    // str2 用满 26 种字母 -> 一定 false（没有中转字母）
    {
        string s1, s2;
        for (int i = 0; i < 26; i++) {
            s1.push_back((char)('a' + i));
            s2.push_back((char)('a' + i));
        }
        // 改成不等，且 str2 仍是 26 种
        s1[0] = 'b';
        if (Code03_StringTransforms::canConvert(s1, s2)) fail("convert 26 kinds");
    }
    // 随机对拍（字母表 a/b/c，长度 1~4）
    for (int t = 0; t < 4000; t++) {
        int len = rnd(4) + 1;
        string s1(len, 'a'), s2(len, 'a');
        for (int i = 0; i < len; i++) {
            s1[i] = (char)('a' + rnd(3));
            s2[i] = (char)('a' + rnd(3));
        }
        bool x = Code03_StringTransforms::canConvert(s1, s2);
        bool y = bruteConvert(s1, s2);
        if (x != y) fail("convert random, s1=" + s1 + " s2=" + s2 + " got " + (x ? "true" : "false"));
    }
    // 最大长度边界：10000
    {
        string s1(10000, 'a'), s2;
        for (int i = 0; i < 10000; i++) s2.push_back((char)('a' + i % 2));
        if (Code03_StringTransforms::canConvert(s1, s2)) fail("convert 10000 inconsistent");
    }
    {
        string s1, s2;
        for (int i = 0; i < 10000; i++) {
            s1.push_back((char)('a' + i % 2));  // a/b 交替
            s2.push_back((char)('c' + i % 2));  // c/d 交替
        }
        if (!Code03_StringTransforms::canConvert(s1, s2)) fail("convert 10000 consistent");
    }
    {
        string s1(10000, 'a'), s2(10000, 'a');
        if (!Code03_StringTransforms::canConvert(s1, s2)) fail("convert 10000 identity");
    }
    cout << "[3] StringTransforms ok\n";
}

// ------------------------------------------------------------
// 4. 过河问题的暴力：Dijkstra 搜索 (西岸集合, 船位置)
// ------------------------------------------------------------
static long long bruteCross(const vector<long long>& t) {
    int n = (int)t.size();
    int full = (1 << n) - 1;
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> dist(1 << n, vector<long long>(2, INF));
    typedef pair<long long, int> Node;  // (cost, state = mask*2 + side)
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    dist[full][0] = 0;
    pq.push({0, full * 2 + 0});
    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        long long d = cur.first;
        int mask = cur.second / 2, side = cur.second % 2;
        if (d != dist[mask][side]) continue;
        if (mask == 0 && side == 1) return d;
        vector<int> who;
        if (side == 0) {
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) who.push_back(i);
            }
        } else {
            for (int i = 0; i < n; i++) {
                if (!(mask >> i & 1)) who.push_back(i);
            }
        }
        int m = (int)who.size();
        for (int a = 0; a < m; a++) {
            // 一个人划
            int nmask = side == 0 ? (mask ^ (1 << who[a])) : (mask | (1 << who[a]));
            long long nd = d + t[who[a]];
            if (nd < dist[nmask][1 - side]) {
                dist[nmask][1 - side] = nd;
                pq.push({nd, nmask * 2 + (1 - side)});
            }
            // 两个人划
            for (int b = a + 1; b < m; b++) {
                nmask = side == 0 ? (mask ^ (1 << who[a]) ^ (1 << who[b]))
                                  : (mask | (1 << who[a]) | (1 << who[b]));
                nd = d + max(t[who[a]], t[who[b]]);
                if (nd < dist[nmask][1 - side]) {
                    dist[nmask][1 - side] = nd;
                    pq.push({nd, nmask * 2 + (1 - side)});
                }
            }
        }
    }
    return -1;
}

static void testCrossRiver() {
    // 小数据样例
    {
        Code04_CrossRiver::n = 1;
        Code04_CrossRiver::nums[0] = 5;
        if (Code04_CrossRiver::minCost() != 5) fail("cross n=1");
    }
    {
        Code04_CrossRiver::n = 2;
        Code04_CrossRiver::nums[0] = 1;
        Code04_CrossRiver::nums[1] = 2;
        if (Code04_CrossRiver::minCost() != 2) fail("cross n=2");
    }
    {
        Code04_CrossRiver::n = 3;
        Code04_CrossRiver::nums[0] = 1;
        Code04_CrossRiver::nums[1] = 2;
        Code04_CrossRiver::nums[2] = 3;
        if (Code04_CrossRiver::minCost() != 6) fail("cross n=3");
    }
    {
        Code04_CrossRiver::n = 4;
        Code04_CrossRiver::nums[0] = 1;
        Code04_CrossRiver::nums[1] = 2;
        Code04_CrossRiver::nums[2] = 3;
        Code04_CrossRiver::nums[3] = 4;
        if (Code04_CrossRiver::minCost() != 11) fail("cross n=4");
    }
    // 随机对拍 n = 1..8
    for (int t = 0; t < 1500; t++) {
        int n = rnd(8) + 1;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(20) + 1;
        Code04_CrossRiver::n = n;
        for (int i = 0; i < n; i++) Code04_CrossRiver::nums[i] = a[i];
        long long x = Code04_CrossRiver::minCost();
        long long y = bruteCross(a);
        if (x != y) fail("cross random n=" + to_string(n) + " got " + to_string(x) + " want " + to_string(y));
    }
    // 最大边界：n=100000，每人 1e7，答案 (2n-3)*1e7 = 1999970000000
    {
        int n = 100000;
        Code04_CrossRiver::n = n;
        for (int i = 0; i < n; i++) Code04_CrossRiver::nums[i] = 10000000LL;
        long long x = Code04_CrossRiver::minCost();
        long long want = (2LL * n - 3) * 10000000LL;
        if (x != want) fail("cross n=100000 got " + to_string(x) + " want " + to_string(want));
    }
    // 最大边界 2：2 个人交替大小值，检验两种策略取 min
    {
        int n = 100000;
        Code04_CrossRiver::n = n;
        for (int i = 0; i < n; i++) Code04_CrossRiver::nums[i] = (i % 2 == 0) ? 1 : 10000000LL;
        long long x = Code04_CrossRiver::minCost();
        if (x <= 0) fail("cross n=100000 mixed");
    }
    cout << "[4] CrossRiver ok\n";
}

// ------------------------------------------------------------
// 5. 超级洗衣机：暴力 BFS（n <= 5，值 <= 3）
// ------------------------------------------------------------
static int bruteWash(const vector<int>& a0) {
    int n = (int)a0.size();
    int sum = 0;
    for (int v : a0) sum += v;
    if (sum % n != 0) return -1;
    int avg = sum / n;
    auto encode = [](const vector<int>& v) {
        string s;
        for (int x : v) s.push_back((char)x);
        return s;
    };
    string goal(n, (char)avg);
    string start = encode(a0);
    if (start == goal) return 0;
    map<string, int> dist;
    queue<string> q;
    dist[start] = 0;
    q.push(start);
    int total = 1;
    for (int i = 0; i < n; i++) total *= 3;
    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        int d = dist[cur];
        vector<int> v(cur.begin(), cur.end());
        for (int code = 0; code < total; code++) {
            int c = code;
            vector<int> send(n, 0);
            bool ok = true;
            for (int i = 0; i < n; i++) {
                int op = c % 3;
                c /= 3;
                if (op == 1) {  // 送给左边
                    if (i == 0 || v[i] == 0) { ok = false; break; }
                    send[i] = -1;
                } else if (op == 2) {  // 送给右边
                    if (i == n - 1 || v[i] == 0) { ok = false; break; }
                    send[i] = 1;
                }
            }
            if (!ok) continue;
            // nxt[i] = v[i] - 自己送出的 + 邻居送给自己的
            vector<int> nxt = v;
            for (int i = 0; i < n; i++) {
                if (send[i] == -1) {
                    nxt[i]--;
                    nxt[i - 1]++;
                } else if (send[i] == 1) {
                    nxt[i]--;
                    nxt[i + 1]++;
                }
            }
            string ns = encode(nxt);
            if (dist.count(ns)) continue;
            dist[ns] = d + 1;
            if (ns == goal) return d + 1;
            q.push(ns);
        }
    }
    return -1;
}

// 独立公式：答案 = max(切分处前缀失衡的绝对值, 单台机器的盈余额)
static long long formulaWash(const vector<int>& a) {
    int n = (int)a.size();
    long long sum = 0;
    for (int v : a) sum += v;
    if (sum % n != 0) return -1;
    long long avg = sum / n;
    long long pre = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        pre += a[i] - avg;
        ans = max(ans, llabs(pre));
        ans = max(ans, (long long)a[i] - avg);
    }
    return ans;
}

static void testWash() {
    {
        vector<int> a = {1, 0, 5};
        if (Code05_SuperWashingMachines::findMinMoves(a) != 3) fail("wash sample 3");
        vector<int> b = {0, 3, 0};
        if (Code05_SuperWashingMachines::findMinMoves(b) != 2) fail("wash sample 2");
        vector<int> c = {0, 2, 0};
        if (Code05_SuperWashingMachines::findMinMoves(c) != -1) fail("wash sample -1");
        vector<int> d = {7};
        if (Code05_SuperWashingMachines::findMinMoves(d) != 0) fail("wash n=1");
    }
    // 随机对拍
    for (int t = 0; t < 600; t++) {
        int n = rnd(5) + 1;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(4);
        int x = Code05_SuperWashingMachines::findMinMoves(a);
        int y = bruteWash(a);
        if (x != y) {
            string s;
            for (int v : a) s += to_string(v) + " ";
            fail("wash random [" + s + "] got " + to_string(x) + " want " + to_string(y));
        }
    }
    // 最大边界 1：10000 台全相等
    {
        vector<int> a(10000, 100000);
        if (Code05_SuperWashingMachines::findMinMoves(a) != 0) fail("wash 10000 equal");
    }
    // 最大边界 2：10000 台随机，与独立公式交叉验证
    for (int t = 0; t < 20; t++) {
        int n = 10000;
        vector<int> a(n);
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            a[i] = rnd(100001);
            sum += a[i];
        }
        // 把差额补到最后一台，保证 sum % n == 0
        int rem = (int)(sum % n);
        if (rem != 0) {
            if (a[n - 1] >= rem) {
                a[n - 1] -= rem;
            } else {
                a[n - 1] += n - rem;
            }
        }
        int x = Code05_SuperWashingMachines::findMinMoves(a);
        long long y = formulaWash(a);
        if (x != y) fail("wash 10000 random got " + to_string(x) + " want " + to_string(y));
    }
    cout << "[5] SuperWashingMachines ok\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    testJump();
    testTaps();
    testConvert();
    testCrossRiver();
    testWash();
    cout << "all pass\n";
    return 0;
}