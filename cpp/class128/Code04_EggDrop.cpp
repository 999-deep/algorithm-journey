// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code04_EggDrop
// 题目：大楼扔鸡蛋（Super Egg Drop）
//   k 枚相同鸡蛋、n 层楼，一定存在楼层 f(0<=f<=n)，>f 扔必碎、<=f 扔不碎。
//   返回最少扔几次，能确保测出 f。
// 题目链接：https://leetcode.cn/problems/super-egg-drop/
// 原文件  ：src/class128/Code04_EggDrop.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_EggDrop.cpp -o Code04_EggDrop
// 说明    ：LeetCode 模式，原 java 没有 main。
//           提交 LeetCode 时把类名 Code04_EggDrop 改成 Solution。
//           这里的 main 只是编译/自测用的示例（读 k n，输出答案），
//           被 #ifndef NO_MAIN 包住，LeetCode 会忽略 main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_EggDrop {

    // 最优解
    // 换个状态：dp[i][j] = i 枚鸡蛋、扔 j 次，最多能确定多少层
    // 转移：dp[i][j] = dp[i-1][j-1] + dp[i][j-1] + 1
    // （这一层 + 碎了往下 i-1 枚 j-1 次 + 没碎往上 i 枚 j-1 次）
    static int superEggDrop1(int k, int n) {
        if (k == 1) {
            return n;
        }
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, 0));
        for (int j = 1; j <= n; j++) {
            for (int i = 1; i <= k; i++) {
                dp[i][j] = dp[i - 1][j - 1] + dp[i][j - 1] + 1;
                if (dp[i][j] >= n) {
                    return j;
                }
            }
        }
        return -1;
    }

    // 最优解空间压缩的版本
    // dp[i] 只依赖上一列，pre 保留 dp[i-1] 的旧值
    static int superEggDrop2(int k, int n) {
        if (k == 1) {
            return n;
        }
        vector<int> dp(k + 1, 0);
        for (int j = 1; j <= n; j++) {
            int pre = 0;
            for (int i = 1; i <= k; i++) {
                int tmp = dp[i];
                dp[i] = dp[i] + pre + 1;
                pre = tmp;
                if (dp[i] >= n) {
                    return j;
                }
            }
        }
        return -1;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, n;
    if (!(cin >> k >> n)) {
        return 0;
    }
    cout << Code04_EggDrop::superEggDrop1(k, n) << '\n';
    return 0;
}
#endif