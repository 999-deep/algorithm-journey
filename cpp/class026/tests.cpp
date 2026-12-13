// ============================================================
// 第 026 集 测试：三个演示文件的输出核对 + 随机对拍 + 边界
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_HashSetAndHashMap.cpp"
#include "Code02_TreeSetAndTreeMap.cpp"
#include "Code03_Comparator.cpp"

static int checkCount = 0;

static void check(bool cond, const string& what) {
    checkCount++;
    if (!cond) {
        cout << "FAIL: " << what << '\n';
        exit(1);
    }
}

static void checkOutput(const string& got, const string& want, const string& what) {
    if (got != want) {
        cout << "FAIL(output): " << what << "\n--- got ---\n" << got
             << "--- want ---\n" << want << '\n';
        exit(1);
    }
    checkCount++;
}

// ---------------- Code01 ----------------
static void testCode01Output() {
    ostringstream os;
    Code01_HashSetAndHashMap::demo(os);
    string want =
        "false\n"
        "true\n"
        "true\n"
        "true\n"
        "1\n"
        "true\n"
        "===========\n"
        "true\n"
        "true\n"
        "World\n"
        "true\n"
        "0\n"
        "true\n"
        "===========\n"
        "在笔试场合中哈希表往往会被数组替代\n"
        "===========\n"
        "true\n"
        "false\n"
        "2\n"
        "这是张三\n"
        "这是另一个张三\n";
    checkOutput(os.str(), want, "Code01 演示输出与 Java 版一致");
}

static void testCode01HashMapVsArray() {
    mt19937 rng(20261211);
    for (int iter = 0; iter < 500; iter++) {
        int n = (int)(rng() % 100) + 1;
        vector<pair<int, int>> ops;
        for (int i = 0; i < n; i++) {
            ops.push_back({(int)(rng() % 100), (int)(rng() % 1000000)});
        }
        unordered_map<int, int> hash;
        int arr[100] = {0};
        static const int SENTINEL = INT_MIN;
        // Java 的 get 取不到为 null，这里用 SENTINEL 表示「没有」
        vector<int> arrVal(100, SENTINEL);
        for (auto& [k, v] : ops) {
            hash[k] = v;
            arrVal[k] = v;
        }
        for (int k = 0; k < 100; k++) {
            bool inHash = hash.count(k) > 0;
            bool inArr = arrVal[k] != SENTINEL;
            check(inHash == inArr, "Code01 哈希表/数组 contains 一致");
            if (inHash) check(hash[k] == arrVal[k], "Code01 哈希表/数组取值一致");
        }
        (void)arr;
    }
}

static void testCode01StudentIdentity() {
    // 字段完全相同，但对象身份不同 -> 在 HashMap 里是两个 key
    Code01_HashSetAndHashMap::Student a(17, "张三");
    Code01_HashSetAndHashMap::Student b(17, "张三");
    unordered_map<const Code01_HashSetAndHashMap::Student*, string> map3;
    map3[&a] = "这是张三";
    check(map3.count(&a) == 1, "Code01 同一个对象能找到");
    check(map3.count(&b) == 0, "Code01 不同对象即使字段相同也找不到");
    map3[&b] = "这是另一个张三";
    check(map3.size() == 2, "Code01 两个对象占两个 key");
    check(map3[&a] == "这是张三", "Code01 第一个对象的值没被覆盖");
    map3[&a] = "改一下";
    check(map3.size() == 2 && map3[&a] == "改一下", "Code01 覆盖不改 size");
}

// ---------------- Code02 ----------------
static void testCode02Output() {
    ostringstream os;
    Code02_TreeSetAndTreeMap::demo(os);
    string want =
        "true\n"
        "false\n"
        "这是4\n"
        "张三是4\n"
        "true\n"
        "1\n"
        "8\n"
        "3\n"
        "5\n"
        "========\n"
        "有序表大小 : 2\n"
        "3\n"
        "4\n"
        "堆大小 : 4\n"
        "3\n"
        "3\n"
        "4\n"
        "4\n"
        "堆大小 : 4\n"
        "4\n"
        "4\n"
        "3\n"
        "3\n";
    checkOutput(os.str(), want, "Code02 演示输出与 Java 版一致");
}

