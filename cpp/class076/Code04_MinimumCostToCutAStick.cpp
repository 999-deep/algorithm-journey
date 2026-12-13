// ============================================================
// 第 076 集【必备】区间dp-上  ·  Code04_MinimumCostToCutAStick
// 题目：切棍子的最小成本（LeetCode 1547）
//   长 n 的棍子，给出要切的 m 个位置，每切一刀花「当前这段的长度」，求切完全部切点的最小总成本。
// 题目链接：https://leetcode.cn/problems/minimum-cost-to-cut-a-stick/
// 原文件  ：src/class076/Code04_MinimumCostToCutAStick.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MinimumCostToCutAStick.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           两版：记忆化搜索 -> 严格位置依赖
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 切棍子的最小成本
// 有一根长度为n个单位的木棍，棍上从0到n标记了若干位置
// 给你一个整数数组cuts，其中cuts[i]表示你需要将棍子切开的位置
// 你可以按顺序完成切割，也可以根据需要更改切割的顺序
// 每次切割的成本都是当前要切割的棍子的长度，切棍子的总成本是历次切割成本的总和
// 对棍子进行切割将会把一根木棍分成两根较小的木棍
// 这两根木棍的长度和就是切割前木棍的长度
// 返回切棍子的最小总成本
// 测试链接 : https://leetcode.cn/problems/minimum-cost-to-cut-a-stick/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_MinimumCostToCutAStick {

    // 记忆化搜索
    static int minCost1(int n, vector<int> cuts) {
        int m = (int)cuts.size();
        sort(cuts.begin(), cuts.end());
        vector<int> arr(m + 2, 0);
        arr[0] = 0;
        for (int i = 1; i <= m; i++) {
            arr[i] = cuts[i - 1];
        }
        arr[m + 1] = n;
        vector<vector<int>> dp(m + 2, vector<int>(m + 2, -1));
        return f(arr, 1, m, dp);
    }

    // 切点[l....r]，决定一个顺序
    // 让切点都切完，总代价最小
    static int f(vector<int>& arr, int l, int r, vector<vector<int>>& dp) {
        if (l > r) {
            return 0;
        }
        if (l == r) {
            return arr[r + 1] - arr[l - 1];
        }
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        int ans = INT_MAX;
        for (int k = l; k <= r; k++) {
            ans = min(ans, f(arr, l, k - 1, dp) + f(arr, k + 1, r, dp));
        }
        ans += arr[r + 1] - arr[l - 1];
        dp[l][r] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int minCost2(int n, vector<int> cuts) {
        int m = (int)cuts.size();
        sort(cuts.begin(), cuts.end());
        vector<int> arr(m + 2, 0);
        arr[0] = 0;
        for (int i = 1; i <= m; i++) {
            arr[i] = cuts[i - 1];
        }
        arr[m + 1] = n;
        vector<vector<int>> dp(m + 2, vector<int>(m + 2, 0));
        for (int i = 1; i <= m; i++) {
            dp[i][i] = arr[i + 1] - arr[i - 1];
        }
        for (int l = m - 1; l >= 1; l--) {
            for (int r = l + 1; r <= m; r++) {
                int next = INT_MAX;
                for (int k = l; k <= r; k++) {
                    next = min(next, dp[l][k - 1] + dp[k + 1][r]);
                }
                dp[l][r] = arr[r + 1] - arr[l - 1] + next;
            }
        }
        return dp[1][m];
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：n m，随后 m 个切点位置
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> cuts(m);
    for (int i = 0; i < m; i++) cin >> cuts[i];
    cout << Code04_MinimumCostToCutAStick::minCost2(n, cuts) << "\n";
    return 0;
}
#endif