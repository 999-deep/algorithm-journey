// ============================================================
// 第 028 集【必备】基数排序  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   期望输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_RadixSort.cpp"
#include "Code02_RadixSort.cpp"

#include <random>

static mt19937 rng(20261211u);

static bool check(const vector<int>& got, const vector<int>& expect,
                  const string& tag) {
    if (got.size() != expect.size()) {
        cout << "FAIL size [" << tag << "]\n";
        return false;
    }
    for (size_t i = 0; i < got.size(); i++) {
        if (got[i] != expect[i]) {
            cout << "FAIL [" << tag << "] at " << i << " got " << got[i]
                 << " expect " << expect[i] << "\n";
            return false;
        }
    }
    return true;
}

// ---------- Code01：ACM 模式，操作 static arr[0..n-1] ----------
static bool runCode01(const vector<int>& a, const string& tag) {
    vector<int> expect = a;
    sort(expect.begin(), expect.end());
    Code01_RadixSort::n = (int) a.size();
    for (int i = 0; i < (int) a.size(); i++) {
        Code01_RadixSort::arr[i] = a[i];
    }
    Code01_RadixSort::sort();
    vector<int> got(Code01_RadixSort::arr, Code01_RadixSort::arr + a.size());
    return check(got, expect, tag);
}

// ---------- Code02：LeetCode 模式，sortArray 返回数组 ----------
static bool runCode02(const vector<int>& a, const string& tag) {
    vector<int> expect = a;
    sort(expect.begin(), expect.end());
    vector<int> got = Code02_RadixSort::sortArray(const_cast<vector<int>&>(a));
    return check(got, expect, tag);
}

int main() {
    ios::sync_with_stdio(false);

    // ---------- 1. 特例与边界 ----------
    if (!runCode01({0}, "c1 n=1")) return 1;
    if (!runCode01({5, 5}, "c1 n=2 equal")) return 1;
    if (!runCode01({9, 3}, "c1 n=2 desc")) return 1;
    if (!runCode01({-7, -7, -7, -7}, "c1 all neg equal")) return 1;
    if (!runCode01({-1000000000, 1000000000}, "c1 extreme 2")) return 1;
    if (!runCode01({1000000000, 1000000000, 1000000000}, "c1 extreme equal")) return 1;

    if (!runCode02({1}, "c2 n=1")) return 1;
    if (!runCode02({}, "c2 empty")) return 1;
    if (!runCode02({-5, -5}, "c2 equal")) return 1;
    if (!runCode02({7, -3}, "c2 two")) return 1;
    if (!runCode02({-50000, 50000, 0}, "c2 extremes")) return 1;

    // ---------- 2. 小数据随机对拍 ----------
    for (int it = 0; it < 500; it++) {
        int n = 1 + (int) (rng() % 200);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int) (rng() % 201) - 100;  // [-100,100]
        }
        if (!runCode01(a, "c1 small rand " + to_string(it))) return 1;
        if (!runCode02(a, "c2 small rand " + to_string(it))) return 1;
    }

    // 小数据 + 大范围值（跨越 0、含负数）
    for (int it = 0; it < 100; it++) {
        int n = 1 + (int) (rng() % 100);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int) (rng() % 2000001) - 1000000;  // [-1e6,1e6]
        }
        if (!runCode01(a, "c1 wide rand " + to_string(it))) return 1;
        if (!runCode02(a, "c2 wide rand " + to_string(it))) return 1;
    }

    // ---------- 3. 大边界 ----------
    // Code01：n = 100000，值域 [-1e9, 1e9]（差值 2e9 < INT_MAX，减法不溢出）
    {
        vector<int> a(100000);
        for (auto& x : a) x = (int) (rng() % 2000000001u) - 1000000000;
        if (!runCode01(a, "c1 max n wide")) return 1;
    }
    // Code01：n = 100000，只有两个不同值，考验计数聚堆
    {
        vector<int> a(100000);
        for (int i = 0; i < 100000; i++) a[i] = (i & 1) ? 1000000000 : -1000000000;
        if (!runCode01(a, "c1 max n two values")) return 1;
    }
    // Code01：n = 100000 已升序 / 已降序
    {
        vector<int> asc(100000), desc(100000);
        for (int i = 0; i < 100000; i++) {
            asc[i] = i;
            desc[i] = 100000 - i;
        }
        if (!runCode01(asc, "c1 max n asc")) return 1;
        if (!runCode01(desc, "c1 max n desc")) return 1;
    }
    // Code01：n = 100000 全相同（最大 1e9）
    {
        vector<int> a(100000, 1000000000);
        if (!runCode01(a, "c1 max n all same")) return 1;
    }

    // Code02：n = 50000，值域 [-50000, 50000]（题目给定范围）
    {
        vector<int> a(50000);
        for (auto& x : a) x = (int) (rng() % 100001) - 50000;
        if (!runCode02(a, "c2 max n")) return 1;
    }
    // Code02：n = 50000 全相同 / 升序
    {
        vector<int> same(50000, -50000), asc(50000);
        for (int i = 0; i < 50000; i++) asc[i] = i - 25000;
        if (!runCode02(same, "c2 max n all same")) return 1;
        if (!runCode02(asc, "c2 max n asc")) return 1;
    }

    cout << "all pass\n";
    return 0;
}