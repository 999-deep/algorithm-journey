// ============================================================
// 第 020 集【必备】递归和master公式  ·  GetMaxValue
// 题目：用「求数组最大值」讲解递归如何执行
//   maxValue(arr) 求整个数组的最大值，交给 f(arr, 0, n-1)；
//   f 求 arr[l..r] 上的最大值：l == r 时只剩一个数，直接返回；
//   否则取中点 m，左右两半各自递归，返回两者中较大的那个。
// 题目链接：（无，课上用于讲解递归执行过程与 master 公式的示例）
// 原文件  ：src/class020/GetMaxValue.java
// 编译    ：g++ -std=c++17 -O2 -Wall GetMaxValue.cpp -o GetMaxValue
// 说明    ：原 java 的 main 是写死一个数组直接打印，没有读输入，
//           这里保持一致。提交时把类名改成 Main 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct GetMaxValue {

    // 用这个例子讲解递归如何执行
    static int maxValue(vector<int>& arr) {
        // 原 java 没有空数组保护，arr.length - 1 == -1 会一路二分到栈溢出；
        // 这里补一句保护，非空数组的行为与原版完全一致
        if (arr.empty()) {
            return INT_MIN;
        }
        return f(arr, 0, (int)arr.size() - 1);
    }

    // arr[l....r]范围上的最大值
    static int f(vector<int>& arr, int l, int r) {
        if (l == r) {
            return arr[l];
        }
        int m = (l + r) / 2;
        int lmax = f(arr, l, m);
        int rmax = f(arr, m + 1, r);
        return max(lmax, rmax);
    }
};

#ifndef NO_MAIN
int main() {
    vector<int> arr = { 3, 8, 7, 6, 4, 5, 1, 2 };
    cout << "数组最大值 : " << GetMaxValue::maxValue(arr) << endl;
    return 0;
}
#endif