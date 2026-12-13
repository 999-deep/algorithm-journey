// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  Code06_MinimumNumberRefuelingStops
// 题目：最低加油次数
//   从 0 出发到 target，初始油 startFuel，沿途加油站可加油，求最少加油次数。
// 题目链接：https://leetcode.cn/problems/minimum-number-of-refueling-stops/
// 原文件  ：src/class092/Code06_MinimumNumberRefuelingStops.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MinimumNumberRefuelingStops.cpp -o Code06
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_MinimumNumberRefuelingStops {

    static int minRefuelStops(int target, int startFuel, vector<vector<int>>& stations) {
        if (startFuel >= target) {
            return 0;
        }
        // 大根堆
        priority_queue<int> heap;
        // 包括初始油量 + 沿途加的油，能让你达到什么位置，to
        // 油量可能是 10^9 级别，用 long long 承接更稳
        long long to = startFuel;
        int cnt = 0;
        for (const vector<int>& station : stations) {
            int position = station[0];
            int fuel = station[1];
            if (to < position) {
                while (!heap.empty() && to < position) {
                    to += heap.top();
                    heap.pop();
                    cnt++;
                    if (to >= target) {
                        return cnt;
                    }
                }
                if (to < position) {
                    return -1;
                }
            }
            heap.push(fuel);
        }
        // 代码能走到这里，说明还没到达target
        // 如果还有油，看看能不能冲到target
        while (!heap.empty()) {
            to += heap.top();
            heap.pop();
            cnt++;
            if (to >= target) {
                return cnt;
            }
        }
        return -1;
    }
};

#ifndef NO_MAIN
int main() {
    int target, startFuel, m;
    cin >> target >> startFuel >> m;
    vector<vector<int>> stations(m, vector<int>(2));
    for (int i = 0; i < m; i++) {
        cin >> stations[i][0] >> stations[i][1];
    }
    cout << Code06_MinimumNumberRefuelingStops::minRefuelStops(target, startFuel, stations) << "\n";
    return 0;
}
#endif