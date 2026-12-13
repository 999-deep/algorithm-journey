// ============================================================
// class020 测试：GetMaxValue（递归求数组最大值）
//   #define NO_MAIN 后 include 本集所有 cpp，做下面 5 组检查：
//   1) 暴力对拍：随机长度 1~200、值覆盖 INT_MIN/INT_MAX 的数组，
//      与 std::max_element 逐个比对
//   2) 独立实现交叉验证：用显式栈模拟同一套「二分后左右各递归一次」
//      的过程（不写递归），两种写法答案必须相同
//   3) 递归结构不变量：递归树的结点数必须是 2n-1
//      （n 个叶子 + n-1 个内部结点，对应 T(n)=2T(n/2)+O(1) 的展开）
//   4) 形态边界：n=1、全相同、严格递增、严格递减、只含 INT_MIN、只含 INT_MAX
//   5) 大边界：n = 10^6 的随机数组与有序数组，答案对 max_element
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "GetMaxValue.cpp"

#include <cassert>
#include <random>

static mt19937_64 rng(20261211);

// ---------- 2) 显式栈版本：同样的划分，不借助系统栈 ----------
static int refByStack(const vector<int>& arr) {
    if (arr.empty()) return INT_MIN;
    // 栈里存「待处理的区间」，以及一个用来回填结果的 map（区间 -> 最大值）
    vector<pair<int, int>> st;
    map<pair<int, int>, int> got;
    st.push_back({0, (int)arr.size() - 1});
    while (!st.empty()) {
        auto [l, r] = st.back();
        if (l == r) {
            got[{l, r}] = arr[l];
            st.pop_back();
            continue;
        }
        int m = (l + r) / 2;
        bool leftReady = got.count({l, m}) > 0;
        bool rightReady = got.count({m + 1, r}) > 0;
        if (leftReady && rightReady) {
            got[{l, r}] = max(got[{l, m}], got[{m + 1, r}]);
            st.pop_back();
        } else {
            // 先压右再压左，保证左半先算完（顺序不影响结果，只影响遍历次序）
            if (!rightReady) st.push_back({m + 1, r});
            if (!leftReady) st.push_back({l, m});
        }
    }
    return got[{0, (int)arr.size() - 1}];
}

// ---------- 3) 递归结点计数版本（结构和 f 完全一致，只多一个计数） ----------
struct Counter {
    long long nodes = 0;
    int f(const vector<int>& arr, int l, int r) {
        nodes++;
        if (l == r) return arr[l];
        int m = (l + r) / 2;
        int lmax = f(arr, l, m);
        int rmax = f(arr, m + 1, r);
        return max(lmax, rmax);
    }
    int run(const vector<int>& arr) {
        nodes = 0;
        return f(arr, 0, (int)arr.size() - 1);
    }
};

static vector<int> randomArray(int n, bool extreme) {
    vector<int> a(n);
    static const int hot[] = {INT_MIN, INT_MAX, INT_MIN + 1, INT_MAX - 1, 0, -1, 1};
    for (int i = 0; i < n; i++) {
        if (extreme && rng() % 3 == 0) {
            a[i] = hot[rng() % 7];
        } else {
            a[i] = (int)(rng() % 2000001) - 1000000;
        }
    }
    return a;
}

static void check(const vector<int>& a, const char* tag) {
    int want = *max_element(a.begin(), a.end());
    int got1 = GetMaxValue::maxValue(const_cast<vector<int>&>(a));
    int got2 = refByStack(a);
    if (got1 != want || got2 != want) {
        printf("FAIL [%s] n=%d want=%d got=%d ref=%d\n", tag, (int)a.size(), want, got1, got2);
        exit(1);
    }
}

int main() {
    // 1) 随机对拍
    for (int t = 0; t < 20000; t++) {
        int n = 1 + (int)(rng() % 200);
        vector<int> a = randomArray(n, true);
        check(a, "random");
    }
    // 2) + 3) 独立实现 + 结点数不变量
    for (int t = 0; t < 2000; t++) {
        int n = 1 + (int)(rng() % 300);
        vector<int> a = randomArray(n, false);
        Counter c;
        int got = c.run(a);
        int want = *max_element(a.begin(), a.end());
        if (got != want) { printf("FAIL [counter] n=%d\n", n); return 1; }
        if (c.nodes != 2LL * n - 1) {
            printf("FAIL [nodes] n=%d nodes=%lld want=%lld\n", n, c.nodes, 2LL * n - 1);
            return 1;
        }
    }
    // 空数组：本文件补的保护，返回 INT_MIN
    {
        vector<int> empty;
        if (GetMaxValue::maxValue(empty) != INT_MIN) { printf("FAIL [empty]\n"); return 1; }
    }
    // 4) 形态边界
    {
        vector<int> one = {-7};
        check(one, "n=1");
        vector<int> same(1000, 42);
        check(same, "all-same");
        vector<int> asc(1000), desc(1000);
        for (int i = 0; i < 1000; i++) { asc[i] = i; desc[i] = 999 - i; }
        check(asc, "asc");
        check(desc, "desc");
        vector<int> allMin(777, INT_MIN);
        check(allMin, "all-INT_MIN");
        vector<int> allMax(777, INT_MAX);
        check(allMax, "all-INT_MAX");
        vector<int> tailMax(5000, 0);
        tailMax[4999] = INT_MAX;
        check(tailMax, "tail-INT_MAX");
        vector<int> headMin(5000, 0);
        headMin[0] = INT_MIN;
        check(headMin, "head-INT_MIN");
    }
    // 5) 大边界 n = 10^6（递归深度只有 ~20，不会爆栈）
    {
        vector<int> big = randomArray(1000000, true);
        check(big, "n=1e6 random");
        vector<int> bigAsc(1000000);
        for (int i = 0; i < 1000000; i++) bigAsc[i] = i - 500000;
        check(bigAsc, "n=1e6 asc (max at tail)");
        vector<int> bigDesc(1000000);
        for (int i = 0; i < 1000000; i++) bigDesc[i] = 500000 - i;
        check(bigDesc, "n=1e6 desc (max at head)");
    }

    cout << "all pass\n";
    return 0;
}