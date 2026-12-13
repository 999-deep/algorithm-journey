// ============================================================
// 第 028 集【必备】基数排序  ·  Code01_RadixSort
// 题目：洛谷 P1177【模板】快速排序（用基数排序实现）
//   给定 n 个整数，从小到大排序后输出。
// 题目链接：https://www.luogu.com.cn/problem/P1177
// 原文件  ：src/class028/Code01_RadixSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_RadixSort.cpp -o Code01
// ============================================================
// 基数排序，acm练习风格
// 测试链接 : https://www.luogu.com.cn/problem/P1177
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_RadixSort {

    // 可以设置进制，不一定10进制，随你设置
    static const int BASE = 10;

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int help[MAXN];

    inline static int cnts[BASE];

    inline static int n;

    static void sort() {
        // 如果会溢出，那么要改用long类型数组来排序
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
        radixSort(bits(max));
        // 数组中所有数都减去了最小值，所以最后不要忘了还原
        for (int i = 0; i < n; i++) {
            arr[i] += min;
        }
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
    // m是arr中最大值在BASE进制下有几位
    static void radixSort(int bits) {
        // 理解的时候可以假设BASE = 10
        for (int offset = 1; bits > 0; offset *= BASE, bits--) {
            fill(cnts, cnts + BASE, 0);
            for (int i = 0; i < n; i++) {
                // 数字提取某一位的技巧
                cnts[(arr[i] / offset) % BASE]++;
            }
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
    // 原 Java 用 StreamTokenizer 读、PrintWriter 写；
    // C++ 关同步后 cin/cout 同样够快。
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_RadixSort::n;
    for (int i = 0; i < Code01_RadixSort::n; i++) {
        cin >> Code01_RadixSort::arr[i];
    }
    Code01_RadixSort::sort();
    for (int i = 0; i < Code01_RadixSort::n - 1; i++) {
        cout << Code01_RadixSort::arr[i] << " ";
    }
    cout << Code01_RadixSort::arr[Code01_RadixSort::n - 1] << "\n";
    return 0;
}
#endif