static void testCode02FloorCeiling() {
    mt19937 rng(2602);
    for (int iter = 0; iter < 500; iter++) {
        int n = (int)(rng() % 20);           // 覆盖空表
        map<int, string> treeMap;
        vector<int> keys;
        for (int i = 0; i < n; i++) {
            int k = (int)(rng() % 50) - 25;  // 负数也要覆盖
            if (treeMap.count(k) == 0) {
                treeMap[k] = "v";
                keys.push_back(k);
            }
        }
        sort(keys.begin(), keys.end());
        for (int q = -30; q <= 30; q++) {
            // 暴力参考：扫所有 key
            bool hasFloor = false, hasCeil = false;
            int wantFloor = 0, wantCeil = 0;
            for (int k : keys) {
                if (k <= q && (!hasFloor || k > wantFloor)) {
                    hasFloor = true;
                    wantFloor = k;
                }
                if (k >= q && (!hasCeil || k < wantCeil)) {
                    hasCeil = true;
                    wantCeil = k;
                }
            }
            int got = 0;
            bool okFloor = Code02_TreeSetAndTreeMap::floorKey(treeMap, q, got);
            check(okFloor == hasFloor, "Code02 floorKey 存在性一致");
            if (okFloor) check(got == wantFloor, "Code02 floorKey 取值一致");
            bool okCeil = Code02_TreeSetAndTreeMap::ceilingKey(treeMap, q, got);
            check(okCeil == hasCeil, "Code02 ceilingKey 存在性一致");
            if (okCeil) check(got == wantCeil, "Code02 ceilingKey 取值一致");
        }
        // 有序表本身必须有序
        vector<int> order;
        for (auto& [k, v] : treeMap) order.push_back(k);
        check(is_sorted(order.begin(), order.end()), "Code02 有序表遍历有序");
    }
}

static void testCode02Heap() {
    mt19937 rng(26020);
    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 200);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = (int)(rng() % 1000) - 500;

        // 小根堆：弹出序列必须等于升序
        priority_queue<int, vector<int>, greater<int>> minHeap;
        for (int x : a) minHeap.push(x);
        vector<int> gotMin;
        while (!minHeap.empty()) {
            gotMin.push_back(minHeap.top());
            minHeap.pop();
        }
        vector<int> want = a;
        sort(want.begin(), want.end());
        check(gotMin == want, "Code02 小根堆弹出升序");

        // 定制比较器的大根堆：弹出序列必须等于降序
        priority_queue<int, vector<int>, Code02_TreeSetAndTreeMap::DescComparator> maxHeap;
        for (int x : a) maxHeap.push(x);
        vector<int> gotMax;
        while (!maxHeap.empty()) {
            gotMax.push_back(maxHeap.top());
            maxHeap.pop();
        }
        reverse(want.begin(), want.end());
        check(gotMax == want, "Code02 大根堆弹出降序");
    }
}

// ---------------- Code03 ----------------
static void testCode03Output() {
    ostringstream os;
    Code03_Comparator::demo(os);
    string want =
        "4 , 19\n"
        "3 , 23\n"
        "2 , 27\n"
        "1 , 35\n"
        "3 , 55\n"
        "1 , 60\n"
        "=====\n"
        "1 , 60\n"
        "3 , 55\n"
        "1 , 35\n"
        "2 , 27\n"
        "3 , 23\n"
        "4 , 19\n"
        "=====\n"
        "1 , 35\n"
        "1 , 60\n"
        "2 , 27\n"
        "3 , 23\n"
        "3 , 55\n"
        "4 , 19\n"
        "6\n"
        "6\n"
        "===\n"
        "6\n"
        "7\n"
        "===\n"
        "-10\n"
        "10\n";
    checkOutput(os.str(), want, "Code03 演示输出与 Java 版一致");
}

