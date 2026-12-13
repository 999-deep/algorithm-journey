// ============================================================
// 第 023 集【必备】随机快速排序  ·  Code01_QuickSort
// 题目：P1177 【模板】快速排序
//   读入 n 个整数，从小到大排序后输出。
// 题目链接：https://www.luogu.com.cn/problem/P1177
// 原文件  ：src/class023/Code01_QuickSort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_QuickSort.cpp -o Code01
// 说明    ：ACM 练习风格，原 java 提交时把类名改成 "Main"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_QuickSort {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int n;

    // 替代 Java 的 Math.random()：全局随机数引擎
    inline static std::mt19937 rng{
        (unsigned)std::chrono::steady_clock::now().time_since_epoch().count()};

    static int randomInt(int l, int r) {
        return l + (int)(rng() % (unsigned)(r - l + 1));
    }

    // 随机快速排序经典版(不推荐)
    // 甚至在洛谷上测试因为递归开太多层会爆栈导致出错
    static void quickSort1(int l, int r) {
        // l == r，只有一个数
        // l > r，范围不存在，不用管
        if (l >= r) {
            return;
        }
        // 随机这一下，常数时间比较大
        // 但只有这一下随机，才能在概率上把快速排序的时间复杂度收敛到O(n * logn)
        // l......r 随机选一个位置，x这个值，做划分
        int x = arr[randomInt(l, r)];
        int mid = partition1(l, r, x);
        quickSort1(l, mid - 1);
        quickSort1(mid + 1, r);
    }

    // 已知arr[l....r]范围上一定有x这个值
    // 划分数组 <=x放左边，>x放右边
    // 并且确保划分完成后<=x区域的最后一个数字是x
    static int partition1(int l, int r, int x) {
        // a : arr[l....a-1]范围是<=x的区域
        // xi : 记录在<=x的区域上任何一个x的位置，哪一个都可以
        int a = l, xi = 0;
        for (int i = l; i <= r; i++) {
            if (arr[i] <= x) {
                swap(a, i);
                if (arr[a] == x) {
                    xi = a;
                }
                a++;
            }
        }
        swap(xi, a - 1);
        return a - 1;
    }

    static void swap(int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 随机快速排序改进版(推荐)
    // 可以通过所有测试用例
    static void quickSort2(int l, int r) {
        if (l >= r) {
            return;
        }
        // 随机这一下，常数时间比较大
        // 但只有这一下随机，才能在概率上把快速排序的时间复杂度收敛到O(n * logn)
        int x = arr[randomInt(l, r)];
        partition2(l, r, x);
        // 为了防止底层的递归过程覆盖全局变量
        // 这里用临时变量记录first、last
        int left = first;
        int right = last;
        quickSort2(l, left - 1);
        quickSort2(right + 1, r);
    }

    // 荷兰国旗问题
    inline static int first, last;

    // 已知arr[l....r]范围上一定有x这个值
    // 划分数组 <x放左边，==x放中间，>x放右边
    // 把全局变量first, last，更新成==x区域的左右边界
    static void partition2(int l, int r, int x) {
        first = l;
        last = r;
        int i = l;
        while (i <= last) {
            if (arr[i] == x) {
                i++;
            } else if (arr[i] < x) {
                swap(first++, i++);
            } else {
                swap(i, last--);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main 的输入输出逻辑（StreamTokenizer → 关闭同步的 cin 等价）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> Code01_QuickSort::n;
    for (int i = 0; i < Code01_QuickSort::n; i++) {
        cin >> Code01_QuickSort::arr[i];
    }
    Code01_QuickSort::quickSort2(0, Code01_QuickSort::n - 1);
    for (int i = 0; i < Code01_QuickSort::n - 1; i++) {
        cout << Code01_QuickSort::arr[i] << ' ';
    }
    cout << Code01_QuickSort::arr[Code01_QuickSort::n - 1] << '\n';
    return 0;
}
#endif