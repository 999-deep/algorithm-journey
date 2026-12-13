// ============================================================
// 第 077 集【必备】区间dp-下  ·  Code04_RemoveBoxes
// 题目：移除盒子
//   boxes 里同色连续 k 个可以一次性移除，得 k*k 分，求移除全部的最大得分。
// 题目链接：https://leetcode.cn/problems/remove-boxes/
// 原文件  ：src/class077/Code04_RemoveBoxes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_RemoveBoxes.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 移除盒子
// 给出一些不同颜色的盒子boxes，盒子的颜色由不同的正数表示
// 你将经过若干轮操作去去掉盒子，直到所有的盒子都去掉为止
// 每一轮你可以移除具有相同颜色的连续 k 个盒子（k >= 1）
// 这样一轮之后你将得到 k * k 个积分
// 返回你能获得的最大积分总和
// 测试链接 : https://leetcode.cn/problems/remove-boxes/

// 保留原 Java 类名
struct Code04_RemoveBoxes {

    // 时间复杂度O(n^4)
    static int removeBoxes(vector<int>& boxes) {
        int n = (int)boxes.size();
        // 原 Java 是 int[n][n][n]，这里同样三维，最内层 k 表示前面跟着几个同色盒子
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(n, 0)));
        return f(boxes, 0, n - 1, 0, dp);
    }

    // boxes[l....r]范围上要去消除，前面跟着k个连续的和boxes[l]颜色一样的盒子
    // 这种情况下，返回最大得分
    static int f(vector<int>& boxes, int l, int r, int k, vector<vector<vector<int>>>& dp) {
        if (l > r) {
            return 0;
        }
        // l <= r
        if (dp[l][r][k] > 0) {
            return dp[l][r][k];
        }
        int s = l;
        while (s + 1 <= r && boxes[l] == boxes[s + 1]) {
            s++;
        }
        // boxes[l...s]都是一种颜色，boxes[s+1]就不是同一种颜色了
        // cnt是总前缀数量 : 之前的相同前缀(k个) + l...s这个颜色相同的部分(s-l+1个)
        int cnt = k + s - l + 1;
        // 可能性1 : 前缀先消
        int ans = cnt * cnt + f(boxes, s + 1, r, 0, dp);
        // 可能性2 : 讨论前缀跟着哪个后，一起消掉
        for (int m = s + 2; m <= r; m++) {
            if (boxes[l] == boxes[m] && boxes[m - 1] != boxes[m]) {
                // boxes[l] == boxes[m]是必须条件
                // boxes[m - 1] != boxes[m]是剪枝条件，避免不必要的调用
                ans = max(ans, f(boxes, s + 1, m - 1, 0, dp) + f(boxes, m, r, cnt, dp));
            }
        }
        dp[l][r][k] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 本地自测：先读 n，再读 n 个颜色
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> boxes(n);
    for (int i = 0; i < n; i++) {
        cin >> boxes[i];
    }
    cout << Code04_RemoveBoxes::removeBoxes(boxes) << '\n';
    return 0;
}
#endif