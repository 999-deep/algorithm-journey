// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 覆盖：
//   01 setAll 哈希表      —— 逐操作暴力对拍 + 40 万次操作后按键回放校验
//   02 LRU               —— 小容量线性表参照实现逐操作对拍 + 收尾全量比对
//   03 O(1) 随机集合      —— 与 unordered_set 对拍 + 内部 arr/map 一致性
//   04 O(1) 随机集合(重)  —— 与计数表对拍 + 每个值的下标集合正确性
//   05 数据流中位数       —— 与有序数组对拍（含大量重复、单调序列）
//   06 最大频率栈         —— 与"扫描求最大频率"朴素实现逐次对拍
//   07 全 O(1) 结构       —— 与 string->cnt 表对拍 + 链表桶结构不变量
// ============================================================
#define NO_MAIN
#include "Code01_SetAllHashMap.cpp"
#include "Code02_LRU.cpp"
#include "Code03_InsertDeleteRandom.cpp"
#include "Code04_InsertDeleteRandomDuplicatesAllowed.cpp"
#include "Code05_MedianFinder.cpp"
#include "Code06_MaximumFrequencyStack.cpp"
#include "Code07_AllO1.cpp"

#include <random>

using namespace std;

static mt19937 rng(20261211u);

static int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int failures = 0;

#define CHECK(cond, msg)                                                   \
    do {                                                                   \
        if (!(cond)) {                                                     \
            ++failures;                                                    \
            printf("FAIL: %s  (line %d)\n", msg, __LINE__);                 \
        }                                                                  \
    } while (0)

// ------------------------------------------------------------
// 01 setAll 哈希表
// ------------------------------------------------------------
static void resetSetAll() {
    Code01_SetAllHashMap::map.clear();
    Code01_SetAllHashMap::setAllValue = 0;
    Code01_SetAllHashMap::setAllTime = -1;
    Code01_SetAllHashMap::cnt = 0;
}

static void testSetAllSmall() {
    for (int round = 0; round < 400; round++) {
        resetSetAll();
        unordered_map<int, int> naive;   // 暴力模型：真的把每个 key 都改掉
        int n = rnd(1, 150);
        for (int i = 0; i < n; i++) {
            int op = rnd(1, 3);
            if (op == 1) {
                int k = rnd(0, 20), v = rnd(-1000, 1000);
                naive[k] = v;
                Code01_SetAllHashMap::put(k, v);
            } else if (op == 2) {
                int k = rnd(0, 20);
                auto it = naive.find(k);
                int expect = (it == naive.end()) ? -1 : it->second;
                CHECK(Code01_SetAllHashMap::get(k) == expect, "setAll: get 结果与暴力不一致");
            } else {
                int v = rnd(-1000, 1000);
                for (auto &p : naive) {
                    p.second = v;
                }
                Code01_SetAllHashMap::setAll(v);
            }
        }
    }
}

struct SetAllOp {
    int op, a, b;
};

// 按日志回放 key 的当前值（独立于时间戳实现，直接照着题意模拟）
static int replayKey(const vector<SetAllOp> &log, int k) {
    bool exists = false;
    int val = 0;
    for (const SetAllOp &o : log) {
        if (o.op == 1 && o.a == k) {
            exists = true;
            val = o.b;
        } else if (o.op == 3 && exists) {
            val = o.a;
        }
    }
    return exists ? val : -1;
}

