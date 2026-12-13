// ============================================================
// 第 024 集【必备】随机选择算法  ·  RandomizedSelect
// 题目：无序数组中第K大的元素
//   给定整数数组 nums 和整数 k（1 <= k <= nums.length），
//   返回数组中第 k 个最大的元素。要求平均 O(n)。
// 题目链接：https://leetcode.cn/problems/kth-largest-element-in-an-array/
// 原文件  ：src/class024/RandomizedSelect.java
// 编译    ：g++ -std=c++17 -O2 -Wall RandomizedSelect.cpp -o RandomizedSelect
// 说明    ：LeetCode 模式，提交时把 struct RandomizedSelect 改成 Solution
//           （方法名 findKthLargest 不变）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct RandomizedSelect {

    // 荷兰国旗问题划分后的边界：[first, last] 区间内的元素都等于 x
    inline static int first = 0, last = 0;

    // 原 Java 用 Math.random()，这里换成 mt19937，同样只随机这一次
    inline static mt19937 rng{(unsigned)std::random_device{}()};

    // 随机选择算法，时间复杂度O(n)
    static int findKthLargest(vector<int>& nums, int k) {
        return randomizedSelect(nums, (int)nums.size() - k);
    }

    // 如果arr排序的话，在i位置的数字是什么
    static int randomizedSelect(vector<int>& arr, int i) {
        int ans = 0;
        int n = (int)arr.size();
        for (int l = 0, r = n - 1; l <= r;) {
            // 随机这一下，常数时间比较大
            // 但只有这一下随机，才能在概率上把时间复杂度收敛到O(n)
            int pivot = arr[l + (int)(rng() % (unsigned)(r - l + 1))];
            partition(arr, l, r, pivot);
            // 因为左右两侧只需要走一侧
            // 所以不需要临时变量记录全局的first、last
            // 直接用即可
            if (i < first) {
                r = first - 1;
            } else if (i > last) {
                l = last + 1;
            } else {
                ans = arr[i];
                break;
            }
        }
        return ans;
    }

    // 荷兰国旗问题
    static void partition(vector<int>& arr, int l, int r, int x) {
        first = l;
        last = r;
        int i = l;
        while (i <= last) {
            if (arr[i] == x) {
                i++;
            } else if (arr[i] < x) {
                swap(arr, first++, i++);
            } else {
                swap(arr, i, last--);
            }
        }
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << RandomizedSelect::findKthLargest(arr, k) << '\n';
    return 0;
}
#endif