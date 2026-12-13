// ============================================================
// 第 023 集【必备】随机快速排序  ·  tests.cpp
// 对拍 + 边界测试：
//   1) 随机小数组（含大量重复值）与 std::sort 对拍，四个版本全覆盖；
//   2) 最大数据 n = 100000：全相同、已升序、已降序、随机，检查有序 + 多重集一致；
//   3) 单元素 / 两元素 / 空数组边界。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_QuickSort.cpp"
#include "Code02_QuickSort.cpp"

#include <random>

static std::mt19937 rng(20261211);
static long long checks = 0;

static void fail(const string& what) {
    cout << "FAIL: " << what << "\n";
    exit(1);
}

static void checkSorted(const vector<int>& a, const string& what) {
    for (size_t i = 1; i < a.size(); i++) {
        if (a[i - 1] > a[i]) {
            fail(what + " 未有序, 位置 " + to_string(i));
        }
    }
}

// 用 Code01 的全局数组跑一遍，返回结果
static vector<int> runCode01(void (*sortFn)(int, int), const vector<int>& in) {
    int n = (int)in.size();
    if (n > Code01_QuickSort::MAXN) {
        fail("Code01 数组越界");
    }
    for (int i = 0; i < n; i++) {
        Code01_QuickSort::arr[i] = in[i];
    }
    if (n > 1) {
        sortFn(0, n - 1);
    }
    return vector<int>(Code01_QuickSort::arr, Code01_QuickSort::arr + n);
}

// 用 Code02 的 vector 版本跑一遍
static vector<int> runCode02(void (*sortFn)(vector<int>&, int, int), const vector<int>& in) {
    vector<int> a = in;
    if (a.size() > 1) {
        sortFn(a, 0, (int)a.size() - 1);
    }
    return a;
}

static void checkAllVersions(const vector<int>& in, const string& tag) {
    vector<int> expect = in;
    std::sort(expect.begin(), expect.end());

    vector<int> r1 = runCode01(Code01_QuickSort::quickSort1, in);
    vector<int> r2 = runCode01(Code01_QuickSort::quickSort2, in);
    vector<int> r3 = runCode02(Code02_QuickSort::quickSort1, in);
    vector<int> r4 = runCode02(Code02_QuickSort::quickSort2, in);

    if (r1 != expect) fail(tag + " Code01.quickSort1 结果错");
    if (r2 != expect) fail(tag + " Code01.quickSort2 结果错");
    if (r3 != expect) fail(tag + " Code02.quickSort1 结果错");
    if (r4 != expect) fail(tag + " Code02.quickSort2 结果错");
    // Code02.sortArray 入口
    vector<int> in2 = in;
    if (Code02_QuickSort::sortArray(in2) != expect) fail(tag + " Code02.sortArray 结果错");
    checks++;
}

// 只跑推荐版本（大数据用，避免经典版递归过深）
static void checkFastVersions(const vector<int>& in, const string& tag) {
    vector<int> expect = in;
    std::sort(expect.begin(), expect.end());

    vector<int> r2 = runCode01(Code01_QuickSort::quickSort2, in);
    vector<int> r4 = runCode02(Code02_QuickSort::quickSort2, in);

    if (r2 != expect) fail(tag + " Code01.quickSort2 结果错");
    if (r4 != expect) fail(tag + " Code02.quickSort2 结果错");
    checkSorted(r2, tag + " Code01.quickSort2");
    checkSorted(r4, tag + " Code02.quickSort2");
    checks++;
}

int main() {
    ios::sync_with_stdio(false);

    // ---------- 0. 空 / 单元素 / 两元素 ----------
    checkAllVersions({}, "空数组");
    checkAllVersions({5}, "单元素");
    checkAllVersions({2, 1}, "两元素逆序");
    checkAllVersions({1, 2}, "两元素有序");
    checkAllVersions({7, 7}, "两元素相同");

    // ---------- 1. 小数组随机对拍 ----------
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)(rng() % 60);
        int bound = (iter % 3 == 0) ? 3 : (iter % 3 == 1 ? 20 : 1000000007);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int)(rng() % (unsigned)bound) - bound / 2;
        }
        checkAllVersions(a, "随机小数组#" + to_string(iter));
    }

    // ---------- 2. 中等规模重复值（对拍） ----------
    for (int iter = 0; iter < 50; iter++) {
        int n = 200 + (int)(rng() % 800);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int)(rng() % 5);  // 极端重复
        }
        checkAllVersions(a, "重复值中等#" + to_string(iter));
    }

    // ---------- 3. 最大数据边界 n = 100000 ----------
    const int N = 100000;

    {   // 全相同：经典版会退化成 O(n) 层递归，这里只验推荐版
        vector<int> a(N, 42);
        checkFastVersions(a, "边界-全相同");
    }
    {   // 已经升序
        vector<int> a(N);
        for (int i = 0; i < N; i++) a[i] = i;
        checkFastVersions(a, "边界-升序");
    }
    {   // 已经降序
        vector<int> a(N);
        for (int i = 0; i < N; i++) a[i] = N - i;
        checkFastVersions(a, "边界-降序");
    }
    {   // 随机大数组（取满 int 范围两侧）
        vector<int> a(N);
        for (int i = 0; i < N; i++) {
            a[i] = (int)(rng() % 2000000001u) - 1000000000;
        }
        // checkFastVersions 内部已经与 std::sort 全等比较，并检查了有序
        checkFastVersions(a, "边界-随机大");
    }
    {   // 只有两个不同值的大数组
        vector<int> a(N);
        for (int i = 0; i < N; i++) a[i] = (int)(rng() & 1u);
        checkFastVersions(a, "边界-两值");
    }

    // ---------- 4. Code02.sortArray 的大数据入口 ----------
    {
        vector<int> a(N);
        for (int i = 0; i < N; i++) a[i] = (int)(rng() % 1000);
        vector<int> expect = a;
        std::sort(expect.begin(), expect.end());
        if (Code02_QuickSort::sortArray(a) != expect) fail("边界-sortArray 结果错");
        checks++;
    }

    cout << "all pass (" << checks << " 组检查)\n";
    return 0;
}