static void testSetAllLarge() {
    // 中等规模：每次 get 都用日志完整回放核对
    {
        const int N = 3000;
        const int KEYSPACE = 200;
        resetSetAll();
        vector<SetAllOp> log;
        log.reserve(N);
        for (int i = 0; i < N; i++) {
            int r = rnd(0, 9);
            if (r < 4) {
                int k = rnd(0, KEYSPACE - 1), v = rnd(-1000000, 1000000);
                log.push_back({1, k, v});
                Code01_SetAllHashMap::put(k, v);
            } else if (r < 7) {
                int k = rnd(0, KEYSPACE - 1);
                log.push_back({2, k, 0});
                CHECK(Code01_SetAllHashMap::get(k) == replayKey(log, k),
                      "setAll: 中等规模逐次回放不一致");
            } else {
                int v = rnd(-1000000, 1000000);
                log.push_back({3, v, 0});
                Code01_SetAllHashMap::setAll(v);
            }
        }
    }
    // 大规模：只看性能、崩溃、收尾抽样
    const int N = 400000;
    const int KEYSPACE = 100000;
    resetSetAll();
    vector<SetAllOp> log;
    log.reserve(N);
    for (int i = 0; i < N; i++) {
        int r = rnd(0, 9);
        if (r < 4) {
            int k = rnd(0, KEYSPACE - 1), v = rnd(-1000000, 1000000);
            log.push_back({1, k, v});
            Code01_SetAllHashMap::put(k, v);
        } else if (r < 7) {
            int k = rnd(0, KEYSPACE - 1);
            log.push_back({2, k, 0});
            Code01_SetAllHashMap::get(k);
        } else {
            int v = rnd(-1000000, 1000000);
            log.push_back({3, v, 0});
            Code01_SetAllHashMap::setAll(v);
        }
    }
    // 收尾：抽样按键完整回放
    for (int s = 0; s < 50; s++) {
        int k = rnd(0, KEYSPACE - 1);
        CHECK(Code01_SetAllHashMap::get(k) == replayKey(log, k), "setAll: 收尾抽样回放不一致");
    }
    // 没碰过的 key 一定是 -1
    CHECK(Code01_SetAllHashMap::get(-1) == -1, "setAll: 不存在的 key 应返回 -1");
    CHECK(Code01_SetAllHashMap::get(KEYSPACE + 12345) == -1, "setAll: 不存在的 key 应返回 -1");
    // 重置后立即 get 也要是 -1（setAll 从没发生过）
    resetSetAll();
    CHECK(Code01_SetAllHashMap::get(7) == -1, "setAll: 空表 get 应为 -1");
    Code01_SetAllHashMap::setAll(99);
    CHECK(Code01_SetAllHashMap::get(7) == -1, "setAll: 空表 setAll 后没插入过的 key 仍为 -1");
    Code01_SetAllHashMap::put(7, 5);
    CHECK(Code01_SetAllHashMap::get(7) == 5, "setAll: setAll 之后 put 的 key 用自己的值");
    Code01_SetAllHashMap::setAll(42);
    CHECK(Code01_SetAllHashMap::get(7) == 42, "setAll: 已存在的 key 被 setAll 覆盖");
}

// ------------------------------------------------------------
// 02 LRU
// ------------------------------------------------------------
struct RefLRU {
    int cap;
    // front 最久未使用，back 最近使用
    vector<pair<int, int>> v;

    explicit RefLRU(int c) : cap(c) {}

    int get(int key) {
        for (size_t i = 0; i < v.size(); i++) {
            if (v[i].first == key) {
                pair<int, int> p = v[i];
                v.erase(v.begin() + (long) i);
                v.push_back(p);
                return p.second;
            }
        }
        return -1;
    }

    void put(int key, int value) {
        for (size_t i = 0; i < v.size(); i++) {
            if (v[i].first == key) {
                v.erase(v.begin() + (long) i);
                v.push_back({key, value});
                return;
            }
        }
        if ((int) v.size() == cap) {
            v.erase(v.begin());
        }
        v.push_back({key, value});
    }
};

static void testLRU() {
    for (int round = 0; round < 200; round++) {
        int cap = rnd(1, 6);
        Code02_LRU::LRUCache st(cap);
        RefLRU ref(cap);
        int ops = rnd(50, 400);
        for (int i = 0; i < ops; i++) {
            int key = rnd(0, 9);
            if (rnd(0, 1) == 0) {
                int got = st.get(key);
                CHECK(got == ref.get(key), "LRU: get 返回值不一致");
            } else {
                int val = rnd(-500, 500);
                st.put(key, val);
                ref.put(key, val);
            }
        }
        // 收尾全量比对（get 会同时改两边的顺序，顺序仍然同步）
        for (int key = 0; key < 10; key++) {
            CHECK(st.get(key) == ref.get(key), "LRU: 收尾全量比对不一致");
        }
    }
    // 容量为 1 的极端情况
    {
        Code02_LRU::LRUCache st(1);
        st.put(1, 1);
        CHECK(st.get(1) == 1, "LRU: 容量 1 get");
        st.put(2, 2);
        CHECK(st.get(1) == -1, "LRU: 容量 1 淘汰旧 key");
        CHECK(st.get(2) == 2, "LRU: 容量 1 新 key 存在");
        st.put(2, 20);
        CHECK(st.get(2) == 20, "LRU: 覆盖已有 key");
    }
    // 反复覆盖同一个 key 不应触发淘汰
    {
        Code02_LRU::LRUCache st(2);
        st.put(1, 1);
        st.put(2, 2);
        for (int i = 0; i < 100; i++) {
            st.put(1, i);
        }
        CHECK(st.get(2) == 2, "LRU: 反复覆盖不应淘汰别人");
        CHECK(st.get(1) == 99, "LRU: 反复覆盖值应更新");
    }
}

