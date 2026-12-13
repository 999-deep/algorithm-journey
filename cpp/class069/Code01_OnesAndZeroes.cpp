// ============================================================
// 第 069 集【必备】从递归入手三维动态规划  ·  Code01_OnesAndZeroes
// 题目：一和零（多维费用背包）
//   给你一个二进制字符串数组 strs 和两个整数 m 和 n
//   请你找出并返回 strs 的最大子集的长度
//   该子集中 最多 有 m 个 0 和 n 个 1
//   如果 x 的所有元素也是 y 的元素，集合 x 是集合 y 的 子集
// 题目链接：https://leetcode.cn/problems/ones-and-zeroes/
// 原文件  ：src/class069/Code01_OnesAndZeroes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_OnesAndZeroes.cpp -o Code01
// 提交 LeetCode 时把结构体名 Code01_OnesAndZeroes 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_OnesAndZeroes {

    // 原 java 的 public static int zeros, ones; 类内静态用 inline static
    inline static int zeros, ones;

    // 统计一个字符串中0的1的数量
    // 0的数量赋值给全局变量zeros
    // 1的数量赋值给全局变量ones
    static void zerosAndOnes(const string& str) {
        zeros = 0;
        ones = 0;
        for (int i = 0; i < (int)str.length(); i++) {
            if (str[i] == '0') {
                zeros++;
            } else {
                ones++;
            }
        }
    }

    static int findMaxForm1(vector<string>& strs, int m, int n) {
        return f1(strs, 0, m, n);
    }

    // strs[i....]自由选择，希望零的数量不超过z、一的数量不超过o
    // 最多能选多少个字符串
    static int f1(vector<string>& strs, int i, int z, int o) {
        if (i == (int)strs.size()) {
            // 没有字符串了
            return 0;
        }
        // 不使用当前的strs[i]字符串
        int p1 = f1(strs, i + 1, z, o);
        // 使用当前的strs[i]字符串
        int p2 = 0;
        zerosAndOnes(strs[i]);
        if (zeros <= z && ones <= o) {
            p2 = 1 + f1(strs, i + 1, z - zeros, o - ones);
        }
        return max(p1, p2);
    }

    // 记忆化搜索
    static int findMaxForm2(vector<string>& strs, int m, int n) {
        int len = (int)strs.size();
        // 原 java 是 int[len][m+1][n+1]，len == 0 时 Java 也能开出空数组，这里用 vector 同样安全
        vector<vector<vector<int>>> dp(
            len, vector<vector<int>>(m + 1, vector<int>(n + 1, -1)));
        if (len == 0) {
            return 0;
        }
        return f2(strs, 0, m, n, dp);
    }

    static int f2(vector<string>& strs, int i, int z, int o,
                  vector<vector<vector<int>>>& dp) {
        if (i == (int)strs.size()) {
            return 0;
        }
        if (dp[i][z][o] != -1) {
            return dp[i][z][o];
        }
        int p1 = f2(strs, i + 1, z, o, dp);
        int p2 = 0;
        zerosAndOnes(strs[i]);
        if (zeros <= z && ones <= o) {
            p2 = 1 + f2(strs, i + 1, z - zeros, o - ones, dp);
        }
        int ans = max(p1, p2);
        dp[i][z][o] = ans;
        return ans;
    }

    static int findMaxForm3(vector<string>& strs, int m, int n) {
        int len = (int)strs.size();
        vector<vector<vector<int>>> dp(
            len + 1, vector<vector<int>>(m + 1, vector<int>(n + 1, 0)));
        for (int i = len - 1; i >= 0; i--) {
            zerosAndOnes(strs[i]);
            for (int z = 0, p1, p2; z <= m; z++) {
                for (int o = 0; o <= n; o++) {
                    p1 = dp[i + 1][z][o];
                    p2 = 0;
                    if (zeros <= z && ones <= o) {
                        p2 = 1 + dp[i + 1][z - zeros][o - ones];
                    }
                    dp[i][z][o] = max(p1, p2);
                }
            }
        }
        return dp[0][m][n];
    }

    static int findMaxForm4(vector<string>& strs, int m, int n) {
        // 代表i == len
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (const string& s : strs) {
            // 每个字符串逐渐遍历即可
            // 更新每一层的表
            // 和之前的遍历没有区别
            zerosAndOnes(s);
            for (int z = m; z >= zeros; z--) {
                for (int o = n; o >= ones; o--) {
                    dp[z][o] = max(dp[z][o], 1 + dp[z - zeros][o - ones]);
                }
            }
        }
        return dp[m][n];
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code01 是 LeetCode 模式，没有原 main；
    // 这里给一个便于本地手测的输入格式：
    //   len
    //   len 个二进制串
    //   m n
    // 输出最大子集长度。
    int len;
    if (!(cin >> len)) {
        return 0;
    }
    vector<string> strs(len);
    for (int i = 0; i < len; i++) {
        cin >> strs[i];
    }
    int m, n;
    cin >> m >> n;
    cout << Code01_OnesAndZeroes::findMaxForm4(strs, m, n) << "\n";
    return 0;
}
#endif