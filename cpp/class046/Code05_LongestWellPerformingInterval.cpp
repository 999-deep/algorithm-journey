// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code05_LongestWellPerformingInterval
// 题目：表现良好的最长时间段（Longest Well-Performing Interval）
//   工时 > 8 记「劳累」，否则「不劳累」；求「劳累天数 > 不劳累天数」的最长连续段。
// 题目链接：https://leetcode.cn/problems/longest-well-performing-interval/
// 原文件  ：src/class046/Code05_LongestWellPerformingInterval.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_LongestWellPerformingInterval.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 表现良好的最长时间段
// 给你一份工作时间表 hours，上面记录着某一位员工每天的工作小时数
// 我们认为当员工一天中的工作小时数大于 8 小时的时候，那么这一天就是 劳累的一天
// 所谓 表现良好的时间段 ，意味在这段时间内，「劳累的天数」是严格 大于 不劳累的天数
// 请你返回 表现良好时间段 的最大长度
struct Code05_LongestWellPerformingInterval {

    static int longestWPI(vector<int>& hours) {
        // 某个前缀和，最早出现的位置
        unordered_map<int, int> map;
        // 0这个前缀和，最早出现在-1，一个数也没有的时候
        map[0] = -1;
        int ans = 0;
        for (int i = 0, sum = 0; i < (int)hours.size(); i++) {
            sum += hours[i] > 8 ? 1 : -1;
            if (sum > 0) {
                ans = i + 1;
            } else {
                // sum <= 0
                auto it = map.find(sum - 1);
                if (it != map.end()) {
                    ans = max(ans, i - it->second);
                }
            }
            if (!map.count(sum)) {
                map[sum] = i;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 没有 main（LeetCode 接口题），这里补一个最小演示
    vector<int> hours = {9, 9, 6, 0, 6, 6, 9};
    cout << "longestWPI({9,9,6,0,6,6,9}) = "
         << Code05_LongestWellPerformingInterval::longestWPI(hours)
         << " （期望 3）" << endl;
    vector<int> hours2 = {6, 6, 6};
    cout << "longestWPI({6,6,6}) = "
         << Code05_LongestWellPerformingInterval::longestWPI(hours2)
         << " （期望 0）" << endl;
    return 0;
}
#endif