// ------------------------------------------------------------
// 03 O(1) 随机集合
// ------------------------------------------------------------
static void testRandomizedSet() {
    for (int round = 0; round < 200; round++) {
        Code03_InsertDeleteRandom::RandomizedSet st;
        unordered_set<int> ref;
        int ops = rnd(50, 300);
        for (int i = 0; i < ops; i++) {
            int val = rnd(0, 12);
            int op = rnd(0, 2);
            if (op == 0) {
                bool expect = ref.find(val) == ref.end();
                CHECK(st.insert(val) == expect, "RandomizedSet: insert 返回值不对");
                ref.insert(val);
            } else if (op == 1) {
                bool expect = ref.find(val) != ref.end();
                CHECK(st.remove(val) == expect, "RandomizedSet: remove 返回值不对");
                ref.erase(val);
            } else {
                if (!ref.empty()) {
                    int g = st.getRandom();
                    CHECK(ref.find(g) != ref.end(), "RandomizedSet: getRandom 返回了不存在的元素");
                }
            }
            // 内部一致性：arr 是 set 的一个排列，map 记录正确下标
            CHECK(st.arr.size() == st.map.size(), "RandomizedSet: arr 与 map 大小不一致");
            for (int j = 0; j < (int) st.arr.size(); j++) {
                auto it = st.map.find(st.arr[j]);
                CHECK(it != st.map.end() && it->second == j, "RandomizedSet: 下标映射错误");
            }
            CHECK(st.map.size() == ref.size(), "RandomizedSet: 元素个数与参照不一致");
        }
        // 收尾：getRandom 多次都必须在集合内
        for (int t = 0; t < 20 && !ref.empty(); t++) {
            CHECK(ref.find(st.getRandom()) != ref.end(), "RandomizedSet: 收尾 getRandom 越界");
        }
    }
}

// ------------------------------------------------------------
// 04 O(1) 随机集合（允许重复）
// ------------------------------------------------------------
static void checkCollection(Code04_InsertDeleteRandomDuplicatesAllowed::RandomizedCollection &st,
                            unordered_map<int, int> &ref) {
    int total = 0;
    for (auto &p : st.map) {
        total += (int) p.second.size();
    }
    CHECK(total == (int) st.arr.size(), "RandomizedCollection: 下标总数与 arr 长度不一致");
    CHECK(st.map.size() == ref.size(), "RandomizedCollection: 不同值个数不一致");
    for (auto &p : ref) {
        auto it = st.map.find(p.first);
        CHECK(it != st.map.end() && (int) it->second.size() == p.second,
              "RandomizedCollection: 某个值的出现次数不对");
    }
    for (int i = 0; i < (int) st.arr.size(); i++) {
        auto it = st.map.find(st.arr[i]);
        CHECK(it != st.map.end() && it->second.count(i) == 1,
              "RandomizedCollection: 下标集合漏了某个位置");
    }
}

static void testRandomizedCollection() {
    for (int round = 0; round < 200; round++) {
        Code04_InsertDeleteRandomDuplicatesAllowed::RandomizedCollection st;
        unordered_map<int, int> ref;
        int ops = rnd(50, 250);
        for (int i = 0; i < ops; i++) {
            int val = rnd(0, 6);
            int op = rnd(0, 2);
            if (op == 0) {
                auto it = ref.find(val);
                bool expect = (it == ref.end());
                CHECK(st.insert(val) == expect, "RandomizedCollection: insert 返回值不对");
                ref[val]++;
            } else if (op == 1) {
                auto it = ref.find(val);
                bool expect = (it != ref.end());
                CHECK(st.remove(val) == expect, "RandomizedCollection: remove 返回值不对");
                if (expect && --it->second == 0) {
                    ref.erase(it);
                }
            } else {
                if (!ref.empty()) {
                    int g = st.getRandom();
                    CHECK(ref.find(g) != ref.end(), "RandomizedCollection: getRandom 返回了不存在的元素");
                }
            }
            checkCollection(st, ref);
        }
        // 清空：把所有值删干净，结构应当为空
        vector<pair<int, int>> all(ref.begin(), ref.end());
        for (auto &p : all) {
            int v = p.first;
            while (ref.find(v) != ref.end()) {
                CHECK(st.remove(v), "RandomizedCollection: 清空时 remove 失败");
                if (--ref[v] == 0) {
                    ref.erase(v);
                }
            }
        }
        CHECK(st.arr.empty() && st.map.empty(), "RandomizedCollection: 清空后结构应为空");
    }
}

