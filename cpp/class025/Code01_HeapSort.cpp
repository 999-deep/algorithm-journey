// ============================================================
// 第 025 集【必备】堆结构和堆排序  ·  Code01_HeapSort
// 题目：P1177【模板】排序
//   给出 n 个整数，要求把它们从小到大排好序输出（n <= 100000，值 <= 1e9）。
//   本文件用手写的堆排序（大根堆）完成，是「堆结构」这一集的 ACM 练习版。
// 题目链接：https://www.luogu.com.cn/problem/P1177
// 原文件  ：src/class025/Code01_HeapSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_HeapSort.cpp -o Code01
// 说明    ：ACM 模式。提交到洛谷时把 struct Code01_HeapSort 改成 Main，
//           并把 main 里的调用保留（原 java 默认调用 heapSort2）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_HeapSort {

    static const int MAXN = 100001;
    // 类内静态数组用 inline static（C++17），避免类外定义
    inline static int arr[MAXN];
    inline static int n;

    // i位置的数，向上调整大根堆
    static void heapInsert(int i) {
        while (arr[i] > arr[(i - 1) / 2]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    // i位置的数，向下调整大根堆
    // 当前堆的大小为size
    static void heapify(int i, int size) {
        int l = i * 2 + 1;
        while (l < size) {
            int best = l + 1 < size && arr[l + 1] > arr[l] ? l + 1 : l;
            best = arr[best] > arr[i] ? best : i;
            if (best == i) {
                break;
            }
            swap(best, i);
            i = best;
            l = i * 2 + 1;
        }
    }

    static void swap(int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 从顶到底建立大根堆，O(n * logn)
    // 依次弹出堆内最大值并排好序，O(n * logn)
    // 整体时间复杂度O(n * logn)
    static void heapSort1() {
        for (int i = 0; i < n; i++) {
            heapInsert(i);
        }
        int size = n;
        while (size > 1) {
            swap(0, --size);
            heapify(0, size);
        }
    }

    // 从底到顶建立大根堆，O(n)
    // 依次弹出堆内最大值并排好序，O(n * logn)
    // 整体时间复杂度O(n * logn)
    static void heapSort2() {
        for (int i = n - 1; i >= 0; i--) {
            heapify(i, n);
        }
        int size = n;
        while (size > 1) {
            swap(0, --size);
            heapify(0, size);
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 用 BufferedReader + StreamTokenizer + PrintWriter
    // C++ 里关掉同步就够快，输出量 n 个数用 '\n' 而不是 endl
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_HeapSort::n;
    int n = Code01_HeapSort::n;
    for (int i = 0; i < n; i++) {
        cin >> Code01_HeapSort::arr[i];
    }
    // 原 java 里 heapSort1(); 被注释掉，默认走 heapSort2
    // heapSort1();
    Code01_HeapSort::heapSort2();
    for (int i = 0; i < n - 1; i++) {
        cout << Code01_HeapSort::arr[i] << " ";
    }
    cout << Code01_HeapSort::arr[n - 1] << '\n';
    return 0;
}
#endif
