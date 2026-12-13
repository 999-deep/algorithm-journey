// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code05_MaximumRunningTimeOfNComputers
// 题目：同时运行 N 台电脑的最长时间
//   n 台电脑共用 batteries 里的电池，可任意时刻换电池（不充电），
//   求 n 台同时运行的最长分钟数。
// 题目链接：https://leetcode.cn/problems/maximum-running-time-of-n-computers/
// 原文件  ：src/class051/Code05_MaximumRunningTimeOfNComputers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximumRunningTimeOfNComputers.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把函数名改成 maxRunTime、结构体名改成 Solution。
//           maxRunTime1 是纯二分答案；maxRunTime2 多了一步贪心分析，二者等价。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MaximumRunningTimeOfNComputers {

    // 单纯的二分答案法
    // 提交时把函数名改为maxRunTime
    // 时间复杂度O(n * log(sum))，额外空间复杂度O(1)
    static long long maxRunTime1(int num, const vector<int>& arr) {
        long long sum = 0;
        for (int x : arr) {
            sum += x;
        }
        long long ans = 0;
        // [0, sum]，不停二分
        for (long long l = 0, r = sum, m; l <= r;) {
            // m中点，让num台电脑共同运行m分钟，能不能做到
            m = l + ((r - l) >> 1);
            if (f1(arr, num, m)) {
                ans = m;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }

    // 让num台电脑共同运行time分钟，能不能做到
    static bool f1(const vector<int>& arr, int num, long long time) {
        // 碎片电量总和
        long long sum = 0;
        for (int x : arr) {
            if (x > time) {
                num--;
            } else {
                // x <= time，是碎片电池
                sum += x;
            }
            if (sum >= (long long) num * time) {
                // 碎片电量 >= 台数 * 要求
                return true;
            }
        }
        return false;
    }

    // 二分答案法 + 增加分析(贪心)
    // 提交时把函数名改为maxRunTime
    // 时间复杂度O(n * log(max))，额外空间复杂度O(1)
    static long long maxRunTime2(int num, const vector<int>& arr) {
        int max = 0;
        long long sum = 0;
        for (int x : arr) {
            max = std::max(max, x);
            sum += x;
        }
        // 就是增加了这里的逻辑
        if (sum > (long long) max * num) {
            // 所有电池的最大电量是max
            // 如果此时sum > (long long) max * num，
            // 说明 : 最终的供电时间一定在 >= max，而如果最终的供电时间 >= max
            // 说明 : 对于最终的答案X来说，所有电池都是课上讲的"碎片拼接"的概念
            // 那么寻找 ? * num <= sum 的情况中，尽量大的 ? 即可
            // 即sum / num
            return sum / num;
        }
        // 最终的供电时间一定在 < max范围上
        // [0, sum]二分范围，可能定的比较粗，虽然不影响，但毕竟是有点慢
        // [0, max]二分范围！更精细的范围，二分次数会变少
        int ans = 0;
        for (int l = 0, r = max, m; l <= r;) {
            m = l + ((r - l) >> 1);
            if (f2(arr, num, m)) {
                ans = m;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }

    static bool f2(const vector<int>& arr, int num, long long time) {
        // 碎片电量总和
        long long sum = 0;
        for (int x : arr) {
            if (x > time) {
                num--;
            } else {
                sum += x;
            }
            if (sum >= (long long) num * time) {
                return true;
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    int num, n;
    while (cin >> num >> n) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << Code05_MaximumRunningTimeOfNComputers::maxRunTime1(num, arr) << ' '
             << Code05_MaximumRunningTimeOfNComputers::maxRunTime2(num, arr) << '\n';
    }
    return 0;
}
#endif