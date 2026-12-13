// ============================================================
// 第 086 集【必备】动态规划中得到具体决策方案的技巧  ·  Code02_SmallestSufficientTeam
// 题目：最小的必要团队（LeetCode 1125）
//   给定需求技能清单 req_skills 和备选人员 people（people[i] 是第 i 人掌握的技能），
//   要求选出人数最少的团队，使每项需求技能至少被一名成员掌握，返回人员编号。
// 题目链接：https://leetcode.cn/problems/smallest-sufficient-team/
// 原文件  ：src/class086/Code02_SmallestSufficientTeam.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SmallestSufficientTeam.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_SmallestSufficientTeam {

    // arr : 每个人所掌握的必要技能的状态
    // m : 人的总数
    // n : 必要技能的数量
    // i : 当前来到第几号人
    // s : 必要技能覆盖的状态
    // 返回 : i....这些人，把必要技能都凑齐，至少需要几个人
    static int f(const vector<int>& arr, int m, int n, int i, int s, vector<vector<int>>& dp) {
        if (s == (1 << n) - 1) {
            // 所有技能已经凑齐了
            return 0;
        }
        // 没凑齐
        if (i == m) {
            // 人已经没了，技能也没凑齐
            // 无效
            return INT_MAX;
        }
        if (dp[i][s] != -1) {
            return dp[i][s];
        }
        // 可能性1 : 不要i号人
        int p1 = f(arr, m, n, i + 1, s, dp);
        // 可能性2 : 要i号人
        int p2 = INT_MAX;
        int next2 = f(arr, m, n, i + 1, s | arr[i], dp);
        if (next2 != INT_MAX) {
            // 后续有效
            p2 = 1 + next2;
        }
        int ans = min(p1, p2);
        dp[i][s] = ans;
        return ans;
    }

    static vector<int> smallestSufficientTeam(vector<string>& skills, vector<vector<string>>& people) {
        int n = (int) skills.size();
        int m = (int) people.size();
        unordered_map<string, int> map;
        int cnt = 0;
        for (const string& s : skills) {
            // 把所有必要技能依次编号
            map[s] = cnt++;
        }
        // arr[i] : 第i号人掌握必要技能的状况，用位信息表示
        vector<int> arr(m, 0);
        for (int i = 0, status; i < m; i++) {
            status = 0;
            for (const string& skill : people[i]) {
                auto it = map.find(skill);
                if (it != map.end()) {
                    // 如果当前技能是必要的
                    // 才设置status
                    status |= 1 << it->second;
                }
            }
            arr[i] = status;
        }
        vector<vector<int>> dp(m, vector<int>(1 << n, -1));
        int size = f(arr, m, n, 0, 0, dp);
        vector<int> ans(size);
        for (int j = 0, i = 0, s = 0; s != (1 << n) - 1; i++) {
            // s还没凑齐
            if (i == m - 1 || dp[i][s] != dp[i + 1][s]) {
                // 当初的决策是选择了i号人
                ans[j++] = i;
                s |= arr[i];
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
// LeetCode 模式，没有 main；这里留一个本地小样例，方便单独编译验证。
int main() {
    vector<string> skills = {"java", "nodejs", "reactjs"};
    vector<vector<string>> people = {{"java"}, {"nodejs"}, {"nodejs", "reactjs"}};
    vector<int> ans = Code02_SmallestSufficientTeam::smallestSufficientTeam(skills, people);
    for (int i = 0; i < (int) ans.size(); i++) {
        cout << ans[i] << (i + 1 == (int) ans.size() ? '\n' : ' ');
    }
    return 0;
}
#endif