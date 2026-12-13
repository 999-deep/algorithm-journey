// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code04_MeetingRoomsII
// 题目：会议室 II（Meeting Rooms II）
//   给定会议时间数组 intervals，intervals[i]=[starti, endi]，
//   返回所需会议室的最小数量。
// 题目链接：https://leetcode.cn/problems/meeting-rooms-ii/
// 原文件  ：src/class089/Code04_MeetingRoomsII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MeetingRoomsII.cpp -o Code04
// ============================================================
// 【说明】课件里点明：这题就是讲解027 的「最多线段重合问题」，
// 牛客链接 https://www.nowcoder.com/practice/1ae8d0b6bb4e4bcdbf64ec491f63fc37
// 【提交格式】LeetCode 提交时把类名 Code04_MeetingRoomsII 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MeetingRoomsII {

    // 按开始时间排序，小根堆存“正在占用的会议室的结束时间”
    // 每个会议开始前，把已经结束的会议室弹掉，再占用一间
    // 堆的大小就是当前同时进行的会议数，取最大值即答案
    static int minMeetingRooms(vector<vector<int>>& meeting) {
        int n = meeting.size();
        sort(meeting.begin(), meeting.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        // Java 的 PriorityQueue<Integer> 默认是小根堆
        priority_queue<int, vector<int>, greater<int>> heap;
        int ans = 0;
        for (int i = 0; i < n; i++) {
            while (!heap.empty() && heap.top() <= meeting[i][0]) {
                heap.pop();
            }
            heap.push(meeting[i][1]);
            ans = max(ans, (int)heap.size());
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<vector<int>> meeting(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cin >> meeting[i][0] >> meeting[i][1];
        }
        cout << Code04_MeetingRoomsII::minMeetingRooms(meeting) << "\n";
    }
    return 0;
}
#endif