static void testCode03Comparator() {
    mt19937 rng(2603);
    for (int iter = 0; iter < 500; iter++) {
        int n = (int)(rng() % 50) + 1;
        vector<Code03_Comparator::Employee> pool;
        pool.reserve(n);
        for (int i = 0; i < n; i++) {
            pool.emplace_back((int)(rng() % 5) + 1, (int)(rng() % 60) + 18);
        }
        vector<const Code03_Comparator::Employee*> arr;
        arr.reserve(n);
        for (auto& e : pool) arr.push_back(&e);

        // 1) 只按年龄升序
        auto byAge = arr;
        sort(byAge.begin(), byAge.end(), [](auto* a, auto* b) {
            return Code03_Comparator::EmployeeComparator().compare(*a, *b) < 0;
        });
        for (int i = 1; i < n; i++) {
            check(byAge[i - 1]->age <= byAge[i]->age, "Code03 按年龄升序");
        }

        // 2) 年龄降序
        auto byAgeDesc = arr;
        sort(byAgeDesc.begin(), byAgeDesc.end(), [](auto* a, auto* b) {
            return b->age - a->age < 0;
        });
        for (int i = 1; i < n; i++) {
            check(byAgeDesc[i - 1]->age >= byAgeDesc[i]->age, "Code03 年龄降序");
        }

        // 3) 公司升序、公司相同年龄升序
        auto byCompanyAge = arr;
        sort(byCompanyAge.begin(), byCompanyAge.end(), [](auto* a, auto* b) {
            return a->company != b->company ? (a->company < b->company) : (a->age < b->age);
        });
        for (int i = 1; i < n; i++) {
            const auto* p = byCompanyAge[i - 1];
            const auto* q = byCompanyAge[i];
            check(p->company < q->company ||
                      (p->company == q->company && p->age <= q->age),
                  "Code03 公司升序再年龄升序");
        }

        // 排序前后多重集合不变
        vector<pair<int, int>> before, after;
        for (auto* e : arr) before.push_back({e->company, e->age});
        for (auto* e : byCompanyAge) after.push_back({e->company, e->age});
        sort(before.begin(), before.end());
        sort(after.begin(), after.end());
        check(before == after, "Code03 排序不增不减元素");
    }
}

static void testCode03TreeSetDedupe() {
    mt19937 rng(26030);
    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 60);
        vector<Code03_Comparator::Employee> pool;
        pool.reserve(n);
        set<int> ages;
        for (int i = 0; i < n; i++) {
            int c = (int)(rng() % 4) + 1;
            int a = (int)(rng() % 10) + 18;
            pool.emplace_back(c, a);
            ages.insert(a);
        }
        set<const Code03_Comparator::Employee*, Code03_Comparator::AgeComparator> ts1;
        for (auto& e : pool) ts1.insert(&e);
        check((int)ts1.size() == (int)ages.size(), "Code03 只按年龄比会按年龄去重");
        if (n == 0) continue;   // 空表时没有「已有年龄」可取

        // 同年龄再塞一个新对象，size 不变（Java treeSet1 的行为）
        Code03_Comparator::Employee extra(9, pool[0].age);
        size_t before = ts1.size();
        ts1.insert(&extra);
        check(ts1.size() == before, "Code03 年龄比较器拒绝同年龄新对象");

        // 全比较器（公司、年龄、身份）不会去重
        set<const Code03_Comparator::Employee*, Code03_Comparator::FullComparator> ts2;
        for (auto& e : pool) ts2.insert(&e);
        check((int)ts2.size() == n, "Code03 全比较器不去重");
        Code03_Comparator::Employee extra2(1, 30);
        ts2.insert(&extra2);
        check((int)ts2.size() == n + 1, "Code03 全比较器接受同字段新对象");
    }
}

static void testCode03CompareTo() {
    check(Code03_Comparator::javaCompareTo("abcde", "ks") == -10, "Code03 abcde vs ks = -10");
    check(Code03_Comparator::javaCompareTo("ks", "abcde") == 10, "Code03 ks vs abcde = 10");
    check(Code03_Comparator::javaCompareTo("abc", "abc") == 0, "Code03 相同串为 0");
    check(Code03_Comparator::javaCompareTo("abc", "abcd") == -1, "Code03 前缀更短为负");
    check(Code03_Comparator::javaCompareTo("abcd", "abc") == 1, "Code03 前缀更长为正");

    mt19937 rng(26031);
    auto randStr = [&]() {
        int len = (int)(rng() % 6);
        string s;
        for (int i = 0; i < len; i++) s.push_back((char)('a' + rng() % 26));
        return s;
    };
    for (int iter = 0; iter < 5000; iter++) {
        string a = randStr(), b = randStr();
        int got = Code03_Comparator::javaCompareTo(a, b);
        int want = a.compare(b);
        int gs = (got > 0) - (got < 0);
        int ws = (want > 0) - (want < 0);
        check(gs == ws, "Code03 compareTo 符号与 std::string::compare 一致");
        if (a != b) check(got != 0, "Code03 不同串不为 0");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testCode01Output();
    testCode01HashMapVsArray();
    testCode01StudentIdentity();

    testCode02Output();
    testCode02FloorCeiling();
    testCode02Heap();

    testCode03Output();
    testCode03Comparator();
    testCode03TreeSetDedupe();
    testCode03CompareTo();

    cout << "all pass (" << checkCount << " checks)\n";
    return 0;
}