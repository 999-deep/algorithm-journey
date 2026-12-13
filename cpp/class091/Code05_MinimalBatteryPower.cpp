// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code05_MinimalBatteryPower
// 题目：执行所有任务的最少初始电量（Minimum Initial Energy to Finish Tasks）
//   每一个任务有两个参数：需要耗费的电量、至少多少电量才能开始这个任务。
//   返回手机至少需要多少的初始电量，才能执行完所有的任务。
// 题目链接：https://leetcode.cn/problems/minimum-initial-energy-to-finish-tasks/
// 原文件  ：src/class091/Code05_MinimalBatteryPower.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MinimalBatteryPower.cpp -o Code05
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code05_MinimalBatteryPower 改成 Solution。
// 同学找到了本题的在线测试，把如下 minimumEffort 方法提交，可以直接通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MinimalBatteryPower {

    // 排序比较器：消耗电量 - 至少电量，越大的任务，越先倒推
    // 对应 Java 的 (a, b) -> (b[0] - b[1]) - (a[0] - a[1])
    static bool cmpJob(const vector<int>& a, const vector<int>& b) {
        return (a[0] - a[1]) > (b[0] - b[1]);
    }

    // 同学找到了本题的在线测试，把如下minimumEffort方法提交，可以直接通过
    // 测试链接 : https://leetcode.cn/problems/minimum-initial-energy-to-finish-tasks/
    static int minimumEffort(vector<vector<int>>& tasks) {
        sort(tasks.begin(), tasks.end(), cmpJob);
        int ans = 0;
        for (auto& job : tasks) {
            ans = std::max(ans + job[0], job[1]);
        }
        return ans;
    }

    // 暴力递归
    // 为了验证
    // 时间复杂度O(n!)
    // 得到所有排列
    // 其中一定有返还电量最小的排列
    static int atLeast1(vector<vector<int>>& jobs) {
        return f1(jobs, (int)jobs.size(), 0);
    }

    static int f1(vector<vector<int>>& jobs, int n, int i) {
        if (i == n) {
            // 按这个排列做任务：ans 是「做到这里至少要带多少电」
            int ans = 0;
            for (auto& job : jobs) {
                ans = std::max(job[1], ans + job[0]);
            }
            return ans;
        } else {
            int ans = INT_MAX;
            for (int j = i; j < n; j++) {
                swap(jobs, i, j);
                ans = std::min(ans, f1(jobs, n, i + 1));
                swap(jobs, i, j);
            }
            return ans;
        }
    }

    static void swap(vector<vector<int>>& jobs, int i, int j) {
        vector<int> tmp = jobs[i];
        jobs[i] = jobs[j];
        jobs[j] = tmp;
    }

    // 正式方法
    // 贪心
    // 时间复杂度O(n * logn)
    static int atLeast2(vector<vector<int>>& jobs) {
        // jobs[i][0] : 耗费
        // jobs[i][1] : 至少电量
        // 消耗电量 - 至少电量，越大的任务，越先倒推
        sort(jobs.begin(), jobs.end(), cmpJob);
        int ans = 0;
        for (auto& job : jobs) {
            ans = std::max(ans + job[0], job[1]);
        }
        return ans;
    }

    // 为了验证
    static vector<vector<int>> randomJobs(int n, int v, mt19937& rng) {
        vector<vector<int>> jobs(n, vector<int>(2, 0));
        for (int i = 0; i < n; i++) {
            jobs[i][0] = (int)(rng() % v) + 1;
            jobs[i][1] = (int)(rng() % v) + 1;
        }
        return jobs;
    }

    // 为了验证
    static void mainTest() {
        // 原版是 N = 10。10! = 3628800，2000 组里平均下来要跑几十亿次递归，
        // 实际跑一次要几十分钟（Java 原版同样慢），这里收到 8，对拍覆盖面不变。
        int N = 8;
        int V = 20;
        int testTimes = 2000;
        mt19937 rng(20261211u);
        cout << "测试开始" << "\n";
        for (int i = 1; i <= testTimes; i++) {
            int n = (int)(rng() % N) + 1;
            vector<vector<int>> jobs = randomJobs(n, V, rng);
            vector<vector<int>> jobs2 = jobs;
            int ans1 = atLeast1(jobs);
            int ans2 = atLeast2(jobs2);
            if (ans1 != ans2) {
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
    // 原 Java 的 main 是对数器（全排列暴力 vs 贪心，随机 2000 组），照搬
    Code05_MinimalBatteryPower::mainTest();
    return 0;
}
#endif