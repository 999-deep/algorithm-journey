// ============================================================
// 第 024 集 tests.cpp —— 随机选择算法（RandomizedSelect）
//   1) 小数据暴力对拍：与 std::sort 的结果逐一对拍
//   2) 重复元素极多的数组（荷兰国旗的核心场景）
//   3) 大边界：n = 100000，含全相同、递增、递减、极值
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "RandomizedSelect.cpp"

static mt19937_64 gen(20241211);

static int bruteKth(vector<int> arr, int k) {
    sort(arr.begin(), arr.end());
    return arr[(int)arr.size() - k];
}

static void check(const vector<int>& a, int k, const string& tag) {
    vector<int> work = a;
    int got = RandomizedSelect::findKthLargest(work, k);
    int want = bruteKth(a, k);
    if (got != want) {
        cerr << "MISMATCH [" << tag << "] n=" << a.size() << " k=" << k
             << " got=" << got << " want=" << want << "\n";
        exit(1);
    }
}

int main() {
    ios::sync_with_stdio(false);

    // ---- 1) 小数据暴力对拍：值域较宽，n 从 1 到 30，每个 k 都试 ----
    for (int round = 0; round < 300; round++) {
        int n = 1 + (int)(gen() % 30);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = (int)(gen() % 101) - 50;
        for (int k = 1; k <= n; k++) check(a, k, "small-wide");
    }

    // ---- 2) 重复元素极多：只有 5 种取值，逼出 ==x 的分支 ----
    for (int round = 0; round < 300; round++) {
        int n = 1 + (int)(gen() % 40);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = (int)(gen() % 5) - 2;
        for (int k = 1; k <= n; k++) check(a, k, "duplicate-heavy");
    }

    // ---- 3) 全相同 / 已排序 / 逆序 ----
    {
        vector<int> a(5000, 7);
        for (int k = 1; k <= 5000; k += 499) check(a, k, "all-equal");

        vector<int> inc(5000), dec(5000);
        for (int i = 0; i < 5000; i++) { inc[i] = i; dec[i] = 4999 - i; }
        for (int k = 1; k <= 5000; k += 137) { check(inc, k, "sorted-up"); check(dec, k, "sorted-down"); }
    }

    // ---- 4) 极值：INT_MIN / INT_MAX，检查比较与交换不溢出 ----
    {
        vector<int> a = {INT_MIN, INT_MAX, 0, -1, 1, INT_MIN, INT_MAX};
        for (int k = 1; k <= (int)a.size(); k++) check(a, k, "extreme");
    }

    // ---- 5) 大边界 n = 100000，随机抽查若干 k ----
    {
        const int N = 100000;
        vector<int> a(N);
        for (int i = 0; i < N; i++) a[i] = (int)(gen() % 2000000001ULL) - 1000000000;
        for (int k : {1, 2, N / 3, N / 2, N - 1, N}) check(a, k, "big-random");

        vector<int> same(N, -12345);
        for (int k : {1, N / 2, N}) check(same, k, "big-all-equal");

        vector<int> inc(N);
        for (int i = 0; i < N; i++) inc[i] = i - N / 2;
        for (int k : {1, N / 4, N / 2, N}) check(inc, k, "big-sorted-up");
    }

    // ---- 6) 单元素边界 ----
    {
        vector<int> a = {42};
        check(a, 1, "single");
    }

    cout << "all pass\n";
    return 0;
}