// ------------------------------------------------------------
// 05 数据流中位数
// ------------------------------------------------------------
static void testMedianFinder() {
    // 随机数据
    for (int round = 0; round < 100; round++) {
        Code05_MedianFinder::MedianFinder mf;
        vector<int> sorted;
        int ops = rnd(1, 300);
        for (int i = 0; i < ops; i++) {
            int x = rnd(-1000, 1000);
            mf.addNum(x);
            sorted.insert(lower_bound(sorted.begin(), sorted.end(), x), x);
            int n = (int) sorted.size();
            double expect = (n % 2 == 1) ? (double) sorted[n / 2]
                                         : ((double) sorted[n / 2 - 1] + (double) sorted[n / 2]) / 2;
            CHECK(fabs(mf.findMedian() - expect) < 1e-9, "MedianFinder: 中位数不一致");
        }
    }
    // 全相同
    {
        Code05_MedianFinder::MedianFinder mf;
        for (int i = 0; i < 100; i++) {
            mf.addNum(7);
            CHECK(fabs(mf.findMedian() - 7.0) < 1e-9, "MedianFinder: 全相同元素");
        }
    }
    // 单调递增 / 递减
    {
        Code05_MedianFinder::MedianFinder mf;
        for (int i = 1; i <= 200; i++) {
            mf.addNum(i);
        }
        CHECK(fabs(mf.findMedian() - 100.5) < 1e-9, "MedianFinder: 递增序列");
        Code05_MedianFinder::MedianFinder mf2;
        for (int i = 200; i >= 1; i--) {
            mf2.addNum(i);
        }
        CHECK(fabs(mf2.findMedian() - 100.5) < 1e-9, "MedianFinder: 递减序列");
    }
    // 大值边界：int 相加会溢出，验证 C++ 版没溢出
    {
        Code05_MedianFinder::MedianFinder mf;
        mf.addNum(INT_MAX);
        mf.addNum(INT_MAX);
        CHECK(fabs(mf.findMedian() - (double) INT_MAX) < 1e-6, "MedianFinder: INT_MAX 边界");
    }
}

// ------------------------------------------------------------
// 06 最大频率栈
// ------------------------------------------------------------
struct RefFreqStack {
    vector<int> st;

    void push(int val) {
        st.push_back(val);
    }

    int pop() {
        unordered_map<int, int> cnt;
        int mx = 0;
        for (int x : st) {
            mx = max(mx, ++cnt[x]);
        }
        for (int i = (int) st.size() - 1; i >= 0; i--) {
            if (cnt[st[i]] == mx) {
                int ans = st[i];
                st.erase(st.begin() + i);
                return ans;
            }
        }
        return -1;
    }
};

static void testFreqStack() {
    for (int round = 0; round < 200; round++) {
        Code06_MaximumFrequencyStack::FreqStack st;
        RefFreqStack ref;
        int ops = rnd(10, 300);
        for (int i = 0; i < ops; i++) {
            if (ref.st.empty() || rnd(0, 1) == 0) {
                int v = rnd(0, 5);
                st.push(v);
                ref.push(v);
            } else {
                CHECK(st.pop() == ref.pop(), "FreqStack: pop 结果不一致");
            }
        }
        while (!ref.st.empty()) {
            CHECK(st.pop() == ref.pop(), "FreqStack: 收尾 pop 结果不一致");
        }
    }
    // 官方示例
    {
        Code06_MaximumFrequencyStack::FreqStack st;
        st.push(5);
        st.push(7);
        st.push(5);
        st.push(7);
        st.push(4);
        st.push(5);
        CHECK(st.pop() == 5, "FreqStack: 示例第 1 次 pop 应为 5");
        CHECK(st.pop() == 7, "FreqStack: 示例第 2 次 pop 应为 7");
        CHECK(st.pop() == 5, "FreqStack: 示例第 3 次 pop 应为 5");
        CHECK(st.pop() == 4, "FreqStack: 示例第 4 次 pop 应为 4");
    }
}

