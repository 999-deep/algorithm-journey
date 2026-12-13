// ============================================================
// 第 080 集【必备】状压dp-上  ·  Code02_MatchsticksToSquare
// 题目：火柴拼正方形（Matchsticks to Square）
//   用全部火柴（不能折断、每根用一次）拼成一个正方形，判断可行性。
// 题目链接：https://leetcode.cn/problems/matchsticks-to-square/
// 原文件  ：src/class080/Code02_MatchsticksToSquare.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MatchsticksToSquare.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 火柴拼正方形
// 你将得到一个整数数组 matchsticks
// 其中 matchsticks[i] 是第 i 个火柴棒的长度
// 你要用 所有的火柴棍 拼成一个正方形
// 你 不能折断 任何一根火柴棒，但你可以把它们连在一起，而且每根火柴棒必须 使用一次
// 如果你能拼出正方形，则返回 true ，否则返回 false
// 测试链接 : https://leetcode.cn/problems/matchsticks-to-square/

// 保留原 Java 类名
struct Code02_MatchsticksToSquare {

    static bool makesquare(vector<int>& nums) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        if (sum % 4 != 0) {
            return false;
        }
        int n = (int)nums.size();
        vector<int> dp(1 << n, 0);
        return f(nums, sum / 4, (1 << n) - 1, 0, 4, dp);
    }

    // limit : 每条边规定的长度
    // status : 表示哪些数字还可以选
    // cur : 当前要解决的这条边已经形成的长度
    // rest : 一共还有几条边没有解决
    // 返回 : 能否用光所有火柴去解决剩下的所有边
    // 因为调用子过程之前，一定保证每条边累加起来都不超过limit
    // 所以status是决定cur和rest的，关键可变参数只有status
    static bool f(vector<int>& nums, int limit, int status, int cur, int rest, vector<int>& dp) {
        if (rest == 0) {
            return status == 0;
        }
        if (dp[status] != 0) {
            return dp[status] == 1;
        }
        bool ans = false;
        for (int i = 0; i < (int)nums.size(); i++) {
            // 考察每一根火柴，只能使用状态为1的火柴
            if ((status & (1 << i)) != 0 && cur + nums[i] <= limit) {
                if (cur + nums[i] == limit) {
                    ans = f(nums, limit, status ^ (1 << i), 0, rest - 1, dp);
                } else {
                    ans = f(nums, limit, status ^ (1 << i), cur + nums[i], rest, dp);
                }
                if (ans) {
                    break;
                }
            }
        }
        dp[status] = ans ? 1 : -1;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 第一行 n，第二行 n 个火柴长度
    int n;
    if (scanf("%d", &n) == 1) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &nums[i]);
        }
        printf("%s\n", Code02_MatchsticksToSquare::makesquare(nums) ? "true" : "false");
    }
    return 0;
}
#endif