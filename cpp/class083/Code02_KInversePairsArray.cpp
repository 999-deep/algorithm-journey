// ============================================================
// 第 083 集【必备】动态规划中用观察优化枚举的技巧-下  ·  Code02_KInversePairsArray
// 题目：K个逆序对数组（K Inverse Pairs Array）
//   求 1~n 的所有排列中，恰好有 k 个逆序对的排列个数，答案对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/k-inverse-pairs-array/
// 原文件  ：src/class083/Code02_KInversePairsArray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_KInversePairsArray.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//          两个版本：kInversePairs1 不优化枚举（O(n*k^2)），
//                    kInversePairs2 用窗口累加和优化枚举（O(n*k)），最优解。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// K个逆序对数组
// 逆序对的定义如下：
// 对于数组nums的第i个和第j个元素
// 如果满足0<=i<j<nums.length 且 nums[i]>nums[j]，则为一个逆序对
// 给你两个整数n和k，找出所有包含从1到n的数字
// 且恰好拥有k个逆序对的不同的数组的个数
// 由于答案可能很大，答案对 1000000007 取模
// 测试链接 : https://leetcode.cn/problems/k-inverse-pairs-array/

// 保留原 Java 类名
struct Code02_KInversePairsArray {

    // 最普通的动态规划
    // 不优化枚举
    static int kInversePairs1(int n, int k) {
        const int mod = 1000000007;
        // dp[i][j] : 1、2、3...i这些数字，形成的排列一定要有j个逆序对，请问这样的排列有几种
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));
        dp[0][0] = 1;
        for (int i = 1; i <= n; i++) {
            dp[i][0] = 1;
            for (int j = 1; j <= k; j++) {
                if (i > j) {
                    for (int p = 0; p <= j; p++) {
                        dp[i][j] = (int) (((long long) dp[i][j] + dp[i - 1][p]) % mod);
                    }
                } else {
                    // i <= j
                    for (int p = j - i + 1; p <= j; p++) {
                        dp[i][j] = (int) (((long long) dp[i][j] + dp[i - 1][p]) % mod);
                    }
                }
            }
        }
        return dp[n][k];
    }

    // 根据观察方法1优化枚举
    // 最优解
    // 其实可以进一步空间压缩
    // 有兴趣的同学自己试试吧
    static int kInversePairs2(int n, int k) {
        const int mod = 1000000007;
        vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));
        dp[0][0] = 1;
        // window : 窗口的累加和
        for (int i = 1, window; i <= n; i++) {
            dp[i][0] = 1;
            window = 1;
            for (int j = 1; j <= k; j++) {
                if (i > j) {
                    window = (int) (((long long) window + dp[i - 1][j]) % mod);
                } else {
                    // i <= j
                    window = (int) ((((long long) window + dp[i - 1][j]) % mod - dp[i - 1][j - i] + mod) % mod);
                }
                dp[i][j] = window;
            }
        }
        return dp[n][k];
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里给一个自测入口：
    // 输入 n k，输出两个版本的结果
    int n, k;
    if (scanf("%d %d", &n, &k) == 2) {
        printf("%d\n", Code02_KInversePairsArray::kInversePairs1(n, k));
        printf("%d\n", Code02_KInversePairsArray::kInversePairs2(n, k));
    }
    return 0;
}
#endif