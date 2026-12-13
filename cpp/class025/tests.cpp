// ============================================================
// 第 025 集 tests.cpp —— 堆结构和堆排序（Code01 / Code02 全部版本）
//   1) 小数据暴力对拍：四种排序入口（ACM 版 / 填函数版 × 两种建堆）全部与 std::sort 对比
//   2) 堆不变量检查：建堆结束后单独验证「父亲 >= 孩子」
//   3) 特殊形态：全相同、只有两个值、已升序、已降序、极值 INT_MIN/INT_MAX
//   4) 大边界：n = 100000（洛谷 P1177 上限），随机/有序/逆序/全等
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_HeapSort.cpp"
#include "Code02_HeapSort.cpp"

static mt19937_64 gen(20251211);

static void fail(const string& tag, const vector<int>& got, const vector<int>& want) {
    cerr << "MISMATCH [" << tag << "] n=" << want.size() << "\n";
    cerr << "  got : ";
    for (int i = 0; i < (int)got.size() && i < 12; i++) cerr << got[i] << " ";
    cerr << "\n  want: ";
    for (int i = 0; i < (int)want.size() && i < 12; i++) cerr << want[i] << " ";
    cerr << "\n";
    exit(1);
}

// ---------- 用 Code01（ACM 版，全局数组）跑指定排序 ----------
static vector<int> runCode01(const vector<int>& a, int version) {
    int n = (int)a.size();
    if (n > Code01_HeapSort::MAXN) {
        cerr << "n too large for MAXN\n";
        exit(1);
    }
    Code01_HeapSort::n = n;
    for (int i = 0; i < n; i++) Code01_HeapSort::arr[i] = a[i];
    if (version == 1) Code01_HeapSort::heapSort1();
    else Code01_HeapSort::heapSort2();
    vector<int> out(n);
    for (int i = 0; i < n; i++) out[i] = Code01_HeapSort::arr[i];
    return out;
}

// ---------- 用 Code02（填函数版，vector）跑指定排序 ----------
static vector<int> runCode02(const vector<int>& a, int version) {
    vector<int> work = a;
    if (version == 0) {
        return Code02_HeapSort::sortArray(work);   // 原方法默认走 heapSort2
    } else if (version == 1) {
        Code02_HeapSort::heapSort1(work);
    } else {
        Code02_HeapSort::heapSort2(work);
    }
    return work;
}

static void checkAll(const vector<int>& a, const string& tag) {
    vector<int> want = a;
    sort(want.begin(), want.end());

    if (runCode01(a, 1) != want) fail(tag + "/Code01-heapSort1", runCode01(a, 1), want);
    if (runCode01(a, 2) != want) fail(tag + "/Code01-heapSort2", runCode01(a, 2), want);
    if (runCode02(a, 0) != want) fail(tag + "/Code02-sortArray", runCode02(a, 0), want);
    if (runCode02(a, 1) != want) fail(tag + "/Code02-heapSort1", runCode02(a, 1), want);
    if (runCode02(a, 2) != want) fail(tag + "/Code02-heapSort2", runCode02(a, 2), want);
}

// ---------- 堆不变量：建堆后每个父亲都不小于孩子 ----------
static void checkHeapInvariant(const vector<int>& a, const string& tag) {
    vector<int> work = a;
    int n = (int)work.size();
    for (int i = n - 1; i >= 0; i--) Code02_HeapSort::heapify(work, i, n);
    for (int i = 1; i < n; i++) {
        if (work[(i - 1) / 2] < work[i]) {
            cerr << "HEAP INVARIANT BROKEN [" << tag << "] i=" << i
                 << " parent=" << work[(i - 1) / 2] << " child=" << work[i] << "\n";
            exit(1);
        }
    }
    // 另外验证 heapInsert 建堆路径（从顶到底）也满足不变量
    vector<int> w2 = a;
    for (int i = 0; i < n; i++) Code02_HeapSort::heapInsert(w2, i);
    for (int i = 1; i < n; i++) {
        if (w2[(i - 1) / 2] < w2[i]) {
            cerr << "HEAP INVARIANT BROKEN (insert path) [" << tag << "] i=" << i << "\n";
            exit(1);
        }
    }
}

