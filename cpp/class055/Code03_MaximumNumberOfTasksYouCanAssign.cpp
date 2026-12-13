// ============================================================
// 第 055 集【必备】单调队列-下  ·  Code03_MaximumNumberOfTasksYouCanAssign
// 题目：你可以安排的最多任务数目
//   n 个任务、m 个工人，任务 i 需要 tasks[i] 的力量，工人 j 有 workers[j] 的力量；
//   另有 pills 片药，每片给一个工人 +strength（每人最多一片），求最多能完成多少任务。
// 题目链接：https://leetcode.cn/problems/maximum-number-of-tasks-you-can-assign/
// 原文件  ：src/class055/Code03_MaximumNumberOfTasksYouCanAssign.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MaximumNumberOfTasksYouCanAssign.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 Code03_MaximumNumberOfTasksYouCanAssign 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MaximumNumberOfTasksYouCanAssign {

    inline static vector<int> tasks;

    inline static vector<int> workers;

    static const int MAXN = 50001;

    inline static int deque[MAXN];

    inline static int h, t;

    // 两个数组排序 : O(n * logn) + O(m * logm)
    // 二分答案的过程，每次二分都用一下双端队列 : O((n和m最小值)*log(n和m最小值))
    // 最复杂的反而是排序的过程了，所以时间复杂度O(n * logn) + O(m * logm)
    static int maxTaskAssign(vector<int> ts, vector<int> ws, int pills, int strength) {
        tasks = ts;
        workers = ws;
        sort(tasks.begin(), tasks.end());
        sort(workers.begin(), workers.end());
        int tsize = (int)tasks.size();
        int wsize = (int)workers.size();
        int ans = 0;
        // [0, Math.min(tsize, wsize)]
        for (int l = 0, r = min(tsize, wsize), m; l <= r;) {
            // m中点，一定要完成的任务数量
            m = (l + r) / 2;
            if (f(0, m - 1, wsize - m, wsize - 1, strength, pills)) {
                ans = m;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }

    // tasks[tl....tr]需要力量最小的几个任务
    // workers[wl....wr]力量值最大的几个工人
    // 药效是s，一共有的药pills个
    // 在药的数量不超情况下，能不能每个工人都做一个任务
    static bool f(int tl, int tr, int wl, int wr, int s, int pills) {
        h = t = 0;
        // 已经使用的药的数量
        int cnt = 0;
        for (int i = wl, j = tl; i <= wr; i++) {
            // i : 工人的编号
            // j : 任务的编号
            for (; j <= tr && tasks[j] <= workers[i]; j++) {
                // 工人不吃药的情况下，去解锁任务
                deque[t++] = j;
            }
            if (h < t && tasks[deque[h]] <= workers[i]) {
                h++;
            } else {
                // 吃药之后的逻辑
                for (; j <= tr && tasks[j] <= workers[i] + s; j++) {
                    deque[t++] = j;
                }
                if (h < t) {
                    cnt++;
                    t--;
                } else {
                    return false;
                }
            }
        }
        return cnt <= pills;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 tsize wsize pills strength，
    // 再读 tsize 个任务力量、wsize 个工人力量，输出最多完成数
    int tsize, wsize, pills, strength;
    if (!(cin >> tsize >> wsize >> pills >> strength)) return 0;
    vector<int> ts(tsize), ws(wsize);
    for (int i = 0; i < tsize; i++) cin >> ts[i];
    for (int i = 0; i < wsize; i++) cin >> ws[i];
    cout << Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(ts, ws, pills, strength) << '\n';
    return 0;
}
#endif