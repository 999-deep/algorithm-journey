// ============================================================
// 第 004 集【入门】选择、冒泡、插入排序  ·  SelectBubbleInsert
// 题目：三种 O(n^2) 排序的手写实现（选择 / 冒泡 / 插入）
//   本集不是某道题，而是把三种最基础的排序写成肌肉记忆：
//   选择排序每轮"记住最小值下标，最后只换一次"；
//   冒泡排序每轮把最大值"冒"到右端；
//   插入排序维护左侧有序区，把当前数往前"插"到该在的位置。
// 题目链接：（本集无平台题，课堂讲解 sort 的基本功）
// 原文件  ：src/class004/SelectBubbleInsert.java
// 编译    ：g++ -std=c++17 -O2 -Wall SelectBubbleInsert.cpp -o SelectBubbleInsert
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct SelectBubbleInsert {

    // 数组中交换i和j位置的数
    // Java 的 int[] 是引用传递，C++ 必须写 vector<int>&，否则改的是副本
    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 选择排序
    static void selectionSort(vector<int>& arr) {
        if (arr.size() < 2) {          // Java 里还有 arr == null，vector 没有 null 这个概念
            return;
        }
        int n = (int)arr.size();       // size() 是 size_t，转 int 避免 -Wall 的有符号/无符号比较告警
        for (int minIndex, i = 0; i < n - 1; i++) {
            minIndex = i;
            for (int j = i + 1; j < n; j++) {
                if (arr[j] < arr[minIndex]) {
                    minIndex = j;      // 只记下标，不边找边换
                }
            }
            swap(arr, i, minIndex);    // 每轮至多交换 1 次
        }
    }

    // 冒泡排序
    static void bubbleSort(vector<int>& arr) {
        if (arr.size() < 2) {
            return;
        }
        int n = (int)arr.size();
        for (int end = n - 1; end > 0; end--) {
            for (int i = 0; i < end; i++) {
                if (arr[i] > arr[i + 1]) {
                    swap(arr, i, i + 1);
                }
            }
        }
    }

    // 插入排序
    static void insertionSort(vector<int>& arr) {
        if (arr.size() < 2) {
            return;
        }
        int n = (int)arr.size();
        for (int i = 1; i < n; i++) {
            // 0..i-1 已经有序，把 i 位置的数一路往左换到该在的位置
            for (int j = i - 1; j >= 0 && arr[j] > arr[j + 1]; j--) {
                swap(arr, j, j + 1);
            }
        }
    }
};

#ifndef NO_MAIN
// 原 Java 没有 main（纯工具类）。这里补一个演示用的 main，
// 只为让本文件能单独编译运行自检：读 n 和 n 个数，分别用三种排序输出。
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<int> b = a;
    SelectBubbleInsert::selectionSort(b);
    for (int i = 0; i < n; i++) cout << b[i] << " \n"[i + 1 == n];

    b = a;
    SelectBubbleInsert::bubbleSort(b);
    for (int i = 0; i < n; i++) cout << b[i] << " \n"[i + 1 == n];

    b = a;
    SelectBubbleInsert::insertionSort(b);
    for (int i = 0; i < n; i++) cout << b[i] << " \n"[i + 1 == n];
    return 0;
}
#endif