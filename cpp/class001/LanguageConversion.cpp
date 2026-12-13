// ============================================================
// 第 001 集【入门】学习算法的语言问题以及如何开通gpt4  ·  LanguageConversion
// 题目：排序数组（LeetCode 912. Sort an Array）
//   给一个整数数组 nums，把它升序排好返回。
//   本题只为说明「语言转换不难」，三种排序后续课程都会细讲。
// 题目链接：https://leetcode.cn/problems/sort-an-array/
// 原文件  ：src/class001/LanguageConversion.java
// 编译    ：g++ -std=c++17 -O2 -Wall LanguageConversion.cpp -o LanguageConversion
// 提交    ：LeetCode 提交时把 struct LanguageConversion 改名成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 Java 是 class LanguageConversion 里再嵌套一个 class Solution，
// C++ 这边把方法直接放进 LanguageConversion，保持「原名类 + 提交时改名 Solution」的约定，
// 避免同一个文件里同时出现 Solution 和原名类（会和 tests.cpp 里别的题冲突）。
// 原 Java 的类名、方法名、变量名、注释、三份实现全部保留。
struct LanguageConversion {

    // 方法名 / 语义与 Java 版一致：排序入口，返回排好序的数组（这里原地修改并返回引用）
    static vector<int>& sortArray(vector<int>& nums) {
        if (nums.size() > 1) {
            mergeSort(nums);
        }
        return nums;
    }

    static const int MAXN = 50001;

    // 以下是归并排序
    inline static int help[MAXN];

    static void mergeSort(vector<int>& arr) {
        int n = (int)arr.size();
        for (int l, m, r, step = 1; step < n; step <<= 1) {
            l = 0;
            while (l < n) {
                m = l + step - 1;
                if (m + 1 >= n) {
                    break;
                }
                r = min(l + (step << 1) - 1, n - 1);
                merge(arr, l, m, r);
                l = r + 1;
            }
        }
    }

    static void merge(vector<int>& nums, int l, int m, int r) {
        int p1 = l;
        int p2 = m + 1;
        int i = l;
        while (p1 <= m && p2 <= r) {
            help[i++] = nums[p1] <= nums[p2] ? nums[p1++] : nums[p2++];
        }
        while (p1 <= m) {
            help[i++] = nums[p1++];
        }
        while (p2 <= r) {
            help[i++] = nums[p2++];
        }
        for (i = l; i <= r; i++) {
            nums[i] = help[i];
        }
    }

    // 以下是随机快速排序
    static void quickSort(vector<int>& arr) {
        sort(arr, 0, (int)arr.size() - 1);
    }

    static void sort(vector<int>& arr, int l, int r) {
        if (l >= r) {
            return;
        }
        // 随机这一下，常数时间比较大
        // 但只有这一下随机，才能在概率上把快速排序的时间复杂度收敛到O(n * logn)
        // 移植说明：Java 是 (int)(Math.random() * (r - l + 1))；
        // Windows 上 RAND_MAX 只有 32767，直接 rand() % len 在 len > 32768 时取不到后半段，
        // 所以这里把两次 rand() 拼成 30 位再取模，保持「均匀随机选 pivot」的语义。
        int x = arr[l + (int)((((long long)rand() << 15) | rand()) % (r - l + 1))];
        partition(arr, l, r, x);
        int left = first;
        int right = last;
        sort(arr, l, left - 1);
        sort(arr, right + 1, r);
    }

    inline static int first, last;

    static void partition(vector<int>& nums, int l, int r, int x) {
        first = l;
        last = r;
        int i = l;
        while (i <= last) {
            if (nums[i] == x) {
                i++;
            } else if (nums[i] < x) {
                swap(nums, first++, i++);
            } else {
                swap(nums, i, last--);
            }
        }
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 以下是堆排序
    static void heapSort(vector<int>& nums) {
        int n = (int)nums.size();
        for (int i = n - 1; i >= 0; i--) {
            heapify(nums, i, n);
        }
        while (n > 1) {
            swap(nums, 0, --n);
            heapify(nums, 0, n);
        }
    }

    // 这个方法虽然堆排序用不上，但是堆结构里是重要方法，所以这里保留
    // 后面的课会讲
    static void heapInsert(vector<int>& nums, int i) {
        while (nums[i] > nums[(i - 1) / 2]) {
            swap(nums, i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    static void heapify(vector<int>& nums, int i, int s) {
        int l = i * 2 + 1;
        while (l < s) {
            int best = l + 1 < s && nums[l + 1] > nums[l] ? l + 1 : l;
            best = nums[best] > nums[i] ? best : i;
            if (best == i) {
                break;
            }
            swap(nums, best, i);
            i = best;
            l = i * 2 + 1;
        }
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    LanguageConversion::sortArray(nums);
    for (int i = 0; i < n; i++) {
        cout << nums[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
#endif