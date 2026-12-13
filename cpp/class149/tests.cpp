// ============================================================
// 第 149 集【扩展】有序表专题2-跳表  ·  tests.cpp
//   #define NO_MAIN 后 include 本集两个实现（SkipList1 / SkipList2）
// 检查内容：
//   1. 空表边界：rank / pre / post
//   2. 单元素、重复元素、删空再插入
//   3. 小数据随机对拍：两份跳表 vs std::multiset 暴力
//   4. 重复值密集：count > 1 的增删（只删一个）与词频维护
//   5. 大规模 10^5 次操作：两份跳表 vs 树状数组（排名/第 k 小/前驱后继）
//   6. 10^5 次全插入去重数据：MAXN 的 off-by-one 回归
//   7. 内部不变量：底层 len[i][1] == count[next[i][1]]，链上键严格递增，
//      底层 len 之和 == 元素总个数
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "SkipList1.cpp"
#include "SkipList2.cpp"

#include <random>

struct Op {
    int op;
    int x;
};

// ---------------- 两份跳表的统一调用壳 ----------------
struct R1 {
    static void reset() {
        SkipList1::clear();
        SkipList1::build();
    }
    static void add(int x) { SkipList1::add(x); }
    static void remove(int x) { SkipList1::remove(x); }
    static int rank(int x) { return SkipList1::rank(x); }
    static int index(int x) { return SkipList1::index(x); }
    static int pre(int x) { return SkipList1::pre(x); }
    static int post(int x) { return SkipList1::post(x); }
};

struct R2 {
    static void reset() {
        SkipList2::clear();
        SkipList2::build();
    }
    static void add(int x) { SkipList2::add(x); }
    static void remove(int x) { SkipList2::remove(x); }
    static int rank(int x) { return SkipList2::getRank(x); }
    static int index(int x) { return SkipList2::index(x); }
    static int pre(int x) { return SkipList2::pre(x); }
    static int post(int x) { return SkipList2::post(x); }
};

template <class R>
static vector<int> runOps(const vector<Op>& ops) {
    R::reset();
    vector<int> ans;
    for (const Op& o : ops) {
        if (o.op == 1) {
            R::add(o.x);
        } else if (o.op == 2) {
            R::remove(o.x);
        } else if (o.op == 3) {
            ans.push_back(R::rank(o.x));
        } else if (o.op == 4) {
            ans.push_back(R::index(o.x));
        } else if (o.op == 5) {
            ans.push_back(R::pre(o.x));
        } else {
            ans.push_back(R::post(o.x));
        }
    }
    return ans;
}

// ---------------- 暴力：multiset ----------------
struct Brute {
    multiset<int> s;
    void add(int x) { s.insert(x); }
    void remove(int x) {
        auto it = s.find(x);
        if (it != s.end()) s.erase(it);
    }
    int rank(int x) { return (int)distance(s.begin(), s.lower_bound(x)) + 1; }
    int index(int k) {
        auto it = s.begin();
        advance(it, k - 1);
        return *it;
    }
    int pre(int x) {
        auto it = s.lower_bound(x);
        if (it == s.begin()) return INT_MIN;
        return *prev(it);
    }
    int post(int x) {
        auto it = s.upper_bound(x);
        if (it == s.end()) return INT_MAX;
        return *it;
    }
};

// ---------------- 独立实现：树状数组（值域压缩 + 二分第 k 小）----------------
struct Fenwick {
    vector<int> val;   // 离散化后的值
    vector<int> tree;
    int n = 0;

