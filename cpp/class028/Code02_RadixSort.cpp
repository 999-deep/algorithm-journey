// ============================================================
// 第 028 集【必备】基数排序  ·  Code02_RadixSort
// 题目：LeetCode 912. 排序数组
//   给你一个整数数组 nums，请你将该数组升序排列。
// 题目链接：https://leetcode.cn/problems/sort-an-array/
// 原文件  ：src/class028/Code02_RadixSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_RadixSort.cpp -o Code02
// 提交 LeetCode 时把类名 Code02_RadixSort 改成 Solution。
// ============================================================
// 基数排序
// 测试链接 : https://leetcode.cn/problems/sort-an-array/
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_RadixSort {

    // 可以设置进制，不一定10进制，随你设置
    static const int BASE = 10;

    static const int MAXN = 50001;

    inline static int help[MAXN];

    inline static int cnts[BASE];

    static vector<int> sortArray(vector<int>& arr) {
        if ((int) arr.size() > 1) {
            // 如果会溢出，那么要改用long类型数组来排序
            int n = (int) arr.size();
            // 找到数组中的最小值
            int min = arr[0];
            for (int i = 1; i < n; i++) {
                min = std::min(min, arr[i]);
            }
            int max = 0;
            for (int i = 0; i < n; i++) {
                // 数组中的每个数字，减去数组中的最小值，就把arr转成了非负数组
                arr[i] -= min;
                // 记录数组中的最大值
                max = std::max(max, arr[i]);
            }
            // 根据最大值在BASE进制下的位数，决定基数排序做多少轮
            radixSort(arr, n, bits(max));
            // 数组中所有数都减去了最小值，所以最后不要忘了还原
            for (int i = 0; i < n; i++) {
                arr[i] += min;
            }
        }
        return arr;
    }

    // 返回number在BASE进制下有几位
    static int bits(int number) {
        int ans = 0;
        while (number > 0) {
            ans++;
            number /= BASE;
        }
        return ans;
    }

    // 基数排序核心代码
    // arr内要保证没有负数
    // n是arr的长度
    // bits是arr中最大值在BASE进制下有几位
    static void radixSort(vector<int>& arr, int n, int bits) {
        // 理解的时候可以假设BASE = 10
        for (int offset = 1; bits > 0; offset *= BASE, bits--) {
            fill(cnts, cnts + BASE, 0);
            for (int i = 0; i < n; i++) {
                // 数字提取某一位的技巧
                cnts[(arr[i] / offset) % BASE]++;
            }
            // 处理成前缀次数累加的形式
            for (int i = 1; i < BASE; i++) {
                cnts[i] = cnts[i] + cnts[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                // 前缀数量分区的技巧
                // 数字提取某一位的技巧
                help[--cnts[(arr[i] / offset) % BASE]] = arr[i];
            }
            for (int i = 0; i < n; i++) {
                arr[i] = help[i];
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 没有 main（LeetCode 接口题），这里给一个本地调试入口：
    // 输入 n 和 n 个数，输出排序结果。
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    Code02_RadixSort::sortArray(arr);
    for (int i = 0; i < n; i++) {
        cout << arr[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
#endif