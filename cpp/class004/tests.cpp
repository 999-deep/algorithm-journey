// class004 对拍与边界测试：选择 / 冒泡 / 插入排序
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
#define NO_MAIN
#include "SelectBubbleInsert.cpp"

#include <random>
#include <chrono>

using namespace std;
using SBI = SelectBubbleInsert;

static mt19937 rng(20261211u);

static vector<int> randArr(int n, int lo, int hi) {
    vector<int> a(n);
    uniform_int_distribution<int> d(lo, hi);
    for (int i = 0; i < n; i++) a[i] = d(rng);
    return a;
}

// 三个排序函数放到数组里，统一对拍
static const vector<pair<const char*, void (*)(vector<int>&)>> SORTS = {
    {"selectionSort", SBI::selectionSort},
    {"bubbleSort",    SBI::bubbleSort},
    {"insertionSort", SBI::insertionSort},
};

static void checkEq(const vector<int>& got, const vector<int>& want, const string& tag) {
    if (got != want) {
        cout << "FAIL " << tag << "\n  got :";
        for (int x : got) cout << ' ' << x;
        cout << "\n  want:";
        for (int x : want) cout << ' ' << x;
        cout << '\n';
        exit(1);
    }
}

// 1) 小规模全排列枚举：n = 0..7，值域 [0,3]，覆盖大量重复元素
static void exhaustiveSmall() {
    for (int n = 0; n <= 7; n++) {
        vector<int> a(n, 0);
        long long total = 1;
        for (int i = 0; i < n; i++) total *= 4;
        for (long long code = 0; code < total; code++) {
            long long t = code;
            for (int i = 0; i < n; i++) { a[i] = (int)(t % 4); t /= 4; }
            vector<int> want = a;
            sort(want.begin(), want.end());
            for (auto& [name, f] : SORTS) {
                vector<int> b = a;
                f(b);
                checkEq(b, want, string("exhaustive n=") + to_string(n) + " " + name);
            }
        }
    }
    cout << "exhaustive small (n<=7, values 0..3) ok\n";
}

// 2) 随机对拍：n 从 0 到 300，值域含负数与重复
static void randomFuzz() {
    for (int round = 0; round < 3000; round++) {
        int n = (int)(rng() % 301);
        int lo = -(int)(rng() % 1000), hi = (int)(rng() % 1000);
        if (lo > hi) swap(lo, hi);
        vector<int> a = randArr(n, lo, hi);
        vector<int> want = a;
        sort(want.begin(), want.end());
        for (auto& [name, f] : SORTS) {
            vector<int> b = a;
            f(b);
            checkEq(b, want, string("random round=") + to_string(round) + " " + name);
        }
    }
    cout << "random fuzz (3000 rounds, n<=300) ok\n";
}

// 3) 结构性边界：空、单元素、全等、已升序、已降序、含 INT_MIN/INT_MAX
static void structuredEdges() {
    vector<vector<int>> cases = {
        {},
        {7},
        {2, 1},
        {1, 1},
        {5, 5, 5, 5, 5, 5},
        {1, 2, 3, 4, 5, 6, 7, 8},
        {8, 7, 6, 5, 4, 3, 2, 1},
        {INT_MAX, INT_MIN, 0, INT_MAX, INT_MIN},
        {0, INT_MIN, INT_MAX, 0, -1, 1},
    };
    for (auto& a : cases) {
        vector<int> want = a;
        sort(want.begin(), want.end());
        for (auto& [name, f] : SORTS) {
            vector<int> b = a;
            f(b);
            checkEq(b, want, string("edge ") + name);
        }
    }
    cout << "structured edges (empty/equal/sorted/reverse/INT_*) ok\n";
}

// 4) 插入排序的稳定性：把 (值, 原下标) 打包成一个 int，值相同的必须保持原相对顺序
static void insertionStable() {
    for (int round = 0; round < 300; round++) {
        int n = 1 + (int)(rng() % 60);
        vector<int> keys(n);
        for (int i = 0; i < n; i++) {
            int v = (int)(rng() % 5);                 // 值域很小，必然出现相等
            keys[i] = (v + 100) * 1000 + i;           // 低 3 位存原下标
        }
        vector<int> b = keys;
        SBI::insertionSort(b);
        for (int i = 1; i < n; i++) {
            if (b[i - 1] > b[i]) { cout << "FAIL insertion sort not sorted\n"; exit(1); }
            int v0 = b[i - 1] / 1000, v1 = b[i] / 1000;
            if (v0 == v1 && b[i - 1] % 1000 > b[i] % 1000) {
                cout << "FAIL insertion sort not stable\n"; exit(1);
            }
        }
    }
    cout << "insertion sort stability ok\n";
}

// 5) 较大规模（O(n^2) 的实际上限）：n = 5000，随机 + 全等 + 逆序
static void largeBoundary() {
    auto t0 = chrono::steady_clock::now();
    vector<vector<int>> cases = {
        randArr(5000, -1000000, 1000000),
        vector<int>(5000, 42),
        vector<int>(5000, 0),
    };
    for (int i = 0; i < 5000; i++) cases[2][i] = 5000 - i;
    for (auto& a : cases) {
        vector<int> want = a;
        sort(want.begin(), want.end());
        for (auto& [name, f] : SORTS) {
            vector<int> b = a;
            f(b);
            checkEq(b, want, string("large n=5000 ") + name);
        }
    }
    auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
    cout << "large boundary n=5000 (random/equal/reverse) ok, " << ms << " ms\n";
}

// 6) 幂等性：排好的数组再排一次不变
static void idempotent() {
    for (int round = 0; round < 200; round++) {
        vector<int> a = randArr(1 + (int)(rng() % 50), -50, 50);
        for (auto& [name, f] : SORTS) {
            f(a);
            vector<int> once = a;
            f(a);
            checkEq(a, once, string("idempotent ") + name);
        }
    }
    cout << "idempotent (sort twice) ok\n";
}

int main() {
    exhaustiveSmall();
    randomFuzz();
    structuredEdges();
    insertionStable();
    largeBoundary();
    idempotent();
    cout << "all pass\n";
    return 0;
}