// ============================================================
// 第 001 集 tests.cpp —— LanguageConversion（LeetCode 912 排序数组）
// 内容：三种排序（归并 / 随机快排 / 堆排）各自与 std::sort 暴力对拍
//      + 边界（空数组、单元素、全相同、已排序、逆序）
//      + 最大数据 n = 50000 的边界压测（含全相同的最坏形态）
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "LanguageConversion.cpp"

#include <random>

static mt19937 rng(20261211u);

// 用 std::sort 作为标准答案
static vector<int> oracle(vector<int> a) {
    std::sort(a.begin(), a.end());
    return a;
}

static bool check(const vector<int>& a, const vector<int>& b) {
    return a == b;
}

static int failures = 0;

static void expect(const string& name, const vector<int>& got, const vector<int>& want) {
    if (!check(got, want)) {
        failures++;
        cout << "[FAIL] " << name << "  size=" << got.size() << "\n";
        if (got.size() <= 40) {
            cout << "  got :";
            for (int x : got) cout << ' ' << x;
            cout << "\n  want:";
            for (int x : want) cout << ' ' << x;
            cout << '\n';
        }
    }
}

// 三种排序各跑一遍，都按 std::sort 校验
static void checkAll(const string& tag, const vector<int>& input) {
    vector<int> want = oracle(input);

    vector<int> a = input;
    LanguageConversion::mergeSort(a);
    expect(tag + " / mergeSort", a, want);

    vector<int> b = input;
    LanguageConversion::quickSort(b);
    expect(tag + " / quickSort", b, want);

    vector<int> c = input;
    LanguageConversion::heapSort(c);
    expect(tag + " / heapSort", c, want);

    // sortArray 是对外的入口（内部走归并）
    vector<int> d = input;
    LanguageConversion::sortArray(d);
    expect(tag + " / sortArray", d, want);
}

int main() {
    // ---------- 1. 固定边界 ----------
    checkAll("empty", {});
    checkAll("single", {7});
    checkAll("two-asc", {1, 2});
    checkAll("two-desc", {2, 1});
    checkAll("all-equal", vector<int>(100, 5));
    checkAll("sorted", [] { vector<int> v(100); for (int i = 0; i < 100; i++) v[i] = i; return v; }());
    checkAll("reverse", [] { vector<int> v(100); for (int i = 0; i < 100; i++) v[i] = 99 - i; return v; }());
    checkAll("negatives", {-5, 3, -1, 0, -2147483647, 2147483647, -5});

    // ---------- 2. 小数据暴力对拍 ----------
    uniform_int_distribution<int> lenDist(0, 60);
    uniform_int_distribution<int> valDist(-10, 10);      // 值域窄 -> 大量重复值，压快排的 == 分支
    for (int t = 0; t < 3000; t++) {
        int n = lenDist(rng);
        vector<int> v(n);
        for (int& x : v) x = valDist(rng);
        checkAll("rand-small-" + to_string(t), v);
    }

    // 值域宽的小数据，压普通分支
    uniform_int_distribution<int> wideDist(-1000000, 1000000);
    for (int t = 0; t < 1000; t++) {
        int n = uniform_int_distribution<int>(0, 200)(rng);
        vector<int> v(n);
        for (int& x : v) x = wideDist(rng);
        checkAll("rand-wide-" + to_string(t), v);
    }

    // ---------- 3. 中等规模，验证 step 倍增和递归深度 ----------
    for (int t = 0; t < 50; t++) {
        int n = uniform_int_distribution<int>(1, 5000)(rng);
        vector<int> v(n);
        for (int& x : v) x = wideDist(rng);
        checkAll("rand-mid-" + to_string(t), v);
    }

    // ---------- 4. 最大数据边界 n = 50000 ----------
    {
        int n = 50000;
        vector<int> v(n);
        for (int& x : v) x = wideDist(rng);
        checkAll("max-50000-random", v);
    }
    {
        // 全相同：快排三路 partition 的关键用例，也是堆排/归并的退化检查
        int n = 50000;
        vector<int> v(n, 42);
        checkAll("max-50000-all-equal", v);
    }
    {
        // 已升序 + 大量重复；随机快排不应退化（选中点后按 == 一次分完）
        int n = 50000;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = i / 5;
        checkAll("max-50000-sorted-dup", v);
    }
    {
        // 逆序
        int n = 50000;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = n - i;
        checkAll("max-50000-reverse", v);
    }
    {
        // 极值在两端，检查 int 边界比较
        int n = 50000;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = (i & 1) ? INT_MAX : INT_MIN;
        checkAll("max-50000-int-edges", v);
    }

    if (failures == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << failures << " case(s) failed\n";
    return 1;
}