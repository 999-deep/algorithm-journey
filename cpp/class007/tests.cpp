// ============================================================
// 007【入门】时间复杂度和空间复杂度  ·  tests
// 对拍 + 边界检查：
//   1) swap 正确性
//   2) bubbleSort 与 std::sort 随机对拍（含大量重复值、已排序、逆序、空数组）
//   3) arrayListDemo 的增改查语义（[5,4,9] -> 下标1 改成 6）
//   4) randomAdjacentDifferent：长度、值域、相邻不等三个不变量 + v<2 的退化
//   5) divLoops 的内层次数：小数据暴力对拍、大边界用 O(sqrt N) 块状公式独立验证
//   6) squareLoops 的内层次数 == N(N+1)/2（等差数列）
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Complexity.cpp"

using namespace std;

static int checks = 0;

static void check(bool cond, const string& what) {
    checks++;
    if (!cond) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
}

// 暴力统计调和级数循环的内层次数：直接双循环，O(N log N)
static long long bruteDivCount(int N) {
    long long c = 0;
    for (int i = 1; i <= N; i++) {
        for (int j = i; j <= N; j += i) {
            c++;
        }
    }
    return c;
}

// 独立实现：按商分块，O(sqrt N) 求出 sum_{i=1..N} floor(N/i)
// 同一个量用完全不同的算法再算一遍，避免“自己验自己”
static long long blockDivCount(long long N) {
    long long s = 0;
    long long i = 1;
    while (i <= N) {
        long long q = N / i;
        long long last = N / q;
        s += q * (last - i + 1);
        i = last + 1;
    }
    return s;
}

// 生成随机数组
static vector<int> randomVec(int n, int v, mt19937& rng) {
    vector<int> a((size_t)n);
    for (int i = 0; i < n; i++) {
        a[i] = (int)(rng() % (unsigned)v);
    }
    return a;
}

