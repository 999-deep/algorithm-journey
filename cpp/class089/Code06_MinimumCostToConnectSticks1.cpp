// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code06_MinimumCostToConnectSticks1
// 题目：连接棒材的最低费用（LeetCode 版）
//   每次支付 x+y 把两根长度 x、y 的棍子连成一根，直到只剩一根，
//   求最小总费用。
// 题目链接：https://leetcode.cn/problems/minimum-cost-to-connect-sticks/
// 原文件  ：src/class089/Code06_MinimumCostToConnectSticks1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MinimumCostToConnectSticks1.cpp -o Code06_1
// ============================================================
// 【说明】和 Code06_...2 是同一个贪心（哈夫曼/合并果子）：
//   每次取最小的两根合并。1 是 LeetCode 接口版，2 是洛谷 P1090 的
//   ACM 版（手写堆 + 多组输入）。
// 【提交格式】LeetCode 提交时把类名 Code06_MinimumCostToConnectSticks1 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_MinimumCostToConnectSticks1 {

    static int connectSticks(vector<int>& arr) {
        // 小根堆
        priority_queue<int, vector<int>, greater<int>> heap;
        for (int i = 0; i < (int)arr.size(); i++) {
            heap.push(arr[i]);
        }
        // 【C++ 移植】LeetCode 数据范围内答案最大约 1.33e9，仍在 int 内；
        // 但累加过程用 long long 更稳，最后再收窄回 int。
        long long sum = 0;
        int cur = 0;
        while (heap.size() > 1) {
            cur = heap.top();
            heap.pop();
            cur += heap.top();
            heap.pop();
            sum += cur;
            heap.push(cur);
        }
        return (int)sum;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << Code06_MinimumCostToConnectSticks1::connectSticks(arr) << "\n";
    }
    return 0;
}
#endif