// ============================================================
// 第 094 集【必备】贪心经典题目专题6  ·  Code01_EliminateMaximumMonsters
// 题目：消灭怪物的最大数量（LeetCode 1921）
//   给定 dist、speed 两个数组：dist[i] 是第 i 个怪物与城市的初始距离，
//   speed[i] 是它的速度。武器充一次电要 1 分钟、开局满电、一次只能杀一个；
//   怪物从 0 时刻开始走，任何怪物到达城市（哪怕正好在某一分钟开始时到）就输。
//   返回输掉游戏前最多能消灭的怪物数量。
// 题目链接：https://leetcode.cn/problems/eliminate-maximum-number-of-monsters/
// 原文件  ：src/class094/Code01_EliminateMaximumMonsters.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_EliminateMaximumMonsters.cpp -o Code01
// ============================================================
// 【提交格式】LeetCode 模式：提交时把类名 Code01_EliminateMaximumMonsters 改成 Solution。
//   本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名。
// 【思路】先算出每个怪物的到达时间 time[i] = ceil(dist[i] / speed[i])，
//   越早到的越要先杀，所以按 time 升序排序。
//   第 i 个（0 开始）怪物被杀死时，游戏已经过了 i 分钟，
//   若 time[i] <= i，说明它在第 i 分钟之前（含第 i 分钟开始）就到了，此时只能杀掉前 i 个。
// 【C++ 移植要点】Arrays.sort(int[]) → std::sort；向上取整沿用 (a + b - 1) / b，
//   dist、speed 最大 10^5，a + b - 1 不会溢出 int。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_EliminateMaximumMonsters {

    static int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
        int n = (int)dist.size();
        vector<int> time(n);
        for (int i = 0; i < n; i++) {
            // a / b 向上取整 -> (a + b - 1) / b
            time[i] = (dist[i] + speed[i] - 1) / speed[i];
        }
        sort(time.begin(), time.end());
        for (int i = 0; i < n; i++) {
            // 当前来到i的时刻
            if (time[i] <= i) {
                return i;
            }
        }
        return n;
    }
};

#ifndef NO_MAIN
// 本地自测入口（LeetCode 原题没有 main）：先读 n，再读 dist[0..n-1]、speed[0..n-1]
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> dist(n), speed(n);
    for (int i = 0; i < n; i++) {
        cin >> dist[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> speed[i];
    }
    cout << Code01_EliminateMaximumMonsters::eliminateMaximum(dist, speed) << "\n";
    return 0;
}
#endif