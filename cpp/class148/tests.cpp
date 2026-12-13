// ============================================================
// 第 148 集 tests.cpp —— AVL 有序表 + 重建队列 对拍/边界测试
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_AVL1.cpp"
#include "Code01_AVL2.cpp"
#include "Code02_ReconstructionQueue.cpp"
#include "FollowUp1.cpp"
#include "FollowUp2.cpp"

#include <random>
#include <functional>

static int failCount = 0;

static void check(bool cond, const string& what) {
    if (!cond) {
        failCount++;
        cout << "[FAIL] " << what << '\n';
    }
}

// ---------- 值域 [0,4095] 的树状数组参考实现 ----------
struct RefBIT {
    static const int N = 4096;
    int bit[N + 1];
    int tot = 0;
    void reset() { memset(bit, 0, sizeof(bit)); tot = 0; }
    void addv(int v, int d) {
        for (int i = v + 1; i <= N; i += i & -i) bit[i] += d;
        tot += d;
    }
    int sum(int v) const {  // 值 <= v 的个数
        int s = 0;
        for (int i = v + 1; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    int kth(int k) const {  // 第 k 小(1-indexed)
        int pos = 0;
        for (int step = N; step; step >>= 1) {
            int nxt = pos + step;
            if (nxt <= N && bit[nxt] < k) {
                pos = nxt;
                k -= bit[nxt];
            }
        }
        return pos;  // 内部下标 pos+1 对应数值 pos
    }
    int pre(int v) const {  // 小于 v 的最大值
        int c = sum(v - 1);
        return c > 0 ? kth(c) : INT_MIN;
    }
    int post(int v) const {  // 大于 v 的最小值
        int c = sum(v);
        return c < tot ? kth(c + 1) : INT_MAX;
    }
};

// AVL 在 n 个节点时允许的最大高度（最小节点数递推 N(h)=N(h-1)+N(h-2)+1）
static int maxAvlHeight(int n) {
    if (n <= 0) return 0;
    int a = 1, b = 2, h = 1;
    while (b <= n) { int c = a + b + 1; a = b; b = c; h++; }
    return h;
}

struct Ops {
    string name;
    function<void(int)> add;
    function<void(int)> rem;
    function<int(int)> rank;
    function<int(int)> kth;
    function<int(int)> pre;
    function<int(int)> post;
    function<int()> total;
    function<int()> height;
    function<void()> clear;
};

// 随机对拍：单次操作结果 + 数据结构规模 + AVL 高度上界 + 全量第 k 小扫描
static void stress(const Ops& ops, int iterations, unsigned seed) {
    ops.clear();
    RefBIT ref;
    ref.reset();
    mt19937 rng(seed);
    for (int it = 0; it < iterations; it++) {
        int tot = ref.tot;
        int v = (int)(rng() % 4096);
        int kind;
        if (tot == 0) kind = 0;
        else kind = (int)(rng() % 6);
        if (kind == 0) {
            ops.add(v);
            ref.addv(v, 1);
        } else if (kind == 1) {
            ops.rem(v);
            int c = ref.sum(v) - ref.sum(v - 1);
            if (c > 0) ref.addv(v, -1);
        } else if (kind == 2) {
            check(ops.rank(v) == ref.sum(v - 1) + 1, ops.name + " rank v=" + to_string(v));
        } else if (kind == 3) {
            int k = (int)(rng() % tot) + 1;
            check(ops.kth(k) == ref.kth(k), ops.name + " kth k=" + to_string(k));
        } else if (kind == 4) {
            check(ops.pre(v) == ref.pre(v), ops.name + " pre v=" + to_string(v));
        } else {
            check(ops.post(v) == ref.post(v), ops.name + " post v=" + to_string(v));
        }
        if (failCount > 20) return;
        check(ops.total() == ref.tot, ops.name + " total it=" + to_string(it));
    }
    // 结构自检：全量第 k 小必须与参考一致，高度必须满足 AVL 上界
    for (int k = 1; k <= ref.tot; k++) {
        check(ops.kth(k) == ref.kth(k), ops.name + " full-sweep kth k=" + to_string(k));
        if (failCount > 40) return;
    }
    check(ops.height() <= maxAvlHeight(max(ref.tot, 1)), ops.name + " avl height " + to_string(ops.height()));
    // 删除所有元素后必须回收成空树
    for (int v = 0; v < 4096; v++) {
        int c = ref.sum(v) - ref.sum(v - 1);
        for (int j = 0; j < c; j++) ops.rem(v);
    }
    ref.reset();
    check(ops.total() == 0, ops.name + " empty-after-clear-all");
    check(ops.rank(0) == 1, ops.name + " empty rank");
    ops.clear();
}

static Ops opsAVL1() {
    return Ops{"AVL1",
               [](int x) { Code01_AVL1::add(x); },
               [](int x) { Code01_AVL1::remove(x); },
               [](int x) { return Code01_AVL1::rank(x); },
               [](int k) { return Code01_AVL1::index(k); },
               [](int x) { return Code01_AVL1::pre(x); },
               [](int x) { return Code01_AVL1::post(x); },
               []() { return Code01_AVL1::size[Code01_AVL1::head]; },
               []() { return Code01_AVL1::height[Code01_AVL1::head]; },
               []() { Code01_AVL1::clear(); }};
}

static Ops opsAVL2() {
    return Ops{"AVL2",
               [](int x) { Code01_AVL2::add(x); },
               [](int x) { Code01_AVL2::remove(x); },
               [](int x) { return Code01_AVL2::getRank(x); },
               [](int k) { return Code01_AVL2::index(k); },
               [](int x) { return Code01_AVL2::pre(x); },
               [](int x) { return Code01_AVL2::post(x); },
               []() { return Code01_AVL2::siz[Code01_AVL2::head]; },
               []() { return Code01_AVL2::height[Code01_AVL2::head]; },
               []() { Code01_AVL2::clear(); }};
}

static Ops opsFollowUp1() {
    return Ops{"FollowUp1",
               [](int x) { FollowUp1::add(x); },
               [](int x) { FollowUp1::remove(x); },
               [](int x) { return FollowUp1::rank(x); },
               [](int k) { return FollowUp1::index(k); },
               [](int x) { return FollowUp1::pre(x); },
               [](int x) { return FollowUp1::post(x); },
               []() { return FollowUp1::size[FollowUp1::head]; },
               []() { return FollowUp1::height[FollowUp1::head]; },
               []() { FollowUp1::clear(); }};
}

static Ops opsFollowUp2() {
    return Ops{"FollowUp2",
               [](int x) { FollowUp2::add(x); },
               [](int x) { FollowUp2::remove(x); },
               [](int x) { return FollowUp2::getRank(x); },
               [](int k) { return FollowUp2::index(k); },
               [](int x) { return FollowUp2::pre(x); },
               [](int x) { return FollowUp2::post(x); },
               []() { return FollowUp2::siz[FollowUp2::head]; },
               []() { return FollowUp2::height[FollowUp2::head]; },
               []() { FollowUp2::clear(); }};
}

// ---------- 手算小样例（去重 / 重复词频 / 边界返回值） ----------
static void fixedCases(const Ops& ops) {
    ops.clear();
    for (int v = -2; v <= 2; v++) {
        ops.add(v);
        ops.add(v);  // 每个数两个词频
    }
    check(ops.total() == 10, ops.name + " fixed total");
    check(ops.rank(-3) == 1, ops.name + " fixed rank lower");
    check(ops.rank(-2) == 1, ops.name + " fixed rank -2");
    check(ops.rank(-1) == 3, ops.name + " fixed rank -1");
    check(ops.rank(0) == 5, ops.name + " fixed rank 0");
    check(ops.rank(2) == 9, ops.name + " fixed rank 2");
    check(ops.rank(3) == 11, ops.name + " fixed rank 3");
    for (int k = 1; k <= 10; k++) {
        int expect = -2 + (k - 1) / 2;
        check(ops.kth(k) == expect, ops.name + " fixed kth k=" + to_string(k));
    }
    check(ops.pre(-2) == INT_MIN, ops.name + " fixed pre min");
    check(ops.pre(0) == -1, ops.name + " fixed pre 0");
    check(ops.pre(3) == 2, ops.name + " fixed pre 3");
    check(ops.post(2) == INT_MAX, ops.name + " fixed post max");
    check(ops.post(0) == 1, ops.name + " fixed post 0");
    check(ops.post(-3) == -2, ops.name + " fixed post -3");
    // 删除不存在的数不能改变结构
    ops.rem(100);
    check(ops.total() == 10, ops.name + " fixed rem-absent");
    // 逐个删空，检查排名与规模同步掉
    int left = 10;
    for (int round = 0; round < 2; round++) {
        for (int v = -2; v <= 2; v++) {
            ops.rem(v);
            left--;
            check(ops.total() == left, ops.name + " fixed del total v=" + to_string(v));
        }
    }
    check(ops.total() == 0, ops.name + " fixed empty");
    check(ops.pre(0) == INT_MIN && ops.post(0) == INT_MAX, ops.name + " fixed empty pre/post");
    ops.clear();
}

// ---------- 最大规模 + 极端值域 ----------
static void boundaryAVL1() {
    Code01_AVL1::clear();
    const int n = 100000;  // 操作次数上限 10^5
    for (int i = 1; i <= n; i++) Code01_AVL1::add(i);
    check(Code01_AVL1::size[Code01_AVL1::head] == n, "AVL1 boundary size");
    check(Code01_AVL1::height[Code01_AVL1::head] <= maxAvlHeight(n), "AVL1 boundary height");
    check(Code01_AVL1::rank(1) == 1, "AVL1 boundary rank1");
    check(Code01_AVL1::rank(100000) == 100000, "AVL1 boundary rank max");
    check(Code01_AVL1::index(1) == 1 && Code01_AVL1::index(n) == n, "AVL1 boundary kth");
    check(Code01_AVL1::pre(1) == INT_MIN, "AVL1 boundary pre min");
    check(Code01_AVL1::post(n) == INT_MAX, "AVL1 boundary post max");
    for (int i = 1; i <= n; i++) Code01_AVL1::remove(i);
    check(Code01_AVL1::head == 0, "AVL1 boundary empty");
    Code01_AVL1::clear();

    // 题面值域边界 -10^7 / +10^7
    Code01_AVL1::add(-10000000);
    Code01_AVL1::add(0);
    Code01_AVL1::add(10000000);
    check(Code01_AVL1::pre(-10000000) == INT_MIN, "AVL1 range pre min");
    check(Code01_AVL1::post(10000000) == INT_MAX, "AVL1 range post max");
    check(Code01_AVL1::rank(-10000000) == 1, "AVL1 range rank");
    check(Code01_AVL1::index(3) == 10000000, "AVL1 range kth");
    check(Code01_AVL1::pre(10000000) == 0, "AVL1 range pre");
    check(Code01_AVL1::post(0) == 10000000, "AVL1 range post");
    Code01_AVL1::clear();
}

static void boundaryFollowUp() {
    // FollowUp1 / FollowUp2 的 MAXN = 2000001，跑 2*10^5 次插入再全删
    FollowUp1::clear();
    const int n = 200000;
    for (int i = n; i >= 1; i--) FollowUp1::add(i);  // 逆序插入，逼近最坏
    check(FollowUp1::size[FollowUp1::head] == n, "FollowUp1 boundary size");
    check(FollowUp1::height[FollowUp1::head] <= maxAvlHeight(n), "FollowUp1 boundary height");
    check(FollowUp1::rank(n) == n && FollowUp1::index(n) == n, "FollowUp1 boundary query");
    for (int i = 1; i <= n; i++) FollowUp1::remove(i);
    check(FollowUp1::head == 0, "FollowUp1 boundary empty");
    FollowUp1::clear();

    FollowUp2::clear();
    for (int i = n; i >= 1; i--) FollowUp2::add(i);
    check(FollowUp2::siz[FollowUp2::head] == n, "FollowUp2 boundary size");
    check(FollowUp2::height[FollowUp2::head] <= maxAvlHeight(n), "FollowUp2 boundary height");
    check(FollowUp2::getRank(n) == n && FollowUp2::index(n) == n, "FollowUp2 boundary query");
    for (int i = 1; i <= n; i++) FollowUp2::remove(i);
    check(FollowUp2::head == 0, "FollowUp2 boundary empty");
    FollowUp2::clear();

    // 两个独立转写的版本对拍（强制在线前 n 个数的插入 + 随机查询）
    FollowUp1::clear();
    FollowUp2::clear();
    mt19937 rng(777);
    for (int i = 0; i < 100000; i++) {
        int v = (int)(rng() % 20000001) - 10000000;
        FollowUp1::add(v);
        FollowUp2::add(v);
    }
    check(FollowUp1::size[FollowUp1::head] == FollowUp2::siz[FollowUp2::head], "cross size");
    for (int i = 0; i < 20000; i++) {
        int v = (int)(rng() % 20000001) - 10000000;
        check(FollowUp1::rank(v) == FollowUp2::getRank(v), "cross rank");
        check(FollowUp1::pre(v) == FollowUp2::pre(v), "cross pre");
        check(FollowUp1::post(v) == FollowUp2::post(v), "cross post");
    }
    int tot = FollowUp1::size[FollowUp1::head];
    for (int i = 0; i < 5000; i++) {
        int k = (int)(rng() % tot) + 1;
        check(FollowUp1::index(k) == FollowUp2::index(k), "cross kth");
    }
    FollowUp1::clear();
    FollowUp2::clear();
}

// ---------- 重建队列 ----------
static void showVec(const vector<vector<int>>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        cout << "[" << v[i][0] << "," << v[i][1] << "]";
        if (i + 1 < v.size()) cout << ",";
    }
    cout << "]";
}

// 检查 out 是否为 in 的一种排列，且每个人左边身高 >= 自己的人正好 b 个
static bool validQueue(const vector<vector<int>>& in, const vector<vector<int>>& out) {
    if (in.size() != out.size()) return false;
    multiset<pair<int, int>> a, b;
    for (const auto& p : in) a.insert({p[0], p[1]});
    for (const auto& p : out) b.insert({p[0], p[1]});
    if (a != b) return false;
    for (size_t i = 0; i < out.size(); i++) {
        int cnt = 0;
        for (size_t j = 0; j < i; j++) {
            if (out[j][0] >= out[i][0]) cnt++;
        }
        if (cnt != out[i][1]) return false;
    }
    return true;
}

static void testQueue() {
    // LeetCode 官方样例
    vector<vector<int>> p1 = {{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}};
    vector<vector<int>> e1 = {{5, 0}, {7, 0}, {5, 2}, {6, 1}, {4, 4}, {7, 1}};
    auto r1 = Code02_ReconstructionQueue::reconstructQueue(p1);
    check(r1 == e1, "queue sample 1");
    check(validQueue({{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}}, r1), "queue sample 1 valid");

    vector<vector<int>> p2 = {{6, 0}, {5, 0}, {4, 0}, {3, 2}, {2, 2}, {1, 4}};
    vector<vector<int>> e2 = {{4, 0}, {5, 0}, {2, 2}, {3, 2}, {1, 4}, {6, 0}};
    auto r2 = Code02_ReconstructionQueue::reconstructQueue(p2);
    check(r2 == e2, "queue sample 2");

    // 单人 / 同身高
    vector<vector<int>> p3 = {{5, 0}};
    auto r3 = Code02_ReconstructionQueue::reconstructQueue(p3);
    check(r3 == vector<vector<int>>{{5, 0}}, "queue single");

    vector<vector<int>> p4 = {{5, 0}, {5, 1}, {5, 2}, {5, 3}};
    auto r4 = Code02_ReconstructionQueue::reconstructQueue(p4);
    check(validQueue({{5, 0}, {5, 1}, {5, 2}, {5, 3}}, r4), "queue same height");

    // 随机：先随机造一个「答案排列」，再反推出每人的 b，必然存在解
    mt19937 rng(2024);
    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 40) + 1;
        int maxH = (int)(rng() % 6) + 1;
        vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = (int)(rng() % maxH) + 1;
        // 随机打乱作为答案排列
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        shuffle(ord.begin(), ord.end(), rng);
        vector<int> ansH(n);
        for (int i = 0; i < n; i++) ansH[i] = h[ord[i]];
        vector<vector<int>> in;
        for (int i = 0; i < n; i++) {
            int b = 0;
            for (int j = 0; j < i; j++) if (ansH[j] >= ansH[i]) b++;
            in.push_back({ansH[i], b});
        }
        shuffle(in.begin(), in.end(), rng);
        auto orig = in;
        auto out = Code02_ReconstructionQueue::reconstructQueue(in);
        if (!validQueue(orig, out)) {
            failCount++;
            cout << "[FAIL] queue random iter=" << iter << " n=" << n << " in=";
            showVec(orig);
            cout << " out=";
            showVec(out);
            cout << '\n';
            if (failCount > 40) return;
        }
    }

    // 最大规模 n = 2000（LeetCode 上限），身高大量重复
    {
        int n = 2000;
        mt19937 r(9);
        vector<int> ansH(n);
        for (int i = 0; i < n; i++) ansH[i] = (int)(r() % 50);
        vector<vector<int>> in;
        for (int i = 0; i < n; i++) {
            int b = 0;
            for (int j = 0; j < i; j++) if (ansH[j] >= ansH[i]) b++;
            in.push_back({ansH[i], b});
        }
        shuffle(in.begin(), in.end(), r);
        auto orig = in;
        auto out = Code02_ReconstructionQueue::reconstructQueue(in);
        check(validQueue(orig, out), "queue n=2000");
        check(out.size() == (size_t)n, "queue n=2000 size");
    }

    // 严格递减 + b 全 0 的极端（升序和降序都合法，只校验约束）
    {
        vector<vector<int>> in;
        for (int i = 0; i < 500; i++) in.push_back({500 - i, 0});
        auto orig = in;
        auto out = Code02_ReconstructionQueue::reconstructQueue(in);
        check(validQueue(orig, out), "queue decreasing");
        check(out.size() == 500, "queue decreasing size");
        for (int i = 1; i < (int)out.size(); i++) {
            check(out[i][0] != out[i - 1][0], "queue decreasing distinct");
        }
    }
}

int main() {
    fixedCases(opsAVL1());
    fixedCases(opsAVL2());
    fixedCases(opsFollowUp1());
    fixedCases(opsFollowUp2());

    stress(opsAVL1(), 30000, 1u);
    stress(opsAVL2(), 30000, 2u);
    stress(opsFollowUp1(), 30000, 3u);
    stress(opsFollowUp2(), 30000, 4u);

    boundaryAVL1();
    boundaryFollowUp();
    testQueue();

    if (failCount == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed: " << failCount << '\n';
    return 1;
}