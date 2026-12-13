// ============================================================
// 第 076 集【必备】区间dp-上  ·  Code05_BurstBalloons
// 题目：戳气球（LeetCode 312）
//   n 个气球，戳破第 i 个得 nums[i-1]*nums[i]*nums[i+1]（越界视为 1），求最大总硬币数。
// 题目链接：https://leetcode.cn/problems/burst-balloons/
// 原文件  ：src/class076/Code05_BurstBalloons.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_BurstBalloons.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           两版：记忆化搜索 -> 严格位置依赖
//           本体是区间 dp 的招牌：「枚举最后一个被戳破」让左右两侧天然独立。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 戳气球
// 有 n 个气球，编号为0到n-1，每个气球上都标有一个数字，这些数字存在数组nums中
// 现在要求你戳破所有的气球。戳破第 i 个气球
// 你可以获得 nums[i - 1] * nums[i] * nums[i + 1] 枚硬币
// 这里的 i - 1 和 i + 1 代表和 i 相邻的两个气球的序号
// 如果 i - 1或 i + 1 超出了数组的边界，那么就当它是一个数字为 1 的气球
// 求所能获得硬币的最大数量
// 测试链接 : https://leetcode.cn/problems/burst-balloons/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code05_BurstBalloons {

    // 记忆化搜索
    static int maxCoins1(vector<int>& nums) {
        int n = (int)nums.size();
        // 原版对 n == 0 没有保护：f(arr, 1, 0) 会读到 dp[1][0] == -1 直接返回 -1。
        // 题目保证 n >= 1，这里补一行守卫，行为与「零个气球得 0 分」一致。
        if (n == 0) {
            return 0;
        }
        // a b c d e
        // 1 a b c d e 1
        vector<int> arr(n + 2, 0);
        arr[0] = 1;
        arr[n + 1] = 1;
        for (int i = 0; i < n; i++) {
            arr[i + 1] = nums[i];
        }
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, -1));
        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j++) {
                dp[i][j] = -1;
            }
        }
        return f(arr, 1, n, dp);
    }

    // arr[l...r]这些气球决定一个顺序，获得最大得分返回！
    // 一定有 : arr[l-1]一定没爆！
    // 一定有 : arr[r+1]一定没爆！
    // 尝试每个气球最后打爆
    static int f(vector<int>& arr, int l, int r, vector<vector<int>>& dp) {
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        int ans;
        if (l == r) {
            ans = arr[l - 1] * arr[l] * arr[r + 1];
        } else {
            // l   ....r
            // l +1 +2 .. r
            ans = max(
                    arr[l - 1] * arr[l] * arr[r + 1] + f(arr, l + 1, r, dp), // l位置的气球最后打爆
                    arr[l - 1] * arr[r] * arr[r + 1] + f(arr, l, r - 1, dp)); // r位置的气球最后打爆
            for (int k = l + 1; k < r; k++) {
                // k位置的气球最后打爆
                // l...k-1  k  k+1...r
                ans = max(ans, arr[l - 1] * arr[k] * arr[r + 1] + f(arr, l, k - 1, dp) + f(arr, k + 1, r, dp));
            }
        }
        dp[l][r] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int maxCoins2(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) {
            return 0;
        }
        vector<int> arr(n + 2, 0);
        arr[0] = 1;
        arr[n + 1] = 1;
        for (int i = 0; i < n; i++) {
            arr[i + 1] = nums[i];
        }
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));
        for (int i = 1; i <= n; i++) {
            dp[i][i] = arr[i - 1] * arr[i] * arr[i + 1];
        }
        for (int l = n; l >= 1; l--) {
            for (int r = l + 1; r <= n; r++) {
                int ans = max(arr[l - 1] * arr[l] * arr[r + 1] + dp[l + 1][r],
                              arr[l - 1] * arr[r] * arr[r + 1] + dp[l][r - 1]);
                for (int k = l + 1; k < r; k++) {
                    ans = max(ans, arr[l - 1] * arr[k] * arr[r + 1] + dp[l][k - 1] + dp[k + 1][r]);
                }
                dp[l][r] = ans;
            }
        }
        return dp[1][n];
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：n，随后 n 个气球上的数字
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << Code05_BurstBalloons::maxCoins2(nums) << "\n";
    return 0;
}
#endif