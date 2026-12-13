// ============================================================
// 第 083 集【必备】动态规划中用观察优化枚举的技巧-下  ·  Code01_MaximumProfitInJobScheduling
// 题目：规划兼职工作（Maximum Profit in Job Scheduling）
//   n 份兼职，第 i 份从 startTime[i] 开始、endTime[i] 结束、报酬 profit[i]，
//   时间重叠的两份不能同时做（在 X 结束可立刻接 X 开始的那份），求最大报酬。
// 题目链接：https://leetcode.cn/problems/maximum-profit-in-job-scheduling/
// 原文件  ：src/class083/Code01_MaximumProfitInJobScheduling.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximumProfitInJobScheduling.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 规划兼职工作
// 你打算利用空闲时间来做兼职工作赚些零花钱，这里有n份兼职工作
// 每份工作预计从startTime[i]开始、endTime[i]结束，报酬为profit[i]
// 返回可以获得的最大报酬
// 注意，时间上出现重叠的 2 份工作不能同时进行
// 如果你选择的工作在时间X结束，那么你可以立刻进行在时间X开始的下一份工作
// 测试链接 : https://leetcode.cn/problems/maximum-profit-in-job-scheduling/

// 保留原 Java 类名
struct Code01_MaximumProfitInJobScheduling {

    static const int MAXN = 50001;

    // 原 java 是 int jobs[MAXN][3]，直接 sort 一个 int[N][3] 在 C++ 里不行：
    // 内建数组不可赋值（sort 需要移动元素），这里换成 array<int,3>，用法 jobs[i][j] 完全不变。
    inline static array<int, 3> jobs[MAXN];

    inline static int dp[MAXN];

    static int jobScheduling(const vector<int>& startTime, const vector<int>& endTime, const vector<int>& profit) {
        int n = (int) startTime.size();
        for (int i = 0; i < n; i++) {
            jobs[i][0] = startTime[i];
            jobs[i][1] = endTime[i];
            jobs[i][2] = profit[i];
        }
        // 工作按照结束时间从小到大排序
        sort(jobs, jobs + n, [](const array<int, 3>& a, const array<int, 3>& b) { return a[1] < b[1]; });
        dp[0] = jobs[0][2];
        for (int i = 1, start; i < n; i++) {
            start = jobs[i][0];
            dp[i] = jobs[i][2];
            if (jobs[0][1] <= start) {
                dp[i] += dp[find(i - 1, start)];
            }
            dp[i] = max(dp[i], dp[i - 1]);
        }
        return dp[n - 1];
    }

    // job[0...i]范围上，找到结束时间 <= start，最右的下标
    static int find(int i, int start) {
        int ans = 0;
        int l = 0;
        int r = i;
        int m;
        while (l <= r) {
            m = (l + r) / 2;
            if (jobs[m][1] <= start) {
                ans = m;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里给一个自测入口：
    // 输入 n，然后 n 行 start end profit，输出 jobScheduling 的结果
    int n;
    if (scanf("%d", &n) == 1) {
        vector<int> startTime(n), endTime(n), profit(n);
        for (int i = 0; i < n; i++) {
            scanf("%d %d %d", &startTime[i], &endTime[i], &profit[i]);
        }
        printf("%d\n", Code01_MaximumProfitInJobScheduling::jobScheduling(startTime, endTime, profit));
    }
    return 0;
}
#endif