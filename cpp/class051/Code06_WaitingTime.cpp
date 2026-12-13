// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code06_WaitingTime
// 题目：计算等位时间
//   n 个服务员，arr[i] 是第 i 人服务一个人所需时间；你前面有 m 个人，
//   求你需要等多久（你是第 m+1 个被服务的）。
// 题目链接：（找不到测试链接，用对数器验证）
// 原文件  ：src/class051/Code06_WaitingTime.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_WaitingTime.cpp -o Code06
// 说明    ：waitingTime1 是堆模拟（对数器），waitingTime2 是二分答案最优解。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_WaitingTime {

    // 堆模拟
    // 验证方法，不是重点
    // 如果m很大，该方法会超时
    // 时间复杂度O(m * log(n))，额外空间复杂度O(n)
    static int waitingTime1(const vector<int>& arr, int m) {
        // 一个一个对象int[]
        // [醒来时间，服务一个客人要多久]
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
        int n = (int) arr.size();
        for (int i = 0; i < n; i++) {
            heap.push({0, arr[i]});
        }
        for (int i = 0; i < m; i++) {
            pair<int, int> cur = heap.top();
            heap.pop();
            cur.first += cur.second;
            heap.push(cur);
        }
        return heap.top().first;
    }

    // 二分答案法
    // 最优解
    // 时间复杂度O(n * log(min * w))，额外空间复杂度O(1)
    // 移植注意：原 java 的 r = min * w 是 int 乘法，min、w 较大时会溢出成负数导致死循环；
    //          这里用 long long 计算，答案本身仍按原签名返回 int。
    static int waitingTime2(const vector<int>& arr, int w) {
        int min = INT_MAX;
        for (int x : arr) {
            min = std::min(min, x);
        }
        long long ans = 0;
        for (long long l = 0, r = (long long) min * w, m; l <= r;) {
            // m中点，表示一定要让服务员工作的时间！
            m = l + ((r - l) >> 1);
            // 能够给几个客人提供服务
            if (f(arr, m) >= (long long) w + 1) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return (int) ans;
    }

    // 如果每个服务员工作time，可以接待几位客人（结束的、开始的客人都算）
    static long long f(const vector<int>& arr, long long time) {
        long long ans = 0;
        for (int num : arr) {
            ans += (time / num) + 1;
        }
        return ans;
    }

    // 对数器测试
    static vector<int> randomArray(int n, int v) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            arr[i] = (int) (rand() / (RAND_MAX + 1.0) * v) + 1;
        }
        return arr;
    }
};

#ifndef NO_MAIN
int main() {
    srand(12345);
    cout << "测试开始" << '\n';
    int N = 50;
    int V = 30;
    int M = 3000;
    int testTime = 20000;
    for (int i = 0; i < testTime; i++) {
        int n = (int) (rand() / (RAND_MAX + 1.0) * N) + 1;
        vector<int> arr = Code06_WaitingTime::randomArray(n, V);
        int m = (int) (rand() / (RAND_MAX + 1.0) * M);
        int ans1 = Code06_WaitingTime::waitingTime1(arr, m);
        int ans2 = Code06_WaitingTime::waitingTime2(arr, m);
        if (ans1 != ans2) {
            cout << "出错了!" << '\n';
        }
    }
    cout << "测试结束" << '\n';
    return 0;
}
#endif