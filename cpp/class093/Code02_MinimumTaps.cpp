// ============================================================
// 第 093 集【必备】贪心经典题目专题5  ·  Code02_MinimumTaps
// 题目：灌溉花园的最少水龙头数目（Minimum Number of Taps to
//       Open to Water a Garden）
//   花园是 [0, n]，点 i 的水龙头能浇 [i-ranges[i], i+ranges[i]]，
//   求浇满整个花园的最少水龙头数，浇不满返回 -1。
// 题目链接：https://leetcode.cn/problems/minimum-number-of-taps-to-open-to-water-a-garden/
// 原文件  ：src/class093/Code02_MinimumTaps.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MinimumTaps.cpp -o Code02
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code02_MinimumTaps 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MinimumTaps {

    static int minTaps(int n, vector<int>& ranges) {
        // right[i] = j
        // 所有左边界在i的水龙头里，影响到的最右右边界是j
        vector<int> right(n + 1, 0);
        for (int i = 0, start; i <= n; i++) {
            start = max(0, i - ranges[i]);
            right[start] = max(right[start], i + ranges[i]);
        }
        // 当前ans数量的水龙头打开，影响到的最右右边界
        int cur = 0;
        // 如果再多打开一个水龙头，影响到的最右边界
        int next = 0;
        // 打开水龙头的数量
        int ans = 0;
        for (int i = 0; i < n; i++) {
            // 来到i位置
            // 先更新下一步的next
            next = max(next, right[i]);
            if (i == cur) {
                if (next > i) {
                    cur = next;
                    ans++;
                } else {
                    return -1;
                }
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> ranges(n + 1);
        for (int i = 0; i <= n; i++) {
            cin >> ranges[i];
        }
        cout << Code02_MinimumTaps::minTaps(n, ranges) << "\n";
    }
    return 0;
}
#endif