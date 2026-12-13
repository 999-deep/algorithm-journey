// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code08_DeliveringBoxes
// 题目：送箱子到码头的最少行程数（LeetCode 1687）
//   一共有 m 个码头，编号 1 ~ m，给定长度为 n 的二维数组 boxes
//   boxes[i][0] 表示 i 号箱子要送往的码头，boxes[i][1] 表示 i 号箱子重量
//   马车一次最多装 a 个箱子，且总重量不能超过 b
//   马车每开动一次行程 +1；箱子必须按 boxes 的顺序装箱、按顺序送出
//   马车上相邻的箱子如果去往同一个码头，认为共享同一趟行程
//   送完所有的货最终要回到仓库，返回至少需要几个行程
// 题目链接：https://leetcode.cn/problems/delivering-boxes-from-storage-to-ports/
// 原文件  ：src/class130/Code08_DeliveringBoxes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_DeliveringBoxes.cpp -o Code08
// 说明    ：LeetCode 模式，提交时把类名改成 Solution（函数名 boxDelivering 不变）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code08_DeliveringBoxes {

    // 贪心分析 + 窗口优化，只用有限几个变量维护窗口信息，无需单调队列/单调栈
    static int boxDelivering(vector<vector<int>>& boxes, int m, int a, int b) {
        (void)m; // 码头个数在原算法里不参与计算，保留参数只为和原题签名一致
        int n = (int)boxes.size();
        // dp[i] : 马车拉完前 i 个货物并回仓库，需要的最少行程
        // 注意这里的 i 是指个数，对应的货物是 boxes[0...i-1]
        vector<int> dp(n + 1);
        dp[1] = 2;
        // 马车最后一趟的货物范围 [l...r]
        // 最后一趟货物的总重量 weight，最后一趟需要的行程 trip
        int weight = boxes[0][1];
        int trip = 2;
        for (int l = 0, r = 1; r < n; r++) {
            weight += boxes[r][1];
            if (boxes[r][0] != boxes[r - 1][0]) {
                trip++;
            }
            // 1) 最后一趟货物的个数超了，最后一趟不得不减少货物
            // 2) 最后一趟货物的总重量超了，最后一趟不得不减少货物
            // 3) 最后一趟最左侧的货，分给之前的过程，如果发现之前过程的 dp 值没变化，那就分出去
            // 最后一趟最左侧的货，分给之前的过程，如果发现之前过程的 dp 值增加了，一定不要分出去
            // 对于这个逻辑，课上进行了重点图解
            while (r - l + 1 > a || weight > b || dp[l] == dp[l + 1]) {
                weight -= boxes[l++][1];
                if (boxes[l][0] != boxes[l - 1][0]) {
                    trip--;
                }
            }
            dp[r + 1] = dp[l] + trip;
        }
        return dp[n];
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // n m a b
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    vector<vector<int>> boxes(n, vector<int>(2));
    for (int i = 0; i < n; i++) {
        cin >> boxes[i][0] >> boxes[i][1];
    }
    cout << Code08_DeliveringBoxes::boxDelivering(boxes, m, a, b) << "\n";
    return 0;
}
#endif