// ------------------------------------------------------------
// 07 全 O(1) 数据结构
// ------------------------------------------------------------
static void checkAllOne(Code07_AllO1::AllOne &st, unordered_map<string, int> &ref) {
    int prevCnt = 0;
    int totalKeys = 0;
    for (Code07_AllO1::Bucket *b = st.head->next; b != st.tail; b = b->next) {
        CHECK(!b->set.empty(), "AllOne: 出现空桶");
        CHECK(b->cnt > prevCnt, "AllOne: 桶的 cnt 必须严格递增");
        prevCnt = b->cnt;
        for (const string &k : b->set) {
            auto it = ref.find(k);
            CHECK(it != ref.end() && it->second == b->cnt, "AllOne: 桶里的 key 次数不对");
            totalKeys++;
        }
    }
    CHECK(totalKeys == (int) ref.size(), "AllOne: 桶里 key 总数与参照不一致");
    if (ref.empty()) {
        CHECK(st.getMaxKey() == "", "AllOne: 空结构 getMaxKey 应返回空串");
        CHECK(st.getMinKey() == "", "AllOne: 空结构 getMinKey 应返回空串");
    } else {
        int mx = 0, mn = INT_MAX;
        for (auto &p : ref) {
            mx = max(mx, p.second);
            mn = min(mn, p.second);
        }
        string a = st.getMaxKey();
        string b = st.getMinKey();
        auto ita = ref.find(a);
        auto itb = ref.find(b);
        CHECK(ita != ref.end() && ita->second == mx, "AllOne: getMaxKey 不是次数最大的 key");
        CHECK(itb != ref.end() && itb->second == mn, "AllOne: getMinKey 不是次数最小的 key");
    }
}

static void testAllOne() {
    const string pool[6] = {"a", "b", "c", "d", "e", "f"};
    for (int round = 0; round < 60; round++) {
        Code07_AllO1::AllOne st;
        unordered_map<string, int> ref;
        checkAllOne(st, ref);   // 初始必须能取 max/min
        int ops = rnd(50, 200);
        for (int i = 0; i < ops; i++) {
            const string &k = pool[rnd(0, 5)];
            if (ref.empty() || rnd(0, 4) != 0) {
                st.inc(k);
                ref[k]++;
            } else {
                auto it = ref.find(k);
                if (it == ref.end()) {
                    st.inc(k);
                    ref[k]++;
                } else {
                    st.dec(k);
                    if (--it->second == 0) {
                        ref.erase(it);
                    }
                }
            }
            checkAllOne(st, ref);
        }
        // 收尾全部 dec 到空，验证桶能正确合并/删除
        while (!ref.empty()) {
            string k = ref.begin()->first;
            st.dec(k);
            auto it = ref.find(k);
            if (--it->second == 0) {
                ref.erase(it);
            }
            checkAllOne(st, ref);
        }
    }
    // 规模测试：20 万次 inc/dec
    {
        Code07_AllO1::AllOne st;
        for (int i = 0; i < 200000; i++) {
            int k = rnd(0, 999);
            string key = "k" + to_string(k);
            st.inc(key);
            if (i % 3 == 2) {
                st.dec(key);
            }
        }
        CHECK(!st.getMaxKey().empty(), "AllOne: 大规模操作后 getMaxKey 不应为空");
    }
}

// ------------------------------------------------------------
int main() {
    printf("running class035 tests...\n");

    testSetAllSmall();
    printf("  01 setAll small:   %s\n", failures == 0 ? "ok" : "FAIL");
    int before = failures;
    testSetAllLarge();
    printf("  01 setAll large:   %s\n", failures == before ? "ok" : "FAIL");

    before = failures;
    testLRU();
    printf("  02 LRU:            %s\n", failures == before ? "ok" : "FAIL");

    before = failures;
    testRandomizedSet();
    printf("  03 RandomizedSet:  %s\n", failures == before ? "ok" : "FAIL");

    before = failures;
    testRandomizedCollection();
    printf("  04 RandomColl:     %s\n", failures == before ? "ok" : "FAIL");

    before = failures;
    testMedianFinder();
    printf("  05 MedianFinder:   %s\n", failures == before ? "ok" : "FAIL");

    before = failures;
    testFreqStack();
    printf("  06 FreqStack:      %s\n", failures == before ? "ok" : "FAIL");

    before = failures;
    testAllOne();
    printf("  07 AllOne:         %s\n", failures == before ? "ok" : "FAIL");

    if (failures == 0) {
        printf("all pass\n");
        return 0;
    }
    printf("%d check(s) failed\n", failures);
    return 1;
}