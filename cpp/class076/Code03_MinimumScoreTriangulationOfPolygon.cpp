// ============================================================
// 第 076 集【必备】区间dp-上  ·  Code03_MinimumScoreTriangulationOfPolygon
// 题目：多边形三角剖分的最低得分（LeetCode 1039）
//   凸 n 边形每个顶点有权值，剖成 n-2 个三角形，分数为各三角形三顶点乘积之和，求最低分。
// 题目链接：https://leetcode.cn/problems/minimum-score-triangulation-of-polygon/
// 原文件  ：src/class076/Code03_MinimumScoreTriangulationOfPolygon.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumScoreTriangulationOfPolygon.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           两版：记忆化搜索 -> 严格位置依赖
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 多边形三角剖分的最低得分
// 你有一个凸的 n 边形，其每个顶点都有一个整数值
// 给定一个整数数组values，其中values[i]是第i个顶点的值(顺时针顺序)
// 假设将多边形 剖分 为 n - 2 个三角形
// 对于每个三角形，该三角形的值是顶点标记的乘积
// 三角剖分的分数是进行三角剖分后所有 n - 2 个三角形的值之和
// 返回 多边形进行三角剖分后可以得到的最低分
// 测试链接 : https://leetcode.cn/problems/minimum-score-triangulation-of-polygon/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_MinimumScoreTriangulationOfPolygon {

    // 记忆化搜索
    static int minScoreTriangulation1(vector<int>& arr) {
        int n = (int)arr.size();
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return f(arr, 0, n - 1, dp);
    }

    static int f(vector<int>& arr, int l, int r, vector<vector<int>>& dp) {
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        int ans = INT_MAX;
        if (l == r || l == r - 1) {
            ans = 0;
        } else {
            // l....r >=3
            // 0..1..2..3..4...5
            for (int m = l + 1; m < r; m++) {
                // l m r
                ans = min(ans, f(arr, l, m, dp) + f(arr, m, r, dp) + arr[l] * arr[m] * arr[r]);
            }
        }
        dp[l][r] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int minScoreTriangulation2(vector<int>& arr) {
        int n = (int)arr.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int l = n - 3; l >= 0; l--) {
            for (int r = l + 2; r < n; r++) {
                dp[l][r] = INT_MAX;
                for (int m = l + 1; m < r; m++) {
                    dp[l][r] = min(dp[l][r], dp[l][m] + dp[m][r] + arr[l] * arr[m] * arr[r]);
                }
            }
        }
        return dp[0][n - 1];
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：n，随后 n 个顶点的值
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << Code03_MinimumScoreTriangulationOfPolygon::minScoreTriangulation2(arr) << "\n";
    return 0;
}
#endif