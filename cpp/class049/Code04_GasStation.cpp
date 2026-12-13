// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code04_GasStation
// 题目：加油站（Gas Station）
//   环形路上 n 个加油站，gas[i] 是油量、cost[i] 是到下一站的耗油；
//   从某站空箱出发能否绕行一周，能则返回该站编号，否则 -1（有解则唯一）。
// 题目链接：https://leetcode.cn/problems/gas-station/
// 原文件  ：src/class049/Code04_GasStation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_GasStation.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 Code04_GasStation 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_GasStation {

    // 原方法，保留方法名和变量名
    static int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n = (int)gas.size();
        // 本来下标是0..n-1，但是扩充到0..2*n-1，i位置的余量信息在(r%n)位置
        // 窗口范围是[l, r)，左闭右开，也就是说窗口是[l..r-1]，r是到不了的位置
        for (int l = 0, r = 0, sum; l < n; l = r + 1, r = l) {
            sum = 0;
            while (sum + gas[r % n] - cost[r % n] >= 0) {
                // r位置即将右扩，窗口会变大
                if (r - l + 1 == n) { // 此时检查是否已经转了一圈
                    return l;
                }
                // r位置进入窗口，累加和加上r位置的余量
                sum += gas[r % n] - cost[r % n];
                // r右扩，窗口变大了
                r++;
            }
        }
        return -1;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 n，再读 n 个 gas、n 个 cost
    int n;
    if (!(cin >> n)) return 0;
    vector<int> gas(n), cost(n);
    for (int i = 0; i < n; i++) cin >> gas[i];
    for (int i = 0; i < n; i++) cin >> cost[i];
    cout << Code04_GasStation::canCompleteCircuit(gas, cost) << '\n';
    return 0;
}
#endif