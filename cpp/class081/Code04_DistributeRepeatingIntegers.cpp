// ============================================================
// 第 081 集【必备】状压dp-下  ·  Code04_DistributeRepeatingIntegers
// 题目：分配重复整数
//   nums 中的数分给 m 位顾客，第 i 位恰好 quantity[i] 个且同值，判断能否满足全部顾客。
// 题目链接：https://leetcode.cn/problems/distribute-repeating-integers/
// 原文件  ：src/class081/Code04_DistributeRepeatingIntegers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DistributeRepeatingIntegers.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 分配重复整数
// 给你一个长度为n的整数数组nums，这个数组中至多有50个不同的值
// 同时你有m个顾客的订单quantity，其中整数quantity[i]是第i位顾客订单的数目
// 请你判断是否能将nums中的整数分配给这些顾客，且满足：
// 第i位顾客恰好有quantity[i]个整数、第i位顾客拿到的整数都是相同的
// 每位顾客都要满足上述两个要求，返回是否能都满足
// 测试链接 : https://leetcode.cn/problems/distribute-repeating-integers/

// 保留原 Java 类名
struct Code04_DistributeRepeatingIntegers {

    // 时间复杂度O(n * 3的m次方)，空间复杂度O(n * 2的m次方)
    // ppt上有时间复杂度解析
    static bool canDistribute(vector<int>& nums, vector<int>& quantity) {
        // 原版没有处理空数组，题目保证 nums 非空；这里补一个防御，避免越界
        if (nums.empty()) {
            return quantity.empty();
        }
        sort(nums.begin(), nums.end());
        int n = 1;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i - 1] != nums[i]) {
                n++;
            }
        }
        vector<int> cnt(n, 0);
        int c = 1;
        for (int i = 1, j = 0; i < (int)nums.size(); i++) {
            if (nums[i - 1] != nums[i]) {
                cnt[j++] = c;
                c = 1;
            } else {
                c++;
            }
        }
        cnt[n - 1] = c;
        int m = (int)quantity.size();
        vector<int> sum(1 << m, 0);
        // 下面这个枚举是生成quantity中的每个子集，所需要数字的个数
        for (int i = 0, v, h; i < (int)quantity.size(); i++) {
            v = quantity[i];
            h = 1 << i;
            for (int j = 0; j < h; j++) {
                sum[h | j] = sum[j] + v;
            }
        }
        vector<vector<int>> dp(1 << m, vector<int>(n, 0));
        return f(cnt, sum, (1 << m) - 1, 0, dp);
    }

    // 当前来到的数字，编号index，个数cnt[index]
    // status : 订单状态，1还需要去满足，0已经满足过了
    static bool f(const vector<int>& cnt, const vector<int>& sum, int status, int index, vector<vector<int>>& dp) {
        if (status == 0) {
            return true;
        }
        // status != 0
        if (index == (int)cnt.size()) {
            return false;
        }
        if (dp[status][index] != 0) {
            return dp[status][index] == 1;
        }
        bool ans = false;
        int k = cnt[index];
        // 这是整个实现最核心的枚举
        // j枚举了status的所有子集状态
        // 建议记住
        for (int j = status; j > 0; j = (j - 1) & status) {
            if (sum[j] <= k && f(cnt, sum, status ^ j, index + 1, dp)) {
                ans = true;
                break;
            }
        }
        if (!ans) {
            ans = f(cnt, sum, status, index + 1, dp);
        }
        dp[status][index] = ans ? 1 : -1;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 输入 n 和 n 个数，再输入 m 和 m 个 quantity，输出 true/false
    int n;
    if (scanf("%d", &n) == 1) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &nums[i]);
        }
        int m;
        scanf("%d", &m);
        vector<int> quantity(m);
        for (int i = 0; i < m; i++) {
            scanf("%d", &quantity[i]);
        }
        printf("%s\n", Code04_DistributeRepeatingIntegers::canDistribute(nums, quantity) ? "true" : "false");
    }
    return 0;
}
#endif