// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code06_WaitingTime2
// 题目：完成旅途的最少时间（题目 6 的在线测试版）
//   arr[i] 是第 i 辆车跑一趟的时间，求跑完 w 趟所需的最少总时间。
// 题目链接：https://leetcode.cn/problems/minimum-time-to-complete-trips/
// 原文件  ：src/class051/Code06_WaitingTime2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_WaitingTime2.cpp -o Code06_2
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           与 Code06_WaitingTime 的区别只有两处（见下方注释），一是问"第 w+1 个人"
//           一是问"完成 w 趟"，且计数时不 +1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_WaitingTime2 {

    static long long minimumTime(const vector<int>& arr, int w) {
        int min = INT_MAX;
        for (int x : arr) {
            min = std::min(min, x);
        }
        long long ans = 0;
        for (long long l = 0, r = (long long) min * w, m; l <= r;) {
            m = l + ((r - l) >> 1);
            // 这里逻辑和课上讲的不同
            // 课上讲的题意，是需要等多少人才能获得服务，你是第w+1个
            // 在线测试的题意，是需要完成w趟旅行
            if (f(arr, m) >= (long long) w) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    static long long f(const vector<int>& arr, long long time) {
        long long ans = 0;
        for (int num : arr) {
            // 这里逻辑和课上讲的不同
            // 课上讲的题意，计算time时间内，(完成 + 开始)服务的人数，需要+1
            // 在线测试的题意，计算time时间内，能完成多少旅行，不需要+1
            ans += (time / num);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n, w;
    while (cin >> n >> w) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << Code06_WaitingTime2::minimumTime(arr, w) << '\n';
    }
    return 0;
}
#endif