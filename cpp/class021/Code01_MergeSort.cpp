// ============================================================
// 第 021 集【必备】归并排序  ·  Code01_MergeSort
// 题目：排序（洛谷 P1177 模板题，ACM 练习风格）
//   读入 n 和 n 个整数，从小到大输出。
// 题目链接：https://www.luogu.com.cn/problem/P1177
// 原文件  ：src/class021/Code01_MergeSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MergeSort.cpp -o Code01
// 说明    ：提交洛谷时把 struct 名改成 Main 即可（原 java 注释也这么写）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MergeSort {

    static const int MAXN = 100001;

    inline static int arr[MAXN];
    inline static int help[MAXN];
    inline static int n;

    // 归并排序递归版
    // 假设l...r一共n个数
    // T(n) = 2 * T(n/2) + O(n)
    // a = 2, b = 2, c = 1
    // 根据master公式，时间复杂度O(n * logn)
    // 空间复杂度O(n)
    static void mergeSort1(int l, int r) {
        if (l == r) {
            return;
        }
        int m = (l + r) / 2;
        mergeSort1(l, m);
        mergeSort1(m + 1, r);
        merge(l, m, r);
    }

    // 归并排序非递归版
    // 时间复杂度O(n * logn)
    // 空间复杂度O(n)
    static void mergeSort2() {
        // 一共发生O(logn)次
        for (int l, m, r, step = 1; step < n; step <<= 1) {
            // 内部分组merge，时间复杂度O(n)
            l = 0;
            while (l < n) {
                m = l + step - 1;
                if (m + 1 >= n) {
                    break;
                }
                r = min(l + (step << 1) - 1, n - 1);
                merge(l, m, r);
                l = r + 1;
            }
        }
    }

    // l....r 一共有n个数
    // O(n)
    static void merge(int l, int m, int r) {
        int i = l;
        int a = l;
        int b = m + 1;
        while (a <= m && b <= r) {
            help[i++] = arr[a] <= arr[b] ? arr[a++] : arr[b++];
        }
        // 左侧指针、右侧指针，必有一个越界、另一个不越界
        while (a <= m) {
            help[i++] = arr[a++];
        }
        while (b <= r) {
            help[i++] = arr[b++];
        }
        for (i = l; i <= r; i++) {
            arr[i] = help[i];
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer，这里用 C++ 快速 IO 对齐相同的输入输出格式
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_MergeSort::n;
    for (int i = 0; i < Code01_MergeSort::n; i++) {
        cin >> Code01_MergeSort::arr[i];
    }
    // 原 java 默认调用的是 mergeSort2()，mergeSort1(0, n - 1) 注释掉了，保持原样
    // Code01_MergeSort::mergeSort1(0, Code01_MergeSort::n - 1);
    Code01_MergeSort::mergeSort2();
    for (int i = 0; i < Code01_MergeSort::n - 1; i++) {
        cout << Code01_MergeSort::arr[i] << " ";
    }
    cout << Code01_MergeSort::arr[Code01_MergeSort::n - 1] << "\n";
    return 0;
}
#endif