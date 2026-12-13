// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code03_MeetingMonopoly1
// 题目：会议必须独占时间段的最大会议数量
//   给定若干会议的开始、结束时间，参加某个会议期间不能参加别的会议，
//   求最多能参加几个会议。附带 LeetCode 435 的做法（至少删除几个）。
// 题目链接：https://leetcode.cn/problems/non-overlapping-intervals/
// 原文件  ：src/class090/Code03_MeetingMonopoly1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MeetingMonopoly1.cpp -o Code03
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code03_MeetingMonopoly1 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MeetingMonopoly1 {

    // 测试链接 :https://leetcode.cn/problems/non-overlapping-intervals/
    // 测试链接中，问至少删除多少会议，可以让剩下的会议都不重合
    // 那么求出，最多能不重合的参加多少会议，然后 n - 这个数量，就是答案
    // 同时注意，测试链接中，会议的时间点范围[- 5 * 10 ^ 4 ~ + 5 * 10 ^ 4]
    // 其实就是课上讲的方法，稍微改动一下即可，改动的地方已经加上注释
    static int eraseOverlapIntervals(vector<vector<int>>& meeting) {
        sort(meeting.begin(), meeting.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int n = (int)meeting.size();
        int ans = 0;
        // cur初始设置为-50001，因为题目数据状况如此
        for (int i = 0, cur = -50001; i < n; i++) {
            if (cur <= meeting[i][0]) {
                ans++;
                cur = meeting[i][1];
            }
        }
        // 会议总数 - 参加的最大会议数量
        return n - ans;
    }

    // 暴力方法
    // 为了验证
    // 时间复杂度O(n!)
    static int maxMeeting1(vector<vector<int>>& meeting) {
        return f(meeting, (int)meeting.size(), 0);
    }

    // 把所有会议全排列
    // 其中一定有安排会议次数最多的排列
    static int f(vector<vector<int>>& meeting, int n, int i) {
        int ans = 0;
        if (i == n) {
            for (int j = 0, cur = -1; j < n; j++) {
                if (cur <= meeting[j][0]) {
                    ans++;
                    cur = meeting[j][1];
                }
            }
        } else {
            for (int j = i; j < n; j++) {
                swap(meeting, i, j);
                ans = max(ans, f(meeting, n, i + 1));
                swap(meeting, i, j);
            }
        }
        return ans;
    }

    static void swap(vector<vector<int>>& meeting, int i, int j) {
        vector<int> tmp = meeting[i];
        meeting[i] = meeting[j];
        meeting[j] = tmp;
    }

    // 正式方法
    // 时间复杂度O(n*logn)
    static int maxMeeting2(vector<vector<int>>& meeting) {
        // meeting[i][0] : i号会议开始时间
        // meeting[i][1] : i号会议结束时间
        sort(meeting.begin(), meeting.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int n = (int)meeting.size();
        int ans = 0;
        for (int i = 0, cur = -1; i < n; i++) {
            if (cur <= meeting[i][0]) {
                ans++;
                cur = meeting[i][1];
            }
        }
        return ans;
    }

    // 为了验证
    // 生成随机会议
    static vector<vector<int>> randomMeeting(int n, int m) {
        vector<vector<int>> ans(n, vector<int>(2));
        for (int i = 0, a, b; i < n; i++) {
            a = rand() % m;
            b = rand() % m;
            if (a == b) {
                ans[i][0] = a;
                ans[i][1] = a + 1;
            } else {
                ans[i][0] = min(a, b);
                ans[i][1] = max(a, b);
            }
        }
        return ans;
    }

    // 对数器
    // 为了验证
    static void selfTest() {
        int N = 10;
        int M = 12;
        int testTimes = 2000;
        cout << "测试开始" << "\n";
        for (int i = 1; i <= testTimes; i++) {
            int n = rand() % N + 1;
            vector<vector<int>> meeting = randomMeeting(n, M);
            int ans1 = maxMeeting1(meeting);
            int ans2 = maxMeeting2(meeting);
            if (ans1 != ans2) {
                // 如果出错了
                // 可以增加打印行为找到一组出错的例子
                // 然后去debug
                cout << "出错了！" << "\n";
            }
            if (i % 100 == 0) {
                cout << "测试到第" << i << "组" << "\n";
            }
        }
        cout << "测试结束" << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    bool hasInput = false;
    while (cin >> n) {
        hasInput = true;
        vector<vector<int>> meeting(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cin >> meeting[i][0] >> meeting[i][1];
        }
        vector<vector<int>> copy = meeting;
        cout << Code03_MeetingMonopoly1::maxMeeting2(meeting) << " "
             << Code03_MeetingMonopoly1::eraseOverlapIntervals(copy) << "\n";
    }
    if (!hasInput) {   // 没有输入时还原原 Java main 的对数器
        Code03_MeetingMonopoly1::selfTest();
    }
    return 0;
}
#endif