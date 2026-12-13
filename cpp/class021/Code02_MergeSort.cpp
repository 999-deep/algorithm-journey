// ============================================================
// 第 021 集【必备】归并排序  ·  Code02_MergeSort
// 题目：排序数组（LeetCode 912. Sort an Array）
//   给一个整数数组 nums，升序排列并返回。
// 题目链接：https://leetcode.cn/problems/sort-an-array/
// 原文件  ：src/class021/Code02_MergeSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MergeSort.cpp -o Code02
// 说明    ：LeetCode 模式。提交时把类名改成 Solution（方法名 sortArray 不变）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MergeSort {

    // 原 java 是 public static int MAXN = 50001; 和 int[] help
    // LeetCode 912 的数据规模是 n <= 5 * 10^4，这里按原值保留
    static const int MAXN = 50001;

    inline static int help[MAXN];

    static vector<int> sortArray(vector<int>& nums) {
        if ((int) nums.size() > 1) {
            // mergeSort1为递归方法
            // mergeSort2为非递归方法
            // 用哪个都可以
            // mergeSort1(nums);
            mergeSort2(nums);
        }
        return nums;
    }

    // 归并排序递归版
    static void mergeSort1(vector<int>& arr) {
        sort(arr, 0, (int) arr.size() - 1);
    }

    static void sort(vector<int>& arr, int l, int r) {
        if (l == r) {
            return;
        }
        int m = (l + r) / 2;
        sort(arr, l, m);
        sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }

    // 归并排序非递归版
    static void mergeSort2(vector<int>& arr) {
        int n = (int) arr.size();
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

    static void merge(vector<int>& arr, int l, int m, int r) {
        int i = l;
        int a = l;
        int b = m + 1;
        while (a <= m && b <= r) {
            help[i++] = arr[a] <= arr[b] ? arr[a++] : arr[b++];
        }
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
// 原 java 是 LeetCode 填函数风格，没有 main。
// 这里补一个最小的 main 方便本地直接跑：先读 n 再读 n 个数，输出排序结果。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    vector<int> ans = Code02_MergeSort::sortArray(nums);
    for (int i = 0; i < (int) ans.size(); i++) {
        cout << ans[i] << (i + 1 == (int) ans.size() ? '\n' : ' ');
    }
    return 0;
}
#endif