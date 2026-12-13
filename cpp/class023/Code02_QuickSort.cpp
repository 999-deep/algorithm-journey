// ============================================================
// 第 023 集【必备】随机快速排序  ·  Code02_QuickSort
// 题目：912. 排序数组（Sort an Array）
//   给定整数数组 nums，将它升序排序并返回。
// 题目链接：https://leetcode.cn/problems/sort-an-array/
// 原文件  ：src/class023/Code02_QuickSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_QuickSort.cpp -o Code02
// 说明    ：填函数练习风格（LeetCode 模式），提交 LeetCode 时把类名
//           Code02_QuickSort 改成 Solution，函数签名改成
//           vector<int> sortArray(vector<int>& nums)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_QuickSort {

    // 替代 Java 的 Math.random()：全局随机数引擎
    inline static std::mt19937 rng{
        (unsigned)std::chrono::steady_clock::now().time_since_epoch().count()};

    static int randomInt(int l, int r) {
        return l + (int)(rng() % (unsigned)(r - l + 1));
    }

    static vector<int> sortArray(vector<int>& nums) {
        if ((int)nums.size() > 1) {
            quickSort2(nums, 0, (int)nums.size() - 1);
        }
        return nums;
    }

    // 随机快速排序经典版(不推荐)
    static void quickSort1(vector<int>& arr, int l, int r) {
        if (l >= r) {
            return;
        }
        // 随机这一下，常数时间比较大
        // 但只有这一下随机，才能在概率上把快速排序的时间复杂度收敛到O(n * logn)
        int x = arr[randomInt(l, r)];
        int mid = partition1(arr, l, r, x);
        quickSort1(arr, l, mid - 1);
        quickSort1(arr, mid + 1, r);
    }

    // 已知arr[l....r]范围上一定有x这个值
    // 划分数组 <=x放左边，>x放右边，并且确保划分完成后<=x区域的最后一个数字是x
    static int partition1(vector<int>& arr, int l, int r, int x) {
        // a : arr[l....a-1]范围是<=x的区域
        // xi : 记录在<=x的区域上任何一个x的位置，哪一个都可以
        int a = l, xi = 0;
        for (int i = l; i <= r; i++) {
            if (arr[i] <= x) {
                swap(arr, a, i);
                if (arr[a] == x) {
                    xi = a;
                }
                a++;
            }
        }
        swap(arr, xi, a - 1);
        return a - 1;
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 随机快速排序改进版(推荐)
    static void quickSort2(vector<int>& arr, int l, int r) {
        if (l >= r) {
            return;
        }
        // 随机这一下，常数时间比较大
        // 但只有这一下随机，才能在概率上把快速排序的时间复杂度收敛到O(n * logn)
        int x = arr[randomInt(l, r)];
        partition2(arr, l, r, x);
        // 为了防止底层的递归过程覆盖全局变量
        // 这里用临时变量记录first、last
        int left = first;
        int right = last;
        quickSort2(arr, l, left - 1);
        quickSort2(arr, right + 1, r);
    }

    // 荷兰国旗问题
    inline static int first, last;

    // 已知arr[l....r]范围上一定有x这个值
    // 划分数组 <x放左边，==x放中间，>x放右边
    // 把全局变量first, last，更新成==x区域的左右边界
    static void partition2(vector<int>& arr, int l, int r, int x) {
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
};

#ifndef NO_MAIN
int main() {
    // 原 java 是 LeetCode 填函数风格，没有 main；
    // 这里补一个本地调试入口：读一行 n，再读 n 个数，输出排序结果。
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
    vector<int> ans = Code02_QuickSort::sortArray(nums);
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i] << (i + 1 == (int)ans.size() ? '\n' : ' ');
    }
    return 0;
}
#endif