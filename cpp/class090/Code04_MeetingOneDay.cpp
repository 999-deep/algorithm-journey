// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code04_MeetingOneDay
// 题目：会议只占一天的最大会议数量
//   给定若干会议的开始、结束时间，每个会议只需要抽出 1 天参加，
//   同一天只能参加一个会议，求最多能参加几个。
// 题目链接：https://leetcode.cn/problems/maximum-number-of-events-that-can-be-attended/
// 原文件  ：src/class090/Code04_MeetingOneDay.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MeetingOneDay.cpp -o Code04
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code04_MeetingOneDay 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MeetingOneDay {

    static int maxEvents(vector<vector<int>>& events) {
        int n = (int)events.size();
        // events[i][0] : i号会议开始时间
        // events[i][1] : i号会议结束时间
        sort(events.begin(), events.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
        int mn = events[0][0];
        int mx = events[0][1];
        for (int i = 1; i < n; i++) {
            mx = max(mx, events[i][1]);
        }
        // 小根堆 : 会议的结束时间
        priority_queue<int, vector<int>, greater<int>> heap;
        int i = 0, ans = 0;
        for (int day = mn; day <= mx; day++) {
            while (i < n && events[i][0] == day) {
                heap.push(events[i++][1]);
            }
            while (!heap.empty() && heap.top() < day) {
                heap.pop();
            }
            if (!heap.empty()) {
                heap.pop();
                ans++;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<vector<int>> events(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cin >> events[i][0] >> events[i][1];
        }
        cout << Code04_MeetingOneDay::maxEvents(events) << "\n";
    }
    return 0;
}
#endif