// ============================================================
// 第 006 集【入门】二分搜索  ·  Code02_FindLeft
// 题目：有序数组中找 >= num 的最左位置
//   返回最小的下标 i 使 arr[i] >= num；不存在返回 -1。
// 题目链接：（原 java 无题面链接，是课堂验证代码）
// 原文件  ：src/class006/Code02_FindLeft.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FindLeft.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 有序数组中找>=num的最左位置
struct Code02_FindLeft {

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
    static int right(const vector<int>& arr, int num) {
        for (int i = 0; i < (int)arr.size(); i++) {
            if (arr[i] >= num) {
                return i;
            }
        }
        return -1;
    }

    // 保证arr有序，才能用这个方法
    // 有序数组中找>=num的最左位置
    static int findLeft(const vector<int>& arr, int num) {
        int l = 0, r = (int)arr.size() - 1, m = 0;
        int ans = -1;
        while (l <= r) {
            // m = (l + r) / 2;
            // m = l + (r - l) / 2;
            m = l + ((r - l) >> 1);
            if (arr[m] >= num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int N = 100;
    int V = 1000;
    int testTime = 500000;
    cout << "测试开始" << endl;
    for (int i = 0; i < testTime; i++) {
        int n = (int)(Code02_FindLeft::random01() * N);
        vector<int> arr = Code02_FindLeft::randomArray(n, V);
        sort(arr.begin(), arr.end());
        int num = (int)(Code02_FindLeft::random01() * V);
        if (Code02_FindLeft::right(arr, num) != Code02_FindLeft::findLeft(arr, num)) {
            cout << "出错了!" << endl;
        }
    }
    cout << "测试结束" << endl;
    return 0;
}
#endif