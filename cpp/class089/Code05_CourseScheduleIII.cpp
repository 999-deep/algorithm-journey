// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code05_CourseScheduleIII
// 题目：课程表 III（Course Schedule III）
//   courses[i]=[durationi, lastDayi]：第 i 门课要上 durationi 天，
//   必须在 lastDayi 之前（含）完成，学期从第 1 天开始，不能同时修，
//   返回最多能修的课程数目。
// 题目链接：https://leetcode.cn/problems/course-schedule-iii/
// 原文件  ：src/class089/Code05_CourseScheduleIII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_CourseScheduleIII.cpp -o Code05
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code05_CourseScheduleIII 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_CourseScheduleIII {

    // 按截止时间排序，大根堆存“已选课程的上课时长”
    // 时间够：直接选；时间不够：如果堆顶（已选里最长的）比当前课还长，
    // 就用当前课把它换掉——课程数不变，总用时变短，给后面留空间。
    static int scheduleCourse(vector<vector<int>>& courses) {
        // 0 : 代价
        // 1 : 截止
        sort(courses.begin(), courses.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        // 大根堆
        priority_queue<int> heap;
        int time = 0;
        for (const vector<int>& c : courses) {
            if (time + c[0] <= c[1]) {
                heap.push(c[0]);
                time += c[0];
            } else {
                // time + c[0] > c[1]
                if (!heap.empty() && heap.top() > c[0]) {
                    time += c[0] - heap.top();
                    heap.pop();
                    heap.push(c[0]);
                }
            }
        }
        return (int)heap.size();
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<vector<int>> courses(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cin >> courses[i][0] >> courses[i][1];
        }
        cout << Code05_CourseScheduleIII::scheduleCourse(courses) << "\n";
    }
    return 0;
}
#endif