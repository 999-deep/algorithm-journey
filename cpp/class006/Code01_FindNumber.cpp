// ============================================================
// 第 006 集【入门】二分搜索  ·  Code01_FindNumber
// 题目：有序数组中是否存在一个数字
//   在有序数组 arr 中二分查找 num，存在返回 true，否则返回 false。
// 题目链接：（原 java 无题面链接，是课堂验证代码）
// 原文件  ：src/class006/Code01_FindNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FindNumber.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 有序数组中是否存在一个数字
struct Code01_FindNumber {

    // 为了验证：等价于 Java 的 Math.random()，取值 [0, 1)
    static double random01() {
        return (double)rand() / ((double)RAND_MAX + 1.0);
    }

    // 为了验证
    static vector<int> randomArray(int n, int v) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = (int)(random01() * v) + 1;
        }
        return arr;
    }

    // 为了验证
    // 保证arr有序，才能用这个方法
    static bool right(const vector<int>& sortedArr, int num) {
        for (int cur : sortedArr) {
            if (cur == num) {
                return true;
            }
        }
        return false;
    }

    // 保证arr有序，才能用这个方法
    static bool exist(const vector<int>& arr, int num) {
        // 原版判断 arr == null || arr.length == 0；
        // C++ 的 vector 没有 null，只需要判 empty()
        if (arr.empty()) {
            return false;
        }
        int l = 0, r = (int)arr.size() - 1, m = 0;
        while (l <= r) {
            m = (l + r) / 2;
            if (arr[m] == num) {
                return true;
            } else if (arr[m] > num) {
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    int N = 100;
    int V = 1000;
    int testTime = 500000;
    cout << "测试开始" << endl;
    for (int i = 0; i < testTime; i++) {
        int n = (int)(Code01_FindNumber::random01() * N);
        vector<int> arr = Code01_FindNumber::randomArray(n, V);
        sort(arr.begin(), arr.end());
        int num = (int)(Code01_FindNumber::random01() * V);
        if (Code01_FindNumber::right(arr, num) != Code01_FindNumber::exist(arr, num)) {
            cout << "出错了!" << endl;
        }
    }
    cout << "测试结束" << endl;
    return 0;
}
#endif