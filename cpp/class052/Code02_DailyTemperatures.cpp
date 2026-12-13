// ============================================================
// 第 052 集【必备】单调栈-上  ·  Code02_DailyTemperatures
// 题目：每日温度
//   给定每天的温度，返回每天「下一个更高温度出现在几天后」，等不到就是 0。
// 题目链接：https://leetcode.cn/problems/daily-temperatures/
// 原文件  ：src/class052/Code02_DailyTemperatures.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DailyTemperatures.cpp -o Code02
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DailyTemperatures {

    static const int MAXN = 100001;

    inline static int stack[MAXN];
    inline static int r;

    static vector<int> dailyTemperatures(vector<int> &nums) {
        int n = (int)nums.size();
        vector<int> ans(n);
        r = 0;
        for (int i = 0, cur; i < n; i++) {
            // 相等时候的处理，相等也加入单调栈
            while (r > 0 && nums[stack[r - 1]] < nums[i]) {
                cur = stack[--r];
                ans[cur] = i - cur;
            }
            stack[r++] = i;
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 本地自测：n、n 个温度 -> n 个答案（原 java 无 main，这是 LeetCode 函数题的演示入口）
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) scanf("%d", &nums[i]);
    vector<int> ans = Code02_DailyTemperatures::dailyTemperatures(nums);
    for (int i = 0; i < n; i++) printf("%d%c", ans[i], i + 1 == n ? '\n' : ' ');
    return 0;
}
#endif