// ---------- 小数据随机生成 ----------
static vector<int> randomVec(int n, int lo, int hi) {
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = lo + (int)(gen() % (uint64_t)(hi - lo + 1));
    return a;
}

int main() {
    ios::sync_with_stdio(false);

    // ---- 1) 小数据暴力对拍：值域宽，n 从 0 到 30 ----
    for (int round = 0; round < 400; round++) {
        int n = (int)(gen() % 31);
        checkAll(randomVec(n, -1000, 1000), "small-wide");
    }

    // ---- 2) 大量重复值：只有 3 种取值 ----
    for (int round = 0; round < 300; round++) {
        int n = (int)(gen() % 41);
        checkAll(randomVec(n, -1, 1), "duplicate-heavy");
    }

    // ---- 3) 全相同 / 只有两个值 / 已升序 / 已降序 ----
    for (int n : {0, 1, 2, 3, 7, 64, 1000, 5000}) {
        checkAll(vector<int>(n, 7), "all-equal");
        vector<int> two(n);
        for (int i = 0; i < n; i++) two[i] = (i & 1) ? 100 : -100;
        checkAll(two, "two-values");

        vector<int> inc(n), dec(n);
        for (int i = 0; i < n; i++) { inc[i] = i * 3 - n; dec[i] = n - i * 3; }
        checkAll(inc, "sorted-up");
        checkAll(dec, "sorted-down");
    }

    // ---- 4) 极值：INT_MIN / INT_MAX，检查比较与交换不溢出 ----
    {
        vector<int> a = {INT_MIN, INT_MAX, 0, -1, 1, INT_MAX, INT_MIN, 42};
        checkAll(a, "extreme");
        checkAll({INT_MIN}, "extreme-single-min");
        checkAll({INT_MAX}, "extreme-single-max");
    }

    // ---- 5) 堆不变量：建堆完必须是大根堆 ----
    for (int round = 0; round < 300; round++) {
        int n = 1 + (int)(gen() % 40);
        checkHeapInvariant(randomVec(n, -50, 50), "invariant-small");
    }
    for (int rounds = 0; rounds < 20; rounds++) {
        checkHeapInvariant(randomVec(1000, -1000000, 1000000), "invariant-mid");
    }
    checkHeapInvariant(vector<int>(999, 5), "invariant-all-equal");
    {
        vector<int> inc(999), dec(999);
        for (int i = 0; i < 999; i++) { inc[i] = i; dec[i] = 998 - i; }
        checkHeapInvariant(inc, "invariant-sorted-up");
        checkHeapInvariant(dec, "invariant-sorted-down");
    }

    // ---- 6) 大边界 n = 100000（P1177 上限） ----
    {
        const int N = 100000;
        checkAll(randomVec(N, -1000000000, 1000000000), "big-random");
        checkAll(randomVec(N, 0, 1), "big-binary");
        checkAll(vector<int>(N, INT_MIN), "big-all-min");
        checkAll(vector<int>(N, -12345), "big-all-equal");

        vector<int> inc(N), dec(N);
        for (int i = 0; i < N; i++) { inc[i] = i - N / 2; dec[i] = N / 2 - i; }
        checkAll(inc, "big-sorted-up");
        checkAll(dec, "big-sorted-down");

        // 交替极值，专挑兄弟节点比较的分支
        vector<int> alt(N);
        for (int i = 0; i < N; i++) alt[i] = (i & 1) ? INT_MAX : INT_MIN;
        checkAll(alt, "big-alternating-extremes");

        checkHeapInvariant(randomVec(N, -1000000000, 1000000000), "invariant-big");
    }

    cout << "all pass\n";
    return 0;
}