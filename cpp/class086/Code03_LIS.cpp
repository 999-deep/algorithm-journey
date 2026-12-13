// ============================================================
// 第 086 集【必备】动态规划中得到具体决策方案的技巧  ·  Code03_LIS
// 题目：最长递增子序列字典序最小的结果
//   给定数组 arr（长度 n），输出最长递增子序列；若有多组，输出字典序最小的一组。
//   本题的字典序：把每个数字当成整体比较，例如 120 认为比 36 的字典序大，
//   也就是保证从左到右每个数字尽量小。
// 题目链接：https://www.nowcoder.com/practice/30fb9b3cab9742ecae9acda1c75bf927
// 题目链接：https://www.luogu.com.cn/problem/T386911
// 原文件  ：src/class086/Code03_LIS.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LIS.cpp -o Code03
// ============================================================
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
#include <bits/stdc++.h>
using namespace std;

// 讲解072 - 最长递增子序列及其扩展
struct Code03_LIS {

    static const int MAXN = 100001;

    inline static int nums[MAXN];

    inline static int dp[MAXN];

    inline static int ends[MAXN];

    inline static int ans[MAXN];

    inline static int n, k;

    // nums[...]
    static void lis() {
        k = dpTable();
        fill(ans, ans + k, INT_MAX);
        for (int i = 0; i < n; i++) {
            if (dp[i] == k) {
                // 注意这里
                // 为什么不用判断直接设置
                // 有讲究，课上重点讲了
                ans[0] = nums[i];
            } else {
                if (ans[k - dp[i] - 1] < nums[i]) {
                    // 注意这里
                    // 为什么只需要判断比前一位(ans[k-dp[i]-1])大即可
                    // 有讲究，课上重点讲了
                    ans[k - dp[i]] = nums[i];
                }
            }
        }
    }

    // dp[i] : 必须以i位置的数字开头的情况下，最长递增子序列长度
    // 填好dp表 + 返回最长递增子序列长度
    // 注意：原 Java 里 dp 既是数组又是方法名，C++ 不允许同名成员，
    // 所以填表方法改名为 dpTable()，数组 dp 保持原名。
    static int dpTable() {
        int len = 0;
        for (int i = n - 1, find; i >= 0; i--) {
            find = bs(len, nums[i]);
            if (find == -1) {
                ends[len++] = nums[i];
                dp[i] = len;
            } else {
                ends[find] = nums[i];
                dp[i] = find + 1;
            }
        }
        return len;
    }

    // ends[有效区]从大到小的
    // 二分的方式找<=num的最左位置
    static int bs(int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] <= num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java 用 StreamTokenizer，一边 nextToken 一边判 EOF，可以连续处理多组
    while (cin >> Code03_LIS::n) {
        for (int i = 0; i < Code03_LIS::n; i++) {
            cin >> Code03_LIS::nums[i];
        }
        Code03_LIS::lis();
        for (int i = 0; i < Code03_LIS::k - 1; i++) {
            cout << Code03_LIS::ans[i] << ' ';
        }
        cout << Code03_LIS::ans[Code03_LIS::k - 1] << '\n';
    }
    return 0;
}
#endif