int main() {
    mt19937 rng(20260707u);

    // ---------- 1. swap ----------
    {
        vector<int> a = {1, 2, 3};
        Complexity::swap(a, 0, 2);
        check(a[0] == 3 && a[1] == 2 && a[2] == 1, "swap 首尾");
        Complexity::swap(a, 1, 1);
        check(a[0] == 3 && a[1] == 2 && a[2] == 1, "swap 自己和自己");
    }

    // ---------- 2. bubbleSort 对拍 ----------
    {
        // 空数组 / 单元素：不能越界
        vector<int> empty;
        Complexity::bubbleSort(empty);
        check(empty.empty(), "bubbleSort 空数组");

        vector<int> one = {7};
        Complexity::bubbleSort(one);
        check(one.size() == 1 && one[0] == 7, "bubbleSort 单元素");

        int sizes[] = {2, 3, 4, 5, 8, 16, 33, 100, 257, 1000, 2000};
        for (int sz : sizes) {
            for (int round = 0; round < 40; round++) {
                // 值域从很小（大量重复）到较大（几乎全不同）
                int vals[] = {1, 2, 3, 5, 10, 1000, 1000000000};
                for (int v : vals) {
                    vector<int> a = randomVec(sz, v, rng);
                    vector<int> expected = a;
                    std::sort(expected.begin(), expected.end());
                    Complexity::bubbleSort(a);
                    check(a == expected, "bubbleSort 随机对拍 size=" + to_string(sz) +
                                            " v=" + to_string(v));
                }
            }
        }

        // 已排序（最好情况）
        {
            vector<int> a((size_t)500);
            for (int i = 0; i < 500; i++) a[(size_t)i] = i;
            vector<int> expected = a;
            Complexity::bubbleSort(a);
            check(a == expected, "bubbleSort 已升序");
        }
        // 逆序（最坏情况）
        {
            vector<int> a((size_t)500);
            for (int i = 0; i < 500; i++) a[(size_t)i] = 500 - i;
            vector<int> expected = a;
            std::sort(expected.begin(), expected.end());
            Complexity::bubbleSort(a);
            check(a == expected, "bubbleSort 逆序");
        }
        // 全相等
        {
            vector<int> a((size_t)300, 42);
            Complexity::bubbleSort(a);
            bool ok = true;
            for (int x : a) ok = ok && (x == 42);
            check(ok, "bubbleSort 全相等");
        }
        // 含 INT_MIN / INT_MAX，验证没有溢出式比较
        {
            vector<int> a = {INT_MAX, INT_MIN, 0, INT_MAX, INT_MIN};
            vector<int> expected = a;
            std::sort(expected.begin(), expected.end());
            Complexity::bubbleSort(a);
            check(a == expected, "bubbleSort 极值");
        }
    }

    // ---------- 3. ArrayList 语义 ----------
    {
        vector<int> a = Complexity::arrayListDemo();
        check(a.size() == 3, "arrayListDemo 长度");
        check(a[0] == 5 && a[1] == 6 && a[2] == 9, "arrayListDemo set(1,6) 之后是 5 6 9");
        // 动态数组均摊 O(1)：连续 push_back 后容量足够，元素顺序不乱
        vector<int> b;
        for (int i = 0; i < 10000; i++) b.push_back(i);
        bool ok = b.size() == 10000;
        for (int i = 0; i < 10000 && ok; i++) ok = (b[(size_t)i] == i);
        check(ok, "vector push_back 顺序");
    }

    // ---------- 4. 相邻不等的随机数组 ----------
    {
        check(Complexity::randomAdjacentDifferent(0, 4, rng).empty(), "n=0 返回空");
        for (int n : {1, 2, 3, 10, 100, 1000}) {
            for (int v = 2; v <= 6; v++) {
                for (int round = 0; round < 20; round++) {
                    vector<int> a = Complexity::randomAdjacentDifferent(n, v, rng);
                    check((int)a.size() == n, "相邻不等数组长度");
                    bool ok = true;
                    for (int i = 0; i < n; i++) {
                        ok = ok && a[(size_t)i] >= 0 && a[(size_t)i] < v;
                        if (i > 0) ok = ok && a[(size_t)i] != a[(size_t)i - 1];
                    }
                    check(ok, "相邻不等数组 值域+相邻不等 n=" + to_string(n) +
                                  " v=" + to_string(v));
                }
            }
        }
        // v < 2 原版会死循环，这里退化为全 0
        vector<int> deg = Complexity::randomAdjacentDifferent(20, 1, rng);
        bool degOk = (int)deg.size() == 20;
        for (int x : deg) degOk = degOk && (x == 0);
        check(degOk, "v=1 退化为全 0（不死循环）");
    }

    // ---------- 5. 调和级数内层次数 ----------
    {
        for (int N : {1, 2, 3, 4, 5, 7, 10, 16, 100, 999, 1000, 2000}) {
            long long brute = bruteDivCount(N);
            check(Complexity::divLoops(N) == brute,
                  "divLoops 与暴力一致 N=" + to_string(N));
            check(blockDivCount(N) == brute,
                  "块状公式与暴力一致 N=" + to_string(N));
        }
        // 大边界：题目演示用的 N = 200000
        int N = 200000;
        long long got = Complexity::divLoops(N);
        check(got == blockDivCount(N), "divLoops N=200000 与 O(sqrt N) 公式一致");
        // 数量级校验：N log N 量级（ln N ≈ 12.2，实际 sum ≈ N ln N + (2γ-1)N 左右）
        check(got > (long long)N && got < (long long)N * 20,
              "divLoops N=200000 落在 N 与 20N 之间");
        cout << "divLoops(200000) = " << got << "\n";
    }

    // ---------- 6. 等差数列内层次数 ----------
    {
        for (int N : {0, 1, 2, 10, 100, 1000, 5000}) {
            long long expect = (long long)N * (N + 1) / 2;
            check(Complexity::squareLoops(N) == expect,
                  "squareLoops == N(N+1)/2, N=" + to_string(N));
        }
        // 中间规模：O(N^2) 真的跑完，顺带确认没有溢出（N=20000 -> 2e8 次）
        check(Complexity::squareLoops(20000) == (long long)20000 * 20001 / 2,
              "squareLoops 20000");
    }

    cout << "checks = " << checks << "\n";
    cout << "all pass\n";
    return 0;
}