    void init(const vector<int>& raw) {
        val = raw;
        sort(val.begin(), val.end());
        val.erase(unique(val.begin(), val.end()), val.end());
        n = (int)val.size();
        tree.assign(n + 1, 0);
    }
    // 前 cnt 个值（下标 0..cnt-1）的计数和
    int sum(int cnt) const {
        int s = 0;
        for (int i = cnt; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
    void update(int idx, int d) {
        for (int i = idx + 1; i <= n; i += i & -i) tree[i] += d;
    }
    int pos(int x) const {
        return (int)(lower_bound(val.begin(), val.end(), x) - val.begin());
    }
    void add(int x) { update(pos(x), 1); }
    void remove(int x) {
        int p = pos(x);
        if (p < n && val[p] == x && sum(p + 1) - sum(p) > 0) update(p, -1);
    }
    int total() const { return sum(n); }
    int rank(int x) const { return sum(pos(x)) + 1; }
    // 第 k 小（1-indexed）
    int kth(int k) const {
        int idx = 0;
        int bit = 1;
        while ((bit << 1) <= n) bit <<= 1;
        for (; bit; bit >>= 1) {
            if (idx + bit <= n && tree[idx + bit] < k) {
                idx += bit;
                k -= tree[idx];
            }
        }
        return val[idx];
    }
    int pre(int x) const {
        int c = sum(pos(x));
        return c == 0 ? INT_MIN : kth(c);
    }
    int post(int x) const {
        int c = sum(pos(x) + 1);
        return c == total() ? INT_MAX : kth(c + 1);
    }
};

// ---------------- 生成随机操作序列 ----------------
static vector<Op> genOps(int n, int lo, int hi, uint64_t seed) {
    mt19937_64 rng(seed);
    map<int, int> cnt;   // 只为准确知道当前元素个数
    long long size = 0;
    vector<Op> ops;
    ops.reserve(n);
    for (int i = 0; i < n; i++) {
        int op = 1 + (int)(rng() % 6);
        int x;
        if (op == 4) {
            if (size == 0) {
                op = 1;   // 空表没有第 k 小，改成插入
                x = lo + (int)(rng() % (hi - lo + 1));
            } else {
                x = 1 + (int)(rng() % (size > 100000 ? 100000 : size));
            }
        } else if (op == 1 || op == 2) {
            x = lo + (int)(rng() % (hi - lo + 1));
        } else {
            // 查询值稍微越界，覆盖前驱/后继返回 INT_MIN / INT_MAX 的分支
            x = lo - 3 + (int)(rng() % (hi - lo + 7));
        }
        ops.push_back({op, x});
        if (op == 1) {
            cnt[x]++;
            size++;
        } else if (op == 2) {
            if (cnt.count(x) && cnt[x] > 0) {
                cnt[x]--;
                if (cnt[x] == 0) cnt.erase(x);
                size--;
            }
        }
    }
    return ops;
}

static bool ok = true;

static void fail(const string& tag, const vector<Op>& ops, int idx, int got, int want) {
    ok = false;
    cout << "FAIL [" << tag << "] 第 " << idx << " 个查询不一致：实际 " << got
         << "，期望 " << want << "\n";
    if (idx < (int)ops.size()) {
        cout << "  附近操作: op=" << ops[min(idx, (int)ops.size() - 1)].op << "\n";
    }
}

static void checkWithBrute(const string& tag, const vector<Op>& ops) {
    Brute b;
    vector<int> want;
    for (const Op& o : ops) {
        if (o.op == 1) {
            b.add(o.x);
        } else if (o.op == 2) {
            b.remove(o.x);
        } else if (o.op == 3) {
            want.push_back(b.rank(o.x));
        } else if (o.op == 4) {
            want.push_back(b.index(o.x));
        } else if (o.op == 5) {
            want.push_back(b.pre(o.x));
        } else {
            want.push_back(b.post(o.x));
        }
    }
    vector<int> a1 = runOps<R1>(ops);
    vector<int> a2 = runOps<R2>(ops);
    for (size_t i = 0; i < want.size(); i++) {
        if (i < a1.size() && a1[i] != want[i]) { fail(tag + "/SkipList1", ops, (int)i, a1[i], want[i]); return; }
        if (i < a2.size() && a2[i] != want[i]) { fail(tag + "/SkipList2", ops, (int)i, a2[i], want[i]); return; }
    }
    if (a1.size() != want.size() || a2.size() != want.size()) {
        ok = false;
        cout << "FAIL [" << tag << "] 查询条数不一致\n";
    }
}

// 大规模：只用树状数组做参照（multiset 的 advance 太慢）
static void checkWithFenwick(const string& tag, const vector<Op>& ops) {
    vector<int> raw;
    for (const Op& o : ops) {
        if (o.op != 4) raw.push_back(o.x);
    }
    Fenwick f;
    f.init(raw);
    vector<int> want;
    for (const Op& o : ops) {
        if (o.op == 1) {
            f.add(o.x);
        } else if (o.op == 2) {
            f.remove(o.x);
        } else if (o.op == 3) {
            want.push_back(f.rank(o.x));
        } else if (o.op == 4) {
            want.push_back(f.kth(o.x));
        } else if (o.op == 5) {
            want.push_back(f.pre(o.x));
        } else {
            want.push_back(f.post(o.x));
        }
    }
    vector<int> a1 = runOps<R1>(ops);
    vector<int> a2 = runOps<R2>(ops);
    for (size_t i = 0; i < want.size(); i++) {
        if (i < a1.size() && a1[i] != want[i]) { fail(tag + "/SkipList1", ops, (int)i, a1[i], want[i]); return; }
        if (i < a2.size() && a2[i] != want[i]) { fail(tag + "/SkipList2", ops, (int)i, a2[i], want[i]); return; }
    }
    if (a1.size() != want.size() || a2.size() != want.size()) {
        ok = false;
        cout << "FAIL [" << tag << "] 查询条数不一致\n";
    }
}

// ---------------- 内部不变量 ----------------
static void checkInvariant1(int expectSize) {
    int i = 1;
    long long sumLen = 0;
    long long sumCnt = 0;
    int lastKey = INT_MIN;
    while (SkipList1::next[i][1] != 0) {
        int j = SkipList1::next[i][1];
        if (SkipList1::len[i][1] != SkipList1::count[j]) {
            ok = false;
            cout << "FAIL [SkipList1 不变量] 节点 " << i << " 底层 len=" << SkipList1::len[i][1]
                 << " 但 count[next]=" << SkipList1::count[j] << "\n";
            return;
        }
        if (!(SkipList1::key[j] > lastKey)) {
            ok = false;
            cout << "FAIL [SkipList1 不变量] 键不是严格递增\n";
            return;
        }
        lastKey = SkipList1::key[j];
        sumLen += SkipList1::len[i][1];
        sumCnt += SkipList1::count[j];
        i = j;
    }
    if (sumLen != expectSize || sumCnt != expectSize) {
        ok = false;
        cout << "FAIL [SkipList1 不变量] 长度和=" << sumLen << " 词频和=" << sumCnt
             << " 期望=" << expectSize << "\n";
    }
}

static void checkInvariant2(int expectSize) {
    int i = 1;
    long long sumLen = 0;
    long long sumCnt = 0;
    int lastKey = INT_MIN;
    while (SkipList2::next_node[i][1] != 0) {
        int j = SkipList2::next_node[i][1];
        if (SkipList2::len[i][1] != SkipList2::key_count[j]) {
            ok = false;
            cout << "FAIL [SkipList2 不变量] 节点 " << i << " 底层 len=" << SkipList2::len[i][1]
                 << " 但 key_count[next]=" << SkipList2::key_count[j] << "\n";
            return;
        }
        if (!(SkipList2::key[j] > lastKey)) {
            ok = false;
            cout << "FAIL [SkipList2 不变量] 键不是严格递增\n";
            return;
        }
        lastKey = SkipList2::key[j];
        sumLen += SkipList2::len[i][1];
        sumCnt += SkipList2::key_count[j];
        i = j;
    }
    if (sumLen != expectSize || sumCnt != expectSize) {
        ok = false;
        cout << "FAIL [SkipList2 不变量] 长度和=" << sumLen << " 词频和=" << sumCnt
             << " 期望=" << expectSize << "\n";
    }
}

int main() {
    // ---- 1. 空表边界 ----
    R1::reset();
    if (R1::rank(0) != 1 || R1::pre(0) != INT_MIN || R1::post(0) != INT_MAX) {
        ok = false;
        cout << "FAIL [空表 SkipList1]\n";
    }
    R2::reset();
    if (R2::rank(0) != 1 || R2::pre(0) != INT_MIN || R2::post(0) != INT_MAX) {
        ok = false;
        cout << "FAIL [空表 SkipList2]\n";
    }

    // ---- 2. 单元素 / 重复词频 / 删空 ----
    {
        vector<Op> ops = {
            {1, 7}, {3, 7}, {4, 1}, {5, 7}, {6, 7},
            {1, 7}, {3, 7}, {4, 2}, {2, 7}, {3, 7}, {4, 1}, {2, 7}, {3, 7},
            {5, 7}, {6, 7}, {1, 7}, {4, 1}};
        checkWithBrute("单元素", ops);
    }

    // ---- 3. 小数据随机对拍（值域小，重复多）----
    for (uint64_t s = 1; s <= 12; s++) {
        vector<Op> ops = genOps(3000, -8, 8, s * 1000003ULL + 7);
        checkWithBrute("小值域#" + to_string(s), ops);
        R1::reset();
        R2::reset();
    }

    // ---- 4. 中等值域随机对拍 ----
    for (uint64_t s = 1; s <= 5; s++) {
        vector<Op> ops = genOps(6000, -2000, 2000, s * 7777777ULL + 11);
        checkWithBrute("中值域#" + to_string(s), ops);
    }

    // ---- 5. 大规模：10^5 次操作，值域 ±10^7 ----
    {
        vector<Op> ops = genOps(100000, -10000000, 10000000, 20261211ULL);
        checkWithFenwick("大规模", ops);
        // 同时检查不变量
        R1::reset();
        R2::reset();
    }

    // ---- 6. 10^5 次全插入（去重数据），回归 MAXN 越界 ----
    {
        R1::reset();
        R2::reset();
        int n = 100000;
        for (int i = 1; i <= n; i++) {
            R1::add(i);
            R2::add(i);
        }
        checkInvariant1(n);
        checkInvariant2(n);
        if (R1::rank(50000) != 50000 || R2::rank(50000) != 50000) {
            ok = false;
            cout << "FAIL [全插入] rank(50000)\n";
        }
        if (R1::index(1) != 1 || R2::index(1) != 1) {
            ok = false;
            cout << "FAIL [全插入] index(1)\n";
        }
        if (R1::index(n) != n || R2::index(n) != n) {
            ok = false;
            cout << "FAIL [全插入] index(n)\n";
        }
        if (R1::pre(1) != INT_MIN || R2::pre(1) != INT_MIN) {
            ok = false;
            cout << "FAIL [全插入] pre(1)\n";
        }
        if (R1::post(n) != INT_MAX || R2::post(n) != INT_MAX) {
            ok = false;
            cout << "FAIL [全插入] post(n)\n";
        }
        if (R1::pre(50000) != 49999 || R2::pre(50000) != 49999) {
            ok = false;
            cout << "FAIL [全插入] pre(50000)\n";
        }
        if (R1::post(50000) != 50001 || R2::post(50000) != 50001) {
            ok = false;
            cout << "FAIL [全插入] post(50000)\n";
        }
        // 全部删掉，表应当回到空
        for (int i = 1; i <= n; i++) {
            R1::remove(i);
            R2::remove(i);
        }
        checkInvariant1(0);
        checkInvariant2(0);
        if (R1::rank(1) != 1 || R2::rank(1) != 1) {
            ok = false;
            cout << "FAIL [全删空] rank\n";
        }
    }

    // ---- 7. 同一个值反复加/删（词频在 1 附近来回跳）----
    {
        vector<Op> ops;
        for (int i = 0; i < 2000; i++) {
            ops.push_back({1, 100});
            ops.push_back({2, 100});
            ops.push_back({1, 100});
        }
        checkWithBrute("反复横跳", ops);
    }

    // ---- 8. 边界值：接近 int 的上下沿（题目范围内 ±10^7）----
    {
        vector<Op> ops = {
            {1, -10000000}, {1, 10000000}, {1, 0},
            {3, -10000000}, {3, 10000001}, {3, 0},
            {4, 1}, {4, 3},
            {5, -10000000}, {5, 0}, {5, 10000000}, {5, 10000001},
            {6, -10000001}, {6, -10000000}, {6, 0}, {6, 10000000},
            {2, -10000000}, {5, 0}, {6, 0}};
        checkWithBrute("边界值", ops);
    }

    if (ok) {
        cout << "all pass\n";
        return 0;
    }
    cout << "some tests failed\n";
    return 1;
}