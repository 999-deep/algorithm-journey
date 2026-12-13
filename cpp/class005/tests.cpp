// ============================================================
// 第 005 集【入门】对数器-验证的重要手段  ·  tests.cpp
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 作用：把 Validator.cpp 里的三个排序拉出来，与 std::sort 暴力对拍，
//       再做最大数据边界、退化数组、辅助函数语义检查。
// ============================================================
#define NO_MAIN
#include "Validator.cpp"

#include <random>

// 简易断言：失败就打印现场并退出，成功不吭声
static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAILED: " << what << endl;
        exit(1);
    }
}

// 三个排序 + std::sort 四方对拍，返回是否全部一致
static bool crossCheck(const vector<int>& raw) {
    vector<int> a = raw, b = raw, c = raw, d = raw;
    Validator::selectionSort(a);
    Validator::bubbleSort(b);
    Validator::insertionSort(c);
    sort(d.begin(), d.end());

    if (!(a == d)) return false;
    if (!(b == d)) return false;
    if (!(c == d)) return false;
    // 排序结果必须有序
    if (!is_sorted(a.begin(), a.end())) return false;
    if (!is_sorted(b.begin(), b.end())) return false;
    if (!is_sorted(c.begin(), c.end())) return false;
    // 排序必须是原数组的一个排列（元素多重集不变）
    vector<int> s1 = raw, s2 = d;
    sort(s1.begin(), s1.end());
    if (!(s1 == s2)) return false;
    return true;
}

int main() {
    mt19937_64 rng(20261211);

    // ---------- 1. 小数据：长度 0~8、值域 1~4，大量随机对拍 ----------
    // 小值域会频繁造出大量重复元素，专门压相等元素的处理
    for (int trial = 0; trial < 20000; trial++) {
        int n = (int)(rng() % 9);      // 0..8
        int v = (int)(rng() % 4) + 1;  // 1..4
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = (int)(rng() % v) + 1;
        }
        check(crossCheck(arr), "小数据对拍 n=" + to_string(n) + " v=" + to_string(v));
    }

    // ---------- 2. 中数据：长度 0~60、值域 1~1000 ----------
    for (int trial = 0; trial < 5000; trial++) {
        int n = (int)(rng() % 61);
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = (int)(rng() % 1000) + 1;
        }
        check(crossCheck(arr), "中数据对拍 n=" + to_string(n));
    }

    // ---------- 3. 最大数据边界：长度 200、值域 1~1000 ----------
    // 原 Java 的 N=200、V=1000 就是这里的上界，跑足够多轮
    for (int trial = 0; trial < 3000; trial++) {
        vector<int> arr(200);
        for (int i = 0; i < 200; i++) {
            arr[i] = (int)(rng() % 1000) + 1;
        }
        check(crossCheck(arr), "最大数据对拍 trial=" + to_string(trial));
    }

    // ---------- 4. 退化 / 边界形态 ----------
    // 空数组
    check(crossCheck({}), "空数组");
    // 单元素
    check(crossCheck({ 7 }), "单元素");
    // 两元素：正序、逆序
    check(crossCheck({ 1, 2 }), "两元素正序");
    check(crossCheck({ 2, 1 }), "两元素逆序");
    // 全部相等（200 个 1）
    {
        vector<int> arr(200, 1);
        check(crossCheck(arr), "全相等 200 个 1");
        // 全相等时排序不能改动数组
        vector<int> t = arr;
        Validator::insertionSort(t);
        check(t == arr, "全相等时插入排序不改动数组");
    }
    // 已经升序
    {
        vector<int> arr(200);
        for (int i = 0; i < 200; i++) arr[i] = i + 1;
        check(crossCheck(arr), "升序 200");
    }
    // 完全逆序
    {
        vector<int> arr(200);
        for (int i = 0; i < 200; i++) arr[i] = 200 - i;
        check(crossCheck(arr), "逆序 200");
    }
    // 只有两个不同值（大量重复 + 只有一次交换机会）
    {
        vector<int> arr(200);
        for (int i = 0; i < 200; i++) arr[i] = (i % 2) ? 1000 : 1;
        check(crossCheck(arr), "两值交替 200");
    }
    // 只有一个元素位置不对（逆序对最少的情况）
    {
        vector<int> arr(200);
        for (int i = 0; i < 200; i++) arr[i] = i + 1;
        swap(arr[0], arr[199]);
        check(crossCheck(arr), "仅首尾交换");
    }

    // ---------- 5. randomArray 的取值与长度 ----------
    for (int trial = 0; trial < 5000; trial++) {
        int n = (int)(rng() % 201);          // 0..200
        int v = (int)(rng() % 1000) + 1;     // 1..1000
        vector<int> arr = Validator::randomArray(n, v);
        check((int)arr.size() == n, "randomArray 长度");
        for (int x : arr) {
            check(x >= 1 && x <= v, "randomArray 取值在 [1,V]");
        }
    }
    // V=1 时只能全 1
    {
        vector<int> arr = Validator::randomArray(200, 1);
        for (int x : arr) check(x == 1, "V=1 时取值恒为 1");
    }

    // ---------- 6. copyArray / sameArray 语义 ----------
    {
        vector<int> src = { 3, 1, 4, 1, 5 };
        vector<int> cp = Validator::copyArray(src);
        check(cp == src, "copyArray 内容一致");
        // 深拷贝：改副本不影响原数组
        cp[0] = 999;
        check(src[0] == 3, "copyArray 是深拷贝");

        check(Validator::sameArray({}, {}), "sameArray 两个空数组");
        check(Validator::sameArray(src, src), "sameArray 自己和自己");
        check(!Validator::sameArray(src, cp), "sameArray 内容不同返回 false");
        check(!Validator::sameArray({ 1, 2 }, { 1, 2, 3 }), "sameArray 长度不同返回 false");
        check(!Validator::sameArray({ 1, 2, 3 }, { 1, 2 }), "sameArray 长度不同返回 false(反)");
    }

    // ---------- 7. 复刻 original main 的三方对拍（缩小轮数，跑得快） ----------
    {
        int N = 200, V = 1000, testTimes = 2000;
        for (int i = 0; i < testTimes; i++) {
            int n = Validator::randInt(N);
            vector<int> arr = Validator::randomArray(n, V);
            vector<int> arr1 = Validator::copyArray(arr);
            vector<int> arr2 = Validator::copyArray(arr);
            vector<int> arr3 = Validator::copyArray(arr);
            Validator::selectionSort(arr1);
            Validator::bubbleSort(arr2);
            Validator::insertionSort(arr3);
            check(Validator::sameArray(arr1, arr2), "main 流程：选择 == 冒泡");
            check(Validator::sameArray(arr1, arr3), "main 流程：选择 == 插入");
        }
    }

    cout << "all pass" << endl;
    return 0;
}