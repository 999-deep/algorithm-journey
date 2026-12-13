// ============================================================
// 第 021 集【必备】归并排序  ·  对拍与边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe  -> 必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_MergeSort.cpp"
#include "Code02_MergeSort.cpp"

#include <random>

static mt19937 rng(20211211u);

static int rndInt(int lo, int hi) {
    return lo + (int) (rng() % (unsigned long long) (hi - lo + 1));
}

// 小数组：两个版本都跟 std::sort 对拍
static void testCode01Small() {
    for (int round = 0; round < 3000; round++) {
        int n = rndInt(1, 200);
        vector<int> base(n);
        int mode = round % 4;
        for (int i = 0; i < n; i++) {
            if (mode == 0) base[i] = rndInt(-1000, 1000);
            else if (mode == 1) base[i] = rndInt(-3, 3);          // 大量重复
            else if (mode == 2) base[i] = i - n / 2;              // 已升序
            else base[i] = n - i;                                  // 逆序
        }
        vector<int> expect = base;
        sort(expect.begin(), expect.end());

        Code01_MergeSort::n = n;
        for (int i = 0; i < n; i++) Code01_MergeSort::arr[i] = base[i];
        Code01_MergeSort::mergeSort1(0, n - 1);
        for (int i = 0; i < n; i++) {
            if (Code01_MergeSort::arr[i] != expect[i]) {
                printf("Code01 mergeSort1 FAIL round=%d n=%d i=%d\n", round, n, i);
                exit(1);
            }
        }

        for (int i = 0; i < n; i++) Code01_MergeSort::arr[i] = base[i];
        Code01_MergeSort::mergeSort2();
        for (int i = 0; i < n; i++) {
            if (Code01_MergeSort::arr[i] != expect[i]) {
                printf("Code01 mergeSort2 FAIL round=%d n=%d i=%d\n", round, n, i);
                exit(1);
            }
        }
    }
}

// 最大数据：P1177 的 n <= 100000
static void testCode01Max() {
    const int n = 100000;
    vector<int> base(n);
    for (int i = 0; i < n; i++) base[i] = rndInt(0, 1000000000);
    vector<int> expect = base;
    sort(expect.begin(), expect.end());

    Code01_MergeSort::n = n;
    for (int i = 0; i < n; i++) Code01_MergeSort::arr[i] = base[i];
    Code01_MergeSort::mergeSort2();
    for (int i = 0; i < n; i++) {
        if (Code01_MergeSort::arr[i] != expect[i]) {
            printf("Code01 max FAIL i=%d\n", i);
            exit(1);
        }
    }

    // 再验一次递归版（同一批数据）
    for (int i = 0; i < n; i++) Code01_MergeSort::arr[i] = base[i];
    Code01_MergeSort::mergeSort1(0, n - 1);
    for (int i = 0; i < n; i++) {
        if (Code01_MergeSort::arr[i] != expect[i]) {
            printf("Code01 max recursive FAIL i=%d\n", i);
            exit(1);
        }
    }
}

// LeetCode 912：小数组对拍两个版本
static void testCode02Small() {
    for (int round = 0; round < 2000; round++) {
        int n = rndInt(1, 200);
        vector<int> base(n);
        for (int i = 0; i < n; i++) base[i] = rndInt(-50000, 50000);
        vector<int> expect = base;
        sort(expect.begin(), expect.end());

        vector<int> v1 = base;
        Code02_MergeSort::mergeSort1(v1);
        if (v1 != expect) {
            printf("Code02 mergeSort1 FAIL round=%d n=%d\n", round, n);
            exit(1);
        }

        vector<int> v2 = base;
        Code02_MergeSort::mergeSort2(v2);
        if (v2 != expect) {
            printf("Code02 mergeSort2 FAIL round=%d n=%d\n", round, n);
            exit(1);
        }

        vector<int> v3 = base;
        vector<int> ret = Code02_MergeSort::sortArray(v3);
        if (ret != expect) {
            printf("Code02 sortArray FAIL round=%d n=%d\n", round, n);
            exit(1);
        }
    }
}

// 最大数据：n <= 50000
static void testCode02Max() {
    const int n = 50000;
    vector<int> base(n);
    for (int i = 0; i < n; i++) base[i] = rndInt(-100000, 100000);
    vector<int> expect = base;
    sort(expect.begin(), expect.end());

    vector<int> v = base;
    vector<int> ret = Code02_MergeSort::sortArray(v);
    if (ret != expect) {
        printf("Code02 max FAIL\n");
        exit(1);
    }

    // 单元素 / 两个元素 / 全相等等极端形状
    vector<int> one{7};
    if (Code02_MergeSort::sortArray(one) != vector<int>{7}) {
        printf("Code02 single FAIL\n");
        exit(1);
    }
    vector<int> two{9, -9};
    if (Code02_MergeSort::sortArray(two) != (vector<int>{-9, 9})) {
        printf("Code02 two FAIL\n");
        exit(1);
    }
    vector<int> same(50000, 42);
    if (Code02_MergeSort::sortArray(same) != same) {
        printf("Code02 same FAIL\n");
        exit(1);
    }
    // 已排好序的 50000 个，非递归版会让最后一步「只剩一组」走 break 分支
    vector<int> sortedArr(n);
    for (int i = 0; i < n; i++) sortedArr[i] = i;
    vector<int> sortedRet = Code02_MergeSort::sortArray(sortedArr);
    if (sortedRet != sortedArr) {
        printf("Code02 sorted FAIL\n");
        exit(1);
    }
}

int main() {
    testCode01Small();
    testCode01Max();
    testCode02Small();
    testCode02Max();
    printf("all pass\n");
    return 0;
}